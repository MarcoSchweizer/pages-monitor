#include "ota_manager.h"
#include "config.h"
#include "secrets.h"

#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClientSecure.h>

namespace {

String registryUrl(const char* file) {
  String url = "https://" + String(GITLAB_HOST) +
               "/api/v4/projects/" + String(PROJECT_ID) +
               "/packages/generic/" + OTA_PACKAGE + "/latest/" + file;
  return url;
}

// Kleine TLS-Puffer (2048/512) sparten auf dem ESP8266 ~14 KB Heap —
// funktionieren aber nur, wenn der Server MFLN (RFC 6066) unterstuetzt.
void configureTls(WiFiClientSecure& client) {
  if (client.probeMaxFragmentLength(GITLAB_HOST, 443, 2048)) {
    client.setBufferSizes(2048, 512);
  }
  client.setInsecure(); // Hobby-Projekt; CA-Pinning spaeter ergänzen.
}

bool parseSemver(const String& version, int& major, int& minor, int& patch) {
  major = minor = patch = 0;
  return sscanf(version.c_str(), "%d.%d.%d", &major, &minor, &patch) >= 1;
}

} // namespace

bool OtaManager::connectWifi(unsigned long timeoutMs) {
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setSleepMode(WIFI_NONE_SLEEP);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < timeoutMs) {
    delay(250);
  }
  if (WiFi.status() != WL_CONNECTED) {
    _lastError = "WLAN-Verbindung fehlgeschlagen";
    return false;
  }
  Serial.println("WLAN verbunden: " + WiFi.localIP().toString());
  return true;
}

bool OtaManager::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}

bool OtaManager::remoteVersionIsNewer(const String& remote,
                                      const String& current) {
  int remoteMajor = 0, remoteMinor = 0, remotePatch = 0;
  int currentMajor = 0, currentMinor = 0, currentPatch = 0;

  if (!parseSemver(remote, remoteMajor, remoteMinor, remotePatch)) return false;
  parseSemver(current, currentMajor, currentMinor, currentPatch);

  if (remoteMajor != currentMajor) return remoteMajor > currentMajor;
  if (remoteMinor != currentMinor) return remoteMinor > currentMinor;
  return remotePatch > currentPatch;
}

String OtaManager::fetchRemoteVersion() {
  WiFiClientSecure client;
  configureTls(client);

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setTimeout(9000);
  http.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);

  if (!http.begin(client, registryUrl("version.txt"))) {
    _lastError = "HTTP begin fehlgeschlagen";
    return "";
  }

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    _lastError = "Versionscheck HTTP " + String(httpCode);
    http.end();
    return "";
  }

  String remoteVersion = http.getString();
  remoteVersion.trim();
  http.end();
  return remoteVersion;
}

bool OtaManager::checkAndApply() {
  _lastError = "";

  if (!isConnected()) {
    _lastError = "Kein WLAN";
    return false;
  }

  const String remoteVersion = fetchRemoteVersion();
  if (remoteVersion.length() == 0) {
    Serial.printf("[OTA] %s\n", _lastError.c_str());
    return false;
  }

  if (!remoteVersionIsNewer(remoteVersion, FIRMWARE_VERSION)) {
    Serial.printf("[OTA] aktuell (%s = %s)\n", FIRMWARE_VERSION,
                  remoteVersion.c_str());
    return false;
  }

  Serial.printf("[OTA] Update %s -> %s\n", FIRMWARE_VERSION,
                remoteVersion.c_str());

  WiFiClientSecure binClient;
  configureTls(binClient);

  HTTPClient httpBin;
  httpBin.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpBin.setTimeout(30000);
  httpBin.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);

  if (!httpBin.begin(binClient, registryUrl("firmware.bin"))) {
    _lastError = "Firmware-Download nicht moeglich";
    Serial.printf("[OTA] %s\n", _lastError.c_str());
    return false;
  }

  ESP8266HTTPUpdate updater;
  updater.rebootOnUpdate(true);

  const HTTPUpdateResult result = updater.update(httpBin);
  httpBin.end();

  if (result == HTTP_UPDATE_FAILED) {
    _lastError = updater.getLastErrorString();
    Serial.printf("[OTA] fehlgeschlagen (%d): %s\n", updater.getLastError(),
                  _lastError.c_str());
    return false;
  }

  // rebootOnUpdate(true): hier kommen wir nur bei HTTP_UPDATE_NO_UPDATE an.
  return true;
}
