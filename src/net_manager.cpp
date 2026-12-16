#include "net_manager.h"
#include "config.h" // NTP_SERVER_*, TZ_INFO
#include <ESP8266WiFi.h>
#include <time.h>
#include "secrets.h" // WIFI_SSID/WIFI_PASSWORD

// =====================================================================
// Private Data & State
// =====================================================================

static bool timeSynced = false; // true nach erfolgreicher timeSync()

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool wifiConnect(unsigned long timeoutMs, IPAddress* outIp) {
    // Vorlage: OtaManager::connectWifi (main) - blockierender Aufbau mit
    // Timeout. Statusanzeige (IP) uebernimmt main, nicht dieses Modul.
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
        return false;
    }

    if (outIp) *outIp = WiFi.localIP();
    return true;
}

bool wifiIsConnected() {
    // Live-Status (Vorlage: OtaManager::isConnected)
    return WiFi.status() == WL_CONNECTED;
}

bool timeSync() {
    // Bereits synchron? SNTP haelt die Zeit im Hintergrund aktuell
    time_t now = time(nullptr);
    if (timeSynced && now > TIME_VALID_THRESHOLD) {
        return true;
    }

    // POSIX-TZ (DST-Regeln) + NTP-Server; SNTP synchronisiert asynchron
    configTime(TZ_INFO, NTP_SERVER_1, NTP_SERVER_2, nullptr);

    // Blockierend warten, bis die Zeit plausibel ist (max. NTP_SYNC_TIMEOUT_S)
    const unsigned long start = millis();
    now = time(nullptr);
    while (now <= TIME_VALID_THRESHOLD && (millis() - start) < NTP_SYNC_TIMEOUT_S * 1000UL) {
        delay(250);
        now = time(nullptr);
    }

    timeSynced = (now > TIME_VALID_THRESHOLD);
    return timeSynced;
}

bool isTimeSynced() {
    return timeSynced;
}

void wifiEnterLowPowerMode() {
    // MODEM_SLEEP: Radio schlafen zwischen DTIM-Beacons, Assoziation bleibt.
    // (WIFI_LIGHT_SLEEP ist auf dem ESP8266 unzuverlaessig - bewusst nicht
    // verwendet; die CPU-Levels macht sleep_manager, nicht dieses Modul.)
    WiFi.setSleepMode(WIFI_MODEM_SLEEP);
}

void wifiExitLowPowerMode() {
    // Volle Funk-Bereitschaft (Zustand wie in wifiConnect aufgebaut)
    WiFi.setSleepMode(WIFI_NONE_SLEEP);
}

IPAddress wifiGetLocalIp() {
    // 0.0.0.0 solange nicht verbunden
    return WiFi.localIP();
}
