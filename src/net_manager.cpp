#include "net_manager.h"
#include "config.h" // NTP_SERVER_*, TZ_INFO
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <time.h>
#include <coredecls.h>
#include "secrets.h" // WIFI_SSID/WIFI_PASSWORD

// Forward declarations (defined below)

// =====================================================================
// Private Data & State
// =====================================================================

static struct {
    bool    wifiConnected;
    bool    timeSynced;
    time_t  currentTime;
} netState = {
    .wifiConnected = false,
    .timeSynced = false,
    .currentTime = 0
};

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool netInit() {
    // Initialize WiFi connection
    // Call timeSync()
    // Configure low power mode
    
    bool wifiOk = wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000);
    bool timeOk = timeSync();
    
    if (wifiOk && timeOk) {
        netState.wifiConnected = true;
        netState.timeSynced = true;
        return true;
    }
    
    return false;
}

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
        netState.wifiConnected = false;
        return false;
    }

    netState.wifiConnected = true;
    if (outIp) *outIp = WiFi.localIP();
    return true;
}

bool wifiIsConnected() {
    // Live-Status (Vorlage: OtaManager::isConnected)
    netState.wifiConnected = (WiFi.status() == WL_CONNECTED);
    return netState.wifiConnected;
}

bool timeSync() {
    // Bereits synchron? SNTP haelt die Zeit im Hintergrund aktuell
    time_t now = time(nullptr);
    if (netState.timeSynced && now > TIME_VALID_THRESHOLD) {
        netState.currentTime = now;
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

    if (now <= TIME_VALID_THRESHOLD) {
        netState.timeSynced = false;
        return false;
    }

    netState.timeSynced = true;
    netState.currentTime = now;
    return true;
}

time_t getCurrentTimestamp() {
    return netState.currentTime;
}

bool isTimeSynced() {
    // Check if time has been set
    return netState.timeSynced;
}

void wifiEnterLowPowerMode() {
    // Disable power saving to ensure connectivity
    // WiFi.setSleepMode(WIFI_NONE_SLEEP);
}

void wifiExitLowPowerMode() {
    // Re-enable power saving if needed
}

bool wifiReconfigure(const char* ssid, const char* password) {
    // Update credentials in runtime (secrets.h backup)
    // Attempt reconnection
    // Return success
    
    return false;
}

bool updateWifiCredentials(const char* ssid, const char* password) {
    // Save to configuration
    // Validate format if possible
    // Return storage result
    
    return false;
}

// =====================================================================
// Private Helper Functions
// =====================================================================
