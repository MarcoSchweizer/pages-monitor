#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <time.h>
#include "types.h"

// =====================================================================
// Network Manager Module
//
// Responsibilities:
// - WiFi connection management
// - Network connectivity checking
// - Time synchronization (NTP)
// - Error recovery for network issues
// =====================================================================

/**
 * Initialize network subsystem
 * - Starts WiFi connection with given credentials
 * - Attempts NTP time synchronization
 * - Sets WiFi sleep mode for power saving
 *
 * @return true if both WiFi and NTP initialization succeeded
 */
bool netInit();

/**
 * Connect to WiFi network
 * - Blocks until connection established or timeout
 * - Sets WiFi mode to station
 * - Attempts with configured SSID/password (secrets.h)
 * - Template: OtaManager::connectWifi (main branch)
 *
 * @param timeoutMs Maximum wait time for connection
 * @param outIp Optional: receives the assigned IP on success
 * @return true if connection succeeded
 */
bool wifiConnect(unsigned long timeoutMs = 15000, IPAddress* outIp = nullptr);

/**
 * Check WiFi connection status
 * - Pings gateway periodically
 * - Updates connection state
 * - Returns current connectivity
 *
 * @return true if WiFi is connected and has internet access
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
 * Get current Unix timestamp
 * - Time since 1970-01-01 UTC
 * - Returns time in seconds
 *
 * @return Current timestamp or 0 if not set
 */
time_t getCurrentTimestamp();

/**
 * Check whether system time is synchronized
 * - Validates RTC has valid time
 * - Updates synchronization status
 *
 * @return true if time is synchronized
 */
bool isTimeSynced();

/**
 * Enter low-power WiFi mode if appropriate
 * - Disables automatic beacon scanning
 * - Configure for long sleep intervals
 * - Called when application is in IDLE state for extended periods
 */
void wifiEnterLowPowerMode();

/**
 * Exit low-power WiFi mode
 * - Forces WiFi to stay awake
 * - Ensures timely network communication
 */
void wifiExitLowPowerMode();

/**
 * Force reconnection with new credentials
 * - Useful for switching between networks
 * - Updates secrets and reconnects
 *
 * @param ssid New network SSID
 * @param password New network password
 * @return true if reconnection succeeded
 */
bool wifiReconfigure(const char* ssid, const char* password);

/**
 * Update WiFi credentials in runtime configuration
 * - Stores in configuration system
 * - Used by settings menu
 *
 * @param ssid Network SSID
 * @param password Network password
 * @return true if storage succeeded
 */
bool updateWifiCredentials(const char* ssid, const char* password);

// Constants
constexpr uint8_t WIFI_CONNECT_TIMEOUT_S = 30;  // Seconds to wait for WiFi
constexpr uint8_t NTP_SYNC_TIMEOUT_S = 5;      // Maximum NTP sync wait
constexpr time_t TIME_VALID_THRESHOLD = 1600000000; // ~Sep 2020: Zeit gilt als plausibel
constexpr uint16_t DEFAULT_AP_CHANNEL = 6;     // WiFi channel for optimal range
constexpr int8_t DEFAULT_TX_POWER = 20;       // dBm WiFi transmit power

// Network state constants
constexpr uint8_t MAX_CONNECTION_ATTEMPTS = 3;
constexpr uint32_t CONNECTION_BACKOFF_MS[] = {1000, 2000, 4000, 8000};
