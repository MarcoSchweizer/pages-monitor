#include "ota_manager.h"
#include "config.h"
#include "net_manager.h" // wifiIsConnected - Verbindungsstatus gehoert zum NetManager
#include "secrets.h" // GITLAB_HOST/PROJECT_ID/DEPLOY_USER/DEPLOY_TOKEN

#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClientSecure.h>

// =====================================================================
// OTA Manager (GitLab Generic Package Registry)
// Port der Referenz aus main (OtaManager-Klasse -> freie Funktionen).
// =====================================================================

static String lastError;

namespace {

String registryUrl(const char* file) {
  String url = "https://" + String(GITLAB_HOST) +
               "/api/v4/projects/" + String(PROJECT_ID) +
               "/packages/generic/" + OTA_PACKAGE + "/latest/" + file;
  return url;
}

// Kleine TLS-Puffer (2048/512) sparten auf dem ESP8266 ~14 KB Heap -
// funktionieren aber nur, wenn der Server MFLN (RFC 6066) unterstuetzt.
void configureTls(WiFiClientSecure& client) {
  if (client.probeMaxFragmentLength(GITLAB_HOST, 443, 2048)) {
    client.setBufferSizes(2048, 512);
  }
  client.setInsecure(); // Hobby-Projekt; CA-Pinning spaeter ergaenzen.
}

bool parseSemver(const String& version, int& major, int& minor, int& patch) {
  major = minor = patch = 0;
  return sscanf(version.c_str(), "%d.%d.%d", &major, &minor, &patch) >= 1;
}

bool remoteVersionIsNewer(const String& remote, const String& current) {
  int remoteMajor = 0, remoteMinor = 0, remotePatch = 0;
  int currentMajor = 0, currentMinor = 0, currentPatch = 0;

  if (!parseSemver(remote, remoteMajor, remoteMinor, remotePatch)) return false;
  parseSemver(current, currentMajor, currentMinor, currentPatch);

  if (remoteMajor != currentMajor) return remoteMajor > currentMajor;
  if (remoteMinor != currentMinor) return remoteMinor > currentMinor;
  return remotePatch > currentPatch;
}

String fetchRemoteVersion() {
  WiFiClientSecure client;
  configureTls(client);

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setTimeout(9000);
  http.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);

  if (!http.begin(client, registryUrl("version.txt"))) {
    lastError = "HTTP begin fehlgeschlagen";
    return "";
  }

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    lastError = "Versionscheck HTTP " + String(httpCode);
    http.end();
    return "";
  }

  String remoteVersion = http.getString();
  remoteVersion.trim();
  http.end();
  return remoteVersion;
}

} // namespace

bool otaCheckAvailable() {
  lastError = "";

  if (!wifiIsConnected()) {
    lastError = "Kein WLAN";
    return false;
  }

  const String remoteVersion = fetchRemoteVersion();
  if (remoteVersion.length() == 0) {
    Serial.printf("[OTA] %s\n", lastError.c_str());
    return false;
  }

  if (!remoteVersionIsNewer(remoteVersion, FIRMWARE_VERSION)) {
    Serial.printf("[OTA] aktuell (%s = %s)\n", FIRMWARE_VERSION,
                  remoteVersion.c_str());
    return false;
  }

  Serial.printf("[OTA] Update %s -> %s verfuegbar\n", FIRMWARE_VERSION,
                remoteVersion.c_str());
  return true;
}

void otaPerformUpdate() {
  lastError = "";

  WiFiClientSecure binClient;
  configureTls(binClient);

  HTTPClient httpBin;
  httpBin.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpBin.setTimeout(30000);
  httpBin.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);

  if (!httpBin.begin(binClient, registryUrl("firmware.bin"))) {
    lastError = "Firmware-Download nicht moeglich";
    Serial.printf("[OTA] %s\n", lastError.c_str());
    return;
  }

  ESP8266HTTPUpdate updater;
  updater.rebootOnUpdate(true);

  const HTTPUpdateResult result = updater.update(httpBin);
  httpBin.end();

  if (result == HTTP_UPDATE_FAILED) {
    lastError = updater.getLastErrorString();
    Serial.printf("[OTA] fehlgeschlagen (%d): %s\n", updater.getLastError(),
                  lastError.c_str());
  }
  // rebootOnUpdate(true): bei Erfolg kommt hierher keine Rueckkehr mehr.
}

const char* otaLastError() {
  return lastError.c_str();
}
