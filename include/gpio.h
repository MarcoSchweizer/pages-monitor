#pragma once
#include <Arduino.h>
#include "types.h"
#include "config.h" // PIN_* (einzige Wahrheitsquelle, keine extern-Dubletten)

// =====================================================================
// GPIO & Hardware Abstraction Layer
//
// Responsibilities:
// - Hardware initialization (button, LDR sensor)
// - Interrupt service routines (button edge, periodic timer flags)
// - Hardware state polling (button state/gesture, filtered LDR)
// =====================================================================

/**
 * Initialize GPIO subsystem
 * - Configures button (GPIO0) with pull-up (against GND, pressed = LOW)
 * - Attaches the button interrupt (FALLING edge, ISR sets flags only)
 * - LDR (A0) needs no pinMode (fixed ESP8266 ADC, 0-1.0 V)
 * - Buzzer (GPIO4) is owned by the audio module (audioInit)
 * - Backlight (PIN_BL/GPIO5) is owned by the display module, not touched here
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
 * - LONG_PRESS: fires once while held after BUTTON_LONG_PRESS_MS;
 *   its release is suppressed
 * - LONG_PRESS_REPEAT: fires every BUTTON_LONG_REPEAT_MS while still held
 *   after LONG_PRESS (value ramp; only PARAM_EDIT consumes it)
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
 * Read LDR value in ADC scale
 * - EMA-filtered (LDR_EMA_SHIFT) against ADC noise
 * - No scaling/mapping applied
 *
 * @return Filtered ADC value (0-1023)
 */
int readLdrRaw();

/**
 * Read light level with automatic scaling
 * - Same filtered value as readLdrRaw, mapped to 8 bit
 *
 * @return Scaled light level (0-255)
 */
uint8_t readLdrScaled();

// Constants
constexpr uint32_t BUTTON_DEBOUNCE_MS = 40;      // Anti-bounce delay
constexpr uint32_t BUTTON_LONG_PRESS_MS = 600;    // Long press threshold
constexpr uint32_t BUTTON_DOUBLE_PRESS_MS = 500; // Max between presses
constexpr uint32_t BUTTON_LONG_REPEAT_MS = 200;  // Wert-Ramp: Repeat-Intervall nach Long-Press
constexpr uint32_t FETCH_PERIOD_MS = 40000;      // 40 seconds between fetches
constexpr uint32_t OTA_CHECK_PERIOD_MS = 86400000; // 24 hours
constexpr uint8_t LDR_EMA_SHIFT = 3;             // EMA-Glaettung, alpha = 1/8
