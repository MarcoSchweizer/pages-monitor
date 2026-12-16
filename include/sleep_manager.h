#pragma once
#include <Arduino.h>
#include "types.h"

// Wake reason constants
enum WakeReason {
    WAKE_POWER_ON,      // Normal power-up
    WAKE_DEEP_SLEEP,    // Woke from deep sleep
    WAKE_BUTTON,        // Button press
    WAKE_RTC,           // RTC timer expired
    WAKE_UNKNOWN        // Unknown wake cause
};

// =====================================================================
// Sleep/Power Management Module
//
// Responsibilities:
// - Determining when device should enter low-power mode
// - Light sleep and wake conditions
// - Power consumption optimization
// - Wake-up event handling
// =====================================================================

/**
 * Check if light sleep should be entered based on current conditions
 * - Night mode: 21:00 - 06:00
 * - Low light: LDR reading below threshold
 * - Inactivity: No user interaction for timeout period
 * - Network: WiFi idle, OTA not pending
 *
 * @param ctx Application context for tracking time/inactivity
 * @return true if all sleep conditions are met
 */
bool shouldEnterLightSleep(const AppContext& ctx);

/**
 * Enter light sleep mode
 * - Disables display backlight
 * - Configures wakeup sources (button, RTC)
 * - Enters low-power state
 * - Will wake on button press or RTC timeout
 *
 * Note: This function will not return until wake event occurs.
 */
void enterLightSleep();

/**
 * Enter deep sleep mode (long-term power saving)
 * - Completely powers down all peripherals
 * - Wakes on RTC timer or external interrupt
 * - Stores wake reason for application recovery
 *
 * @param wakeDurationMs Duration to sleep (until wake)
 */
void enterDeepSleep(uint32_t wakeDurationMs);

/**
 * Get wake reason since last boot/reset
 * - Differentiates between power-on, deep sleep wake, etc.
 * - Used to handle wake-specific initialization
 *
 * @return Wake reason constant
 */
WakeReason getWakeReason();

/**
 * Configure wakeup sources for light sleep
 * - Sets button interrupt as wakeup trigger
 * - Configures RTC timer if used
 * - Enables wakeup from deep sleep if supported
 */
void configureWakeSources();

/**
 * Update power state based on environmental conditions
 * - Adjusts display brightness based on LDR
 * - Enters sleep when conditions warrant
 * - Updates ctx.lastInteractionMs
 *
 * @param ctx Application context
 */
void updatePowerState(AppContext& ctx);

/**
 * Check if device should power off display entirely
 * - Based on time of day and activity
 * - Stops display drivers to save power
 *
 * @param ctx Application context
 * @return true if display should be powered off
 */
bool shouldPowerOffDisplay(const AppContext& ctx);

/**
 * Enter standby mode (minimum power consumption)
 * - Used when device must be accessible but idle
 * - Allows fast wakeup via button
 */
void enterStandby();

// Power state constants
constexpr uint8_t LIGHT_SLEEP_IDLE_TIMEOUT_MIN = 30;  // Minutes before sleep
constexpr uint16_t LOW_LIGHT_THRESHOLD = 50;        // readLdrScaled-Skala (0-255)
constexpr uint8_t NIGHT_START_HOUR = 21;              // 9 PM
constexpr uint8_t NIGHT_END_HOUR = 6;                // 6 AM
constexpr uint32_t STANDBY_AWAKE_MS = 300000;        // 5 minutes max standby

// Power budget constants (approximate, for calculation)
constexpr uint32_t DISPLAY_ON_MA = 150;              // mA when display on
constexpr uint32_t DISPLAY_OFF_MA = 20;               // mA when display off
constexpr uint32_t WIFI_IDLE_MA = 70;                // mA when WiFi idle
constexpr uint32_t WIFI_ACTIVE_MA = 150;              // mA when WiFi active
constexpr uint32_t BATTERY_CAPACITY_MAH = 2500;      // Typical 2500mAh battery
