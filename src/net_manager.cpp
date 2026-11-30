#include "net_manager.h"
#include "config.h"
#include "secrets.h"

#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <stdio.h>
#include <time.h>

#ifndef WIFI_SSID
#error "include/secrets.h fehlt. Vorlage: include/secrets.example.h"
#endif

namespace {
constexpr const char* NTP_SERVER_1 = "pool.ntp.org";
constexpr const char* NTP_SERVER_2 = "time.nist.gov";

bool parseSemver(const String& version, int& major, int& minor, int& patch) {
  major = minor = patch = 0;
  return sscanf(version.c_str(), "%d.%d.%d", &major, &minor, &patch) >= 1;
}
} // namespace

bool NetManager::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}

bool NetManager::isTimeSynced() const {
  // Die Systemzeit bleibt auch bei einem kurzen WLAN-Abbruch gültig.
  return time(nullptr) > 1700000000;
}

void NetManager::begin(DisplayManager& display) {
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setSleep(false);
  WiFi.setAutoReconnect(true);

  // Der ESP32-C3 SuperMini hat eine sehr kompakte Antenne. 8,5 dBm sind ein
  // guter Kompromiss aus Reichweite und Stabilität.
  WiFi.setTxPower(WIFI_POWER_8_5dBm);

  connectWifi(display, true);
  if (isConnected()) {
    startTimeSync(display);
  }
}

void NetManager::connectWifi(DisplayManager& display, bool showStatus) {
  if (isConnected()) return;

  _lastWifiAttempt = millis();
  if (showStatus) {
    display.showStatus("WLAN verbinden", WIFI_SSID);
  }
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long start = millis();
  while (!isConnected() && (millis() - start) < WIFI_CONNECT_TIMEOUT_MS) {
    delay(250);
  }

  if (isConnected()) {
    Serial.printf("WLAN verbunden: %s\n", WiFi.localIP().toString().c_str());
    startTimeSync(display);
  } else {
    Serial.println("WLAN-Verbindung fehlgeschlagen");
    if (showStatus) {
      display.showStatus("Kein WLAN", "Naechster Versuch folgt...");
    }
  }
}

void NetManager::startTimeSync(DisplayManager& display) {
  if (_timeSyncStarted) return;

  // Bei einem kurzen WLAN-Abbruch ist die Zeit oft noch gültig. SNTP trotzdem
  // im Hintergrund starten, aber nicht blockierend darauf warten.
  if (time(nullptr) > 1700000000) {
    configTzTime(TZ_INFO, NTP_SERVER_1, NTP_SERVER_2);
    _timeSyncStarted = true;
    return;
  }

  _timeSyncStarted = true;
  _lastNtpAttempt = millis();

  display.showStatus("Zeit synchronisieren", "NTP...");
  configTzTime(TZ_INFO, NTP_SERVER_1, NTP_SERVER_2);

  const unsigned long start = millis();
  while (time(nullptr) < 1700000000 && (millis() - start) < NTP_TIMEOUT_MS) {
    delay(200);
  }

  if (time(nullptr) < 1700000000) {
    Serial.println("NTP-Synchronisierung fehlgeschlagen");
    _timeSyncStarted = false;
  } else {
    Serial.println("Zeit synchronisiert");
  }
}

void NetManager::loop(DisplayManager& display) {
  if (!isConnected()) {
    _timeSyncStarted = false;
    if ((millis() - _lastWifiAttempt) >= WIFI_RETRY_MS) {
      connectWifi(display, false);
    }
    return;
  }

  if (!isTimeSynced()) {
    if ((millis() - _lastNtpAttempt) >= NTP_RETRY_MS) {
      _timeSyncStarted = false;
      startTimeSync(display);
    }
    return;
  }

  const unsigned long now = millis();
  if (_lastOtaCheck == 0) {
    if (now >= OTA_INITIAL_DELAY_MS) {
      _lastOtaCheck = now;
      checkForOtaUpdate(display);
    }
  } else if ((now - _lastOtaCheck) >= OTA_INTERVAL_MS) {
    _lastOtaCheck = now;
    checkForOtaUpdate(display);
  }
}

bool NetManager::remoteVersionIsNewer(const String& remote,
                                          const String& current) {
  int remoteMajor = 0, remoteMinor = 0, remotePatch = 0;
  int currentMajor = 0, currentMinor = 0, currentPatch = 0;

  if (!parseSemver(remote, remoteMajor, remoteMinor, remotePatch)) return false;
  parseSemver(current, currentMajor, currentMinor, currentPatch);

  if (remoteMajor != currentMajor) return remoteMajor > currentMajor;
  if (remoteMinor != currentMinor) return remoteMinor > currentMinor;
  return remotePatch > currentPatch;
}

void NetManager::checkForOtaUpdate(DisplayManager& display) {
  if (!isTimeSynced()) return;

  const String baseUrl = "https://" + String(GITLAB_HOST) +
                         "/api/v4/projects/" + String(PROJECT_ID) +
                         "/packages/generic/esp32-firmware/latest";
  const String versionUrl = baseUrl + "/version.txt";
  const String binUrl = baseUrl + "/firmware.bin";

  WiFiClientSecure client;
  client.setInsecure(); // Hobby-Projekt; für Produktion CA-Pinning ergänzen.

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setConnectTimeout(6000);
  http.setTimeout(9000);

  if (!http.begin(client, versionUrl)) return;
  http.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    Serial.printf("OTA-Versionscheck fehlgeschlagen: HTTP %d\n", httpCode);
    http.end();
    return;
  }

  String remoteVersion = http.getString();
  remoteVersion.trim();
  http.end();

  if (remoteVersion.length() == 0 ||
      !remoteVersionIsNewer(remoteVersion, FIRMWARE_VERSION)) {
    return;
  }

  Serial.printf("OTA-Update %s -> %s\n", FIRMWARE_VERSION,
                remoteVersion.c_str());
  display.showStatus("OTA Update", remoteVersion);

  WiFiClientSecure binClient;
  binClient.setInsecure();

  HTTPClient httpBin;
  httpBin.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpBin.setConnectTimeout(6000);
  httpBin.setTimeout(30000);

  if (!httpBin.begin(binClient, binUrl)) {
    display.showStatus("OTA Fehler", "Download nicht moeglich");
    delay(3000);
    return;
  }

  httpBin.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);

  HTTPUpdate updater;
  updater.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  updater.rebootOnUpdate(true);

  const t_httpUpdate_return result = updater.update(httpBin);
  httpBin.end();

  if (result == HTTP_UPDATE_FAILED) {
    Serial.printf("OTA fehlgeschlagen (%d): %s\n", updater.getLastError(),
                  updater.getLastErrorString().c_str());
    display.showStatus("OTA fehlgeschlagen",
                       updater.getLastErrorString());
    delay(3000);
  }
}
