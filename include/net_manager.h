#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <time.h>

// =====================================================================
// Network Manager Module
//
// Responsibilities:
// - WiFi connection management (station mode, credentials aus secrets.h)
// - Network connectivity checking
// - Time synchronization (NTP, POSIX-TZ)
// =====================================================================

/**
 * Connect to WiFi network
 * - Blocks until connection established or timeout
 * - Sets WiFi mode to station
 * - Uses configured SSID/password (secrets.h)
 *
 * @param timeoutMs Maximum wait time for connection
 * @param outIp Optional: receives the assigned IP on success
 * @return true if connection succeeded
 */
bool wifiConnect(unsigned long timeoutMs = 15000, IPAddress* outIp = nullptr);

/**
 * Check WiFi connection status
 * - Live read of the WiFi stack status (no ping)
 *
 * @return true if WiFi is connected
 */
bool wifiIsConnected();

/**
 * Synchronize system time with NTP server
 * - Configures POSIX time zone (DST rules) + servers from config.h
 * - Waits up to NTP_SYNC_TIMEOUT_S for a plausible time
 * - Fast-path when SNTP is already running and time is valid
 *
 * @return true if time synchronization succeeded
 */
bool timeSync();

/**
 * Check whether system time is synchronized
 * - true after a successful timeSync(); SNTP keeps the clock fresh
 *
 * @return true if time is synchronized
 */
bool isTimeSynced();

/**
 * Enter low-power WiFi mode (MODEM_SLEEP)
 * - Radio sleeps between DTIM beacons, the association is kept
 * - ~70-80 mA -> ~15-20 mA idle current; adds ~100-300 ms latency
 * - Intended for display-off phases (LIGHT_SLEEP state)
 * - NOTE: WIFI_LIGHT_SLEEP is unreliable on ESP8266 - not used here
 */
void wifiEnterLowPowerMode();

/**
 * Exit low-power WiFi mode (back to NONE_SLEEP)
 * - Full radio readiness for the next fetch/TLS transfer
 */
void wifiExitLowPowerMode();

/**
 * Get the current station IP address
 * - 0.0.0.0 when not connected (caller decides how to display that)
 *
 * @return Current local IP
 */
IPAddress wifiGetLocalIp();

// Constants
constexpr uint8_t WIFI_CONNECT_TIMEOUT_S = 30;  // Seconds to wait for WiFi
constexpr uint8_t NTP_SYNC_TIMEOUT_S = 5;      // Maximum NTP sync wait
constexpr time_t TIME_VALID_THRESHOLD = 1600000000; // ~Sep 2020: Zeit gilt als plausibel
