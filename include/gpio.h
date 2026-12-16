#pragma once
#include <Arduino.h>
#include "types.h"
#include "config.h" // PIN_* (einzige Wahrheitsquelle, keine extern-Dubletten)

// =====================================================================
// GPIO & Hardware Abstraction Layer
//
// Responsibilities:
// - Hardware initialization (buttons, buzzer, sensors)
// - Interrupt service routines
// - Hardware state polling
// - Power mode management
// =====================================================================

/**
 * Initialize GPIO subsystem
 * - Configures button (GPIO0) with pull-up (against GND, pressed = LOW)
 * - Attaches the button interrupt (FALLING edge, ISR sets flags only)
 * - LDR (A0) needs no pinMode (fixed ESP8266 ADC, 0-1.0 V)
 * - Buzzer (GPIO4) is owned by the audio module (audioInit)
 * - Backlight (GPIO16) is owned by the display module, not touched here
 *
 * @return true if all initializations succeeded
 */
bool gpioInit();

/**
 * Initialize hardware timers
 * - 40s periodic fetch timer
 * - 24h OTA check timer
 * - RTC wake-up if using deep sleep
 */
void timersInit();

/**
 * Take the periodic fetch flag (read & clear)
 * - Set by the 40s timer ISR
 *
 * @return true once per fetch period
 */
bool takeFetchDueFlag();

/**
 * Take the OTA-check flag (read & clear)
 * - Set by the 24h timer ISR
 *
 * @return true once per OTA check interval
 */
bool takeOtaDueFlag();

/**
 * Read the current button gesture (non-blocking state machine)
 * - Debounces the raw pin (BUTTON_DEBOUNCE_MS)
 * - SHORT_PRESS: released, no second press within BUTTON_DOUBLE_PRESS_MS
 * - DOUBLE_PRESS: second press within the window (fires on the press edge)
 * - LONG_PRESS_3S: fires once while held after BUTTON_LONG_PRESS_MS;
 *   its release is suppressed
 * - Must be called every loop iteration for correct timing
 *
 * @return Current button gesture
 */
ButtonGesture readButtonGesture();

/**
 * Direct button state check
 * - For use in non-interrupt contexts
 * - Returns HIGH/LOW state of button
 *
 * @return Current button state
 */
bool readButtonState();

/**
 * Read raw LDR (Light Dependent Resistor) value
 * - Returns analogRead(A0) directly
 * - No scaling or mapping applied
 *
 * @return Raw ADC value (0-1023)
 */
int readLdrRaw();

/**
 * Read light level with automatic scaling
 * - Maps raw ADC to 0-255 range
 * - Uses filter for stability
 *
 * @return Scaled light level (0-255)
 */
uint8_t readLdrScaled();

/**
 * Check if sleep should be entered based on environmental conditions
 * - Checks light level (dark enough for sleep)
 * - Checks time of day (21:00 - 06:00)
 * - Checks inactivity timeout
 *
 * @param ctx Application context for time/inactivity tracking
 * @return true if sleep conditions are met
 */
bool shouldEnterSleep(const AppContext& ctx);

/**
 * Set display power state
 * - Controls GPIO16 for backlight power
 * - Turns on/off display power circuit
 *
 * @param on true to power on, false to power off
 */
void setDisplayPower(bool on);

/**
 * Check if buzzer is currently active (producing sound)
 * - Used for UI feedback and collision avoidance
 *
 * @return true if buzzer is active
 */
bool isBuzzerActive();

/**
 * Software debounce helper
 * - Waits for stable GPIO state
 * - Prevents false triggers
 *
 * @param pin GPIO pin to debounce
 * @param stableState Expected stable state
 * @param timeoutMs Maximum wait time
 * @return true if stable state was reached within timeout
 */
bool debouncePin(uint8_t pin, uint8_t stableState, uint32_t timeoutMs);

// Constants
constexpr uint32_t BUTTON_DEBOUNCE_MS = 40;      // Anti-bounce delay
constexpr uint32_t BUTTON_LONG_PRESS_MS = 3000;   // Long press threshold
constexpr uint32_t BUTTON_DOUBLE_PRESS_MS = 500; // Max between presses
constexpr uint32_t FETCH_PERIOD_MS = 40000;      // 40 seconds between fetches
constexpr uint32_t OTA_CHECK_PERIOD_MS = 86400000; // 24 hours
