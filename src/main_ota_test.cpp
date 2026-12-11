// =====================================================================
// Test-Programm: OTA-Update aus der GitLab Package Registry
// ---------------------------------------------------------------------
//   pio run -e ota_test
//   pio run -e ota_test -t upload
//   pio device monitor --baud 115200
//
// Verbindet WLAN, liest version.txt aus dem Paket <OTA_PACKAGE>/latest
// und aktualisiert die Firmware, wenn die Remote-Version neuer ist als
// FIRMWARE_VERSION. Nach erfolgreichem Update rebootet das Board und
// meldet die neue Version. Ohne Update: Check alle OTA_RETRY_MS erneut.
// =====================================================================

#include <Arduino.h>

#include "secrets.h"
#include "config.h"
#include "ota_manager.h"

OtaManager ota;

void checkWithLog() {
  if (!ota.checkAndApply()) {
    if (ota.lastError().length() > 0) {
      Serial.printf("[OTA] naechster Versuch in %lus (%s)\n",
                    OTA_RETRY_MS / 1000, ota.lastError().c_str());
    }
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.printf("[OTA-Test] FIRMWARE_VERSION %s\n", FIRMWARE_VERSION);
  Serial.printf("[OTA-Test] Paket: %s (Projekt %s)\n", OTA_PACKAGE, PROJECT_ID);

  if (!ota.connectWifi()) {
    Serial.printf("[OTA-Test] %s\n", ota.lastError().c_str());
    return;
  }

  checkWithLog();
}

void loop() {
  static unsigned long lastCheck = 0;
  const unsigned long now = millis();

  if (lastCheck == 0) {
    lastCheck = now; // erster Check lief bereits in setup()
  } else if (now - lastCheck >= OTA_RETRY_MS) {
    lastCheck = now;
    checkWithLog();
  }
}
