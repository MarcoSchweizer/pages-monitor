#include "network_manager.h"
#include "config.h"
#include "secrets.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <HTTPUpdate.h>
#include <WiFiClientSecure.h>

void NetworkManager::ensureConnected(DisplayManager& display) {
  if (WiFi.status() == WL_CONNECTED) return;

  display.showStatus("Verbinde WLAN...", WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  // Fix für ESP32-C3 SuperMini Antenne & Paketverluste
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  WiFi.setSleep(false);

  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    attempts++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    configTime(0, 0, "pool.ntp.org", "time.nist.gov");
    delay(1000);
  }
}

void NetworkManager::checkForOtaUpdate(DisplayManager& display) {
  if (WiFi.status() != WL_CONNECTED) return;

  String baseUrl    = "https://" + String(GITLAB_HOST) + "/api/v4/projects/" + String(PROJECT_ID) + "/packages/generic/esp32-firmware/latest";
  String versionUrl = baseUrl + "/version.txt";
  String binUrl     = baseUrl + "/firmware.bin";

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

  // 1. Remote-Version per Deploy Token (HTTP Basic Auth) prüfen
  if (http.begin(client, versionUrl)) {
    http.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);
    int httpCode = http.GET();

    if (httpCode == HTTP_CODE_OK) {
      String remoteVer = http.getString();
      remoteVer.trim();
      http.end();

      if (remoteVer.length() > 0 && remoteVer != String(FIRMWARE_VERSION)) {
        display.showStatus("OTA Update...", remoteVer);

        // 2. Neue HTTP-Session für den Binary-Download mit Deploy Token
        HTTPClient httpBin;
        httpBin.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
        if (httpBin.begin(client, binUrl)) {
          httpBin.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN);
          httpUpdate.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);

          t_httpUpdate_return ret = httpUpdate.update(httpBin);
          if (ret == HTTP_UPDATE_FAILED) {
            Serial.printf("OTA Fehler (%d): %s\n",
                          httpUpdate.getLastError(),
                          httpUpdate.getLastErrorString().c_str());
          }
          httpBin.end();
        }
      }
    } else {
      Serial.printf("Version-Check fehlgeschlagen, HTTP-Code: %d\n", httpCode);
      http.end();
    }
  }
}