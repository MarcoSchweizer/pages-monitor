#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// Sleep/Power Management Module
//
// Responsibilities:
// - Sleep policy: decide when the device enters the night/off phase
//   (shouldEnterLightSleep)
// - Blocking sleep phase with wake on button, room light or end of the
//   night window (enterLightSleep)
//
// Ownership boundaries: radio power modes belong to net_manager,
// display power to display_manager - this module only orchestrates
// the enter/leave sequence.
// =====================================================================

/**
 * Check if light sleep should be entered based on current conditions
 * - Night window: 21:00 - 06:00 local time (DST-correct via localtime)
 * - Dark room: LDR below LOW_LIGHT_THRESHOLD
 * - Inactivity: no user interaction for ctx.standbyTimeoutMin minutes
 *   (einstellbar im Menü, Default 5)
 * - Idle system: WiFi connected, no alarm ringing
 *
 * @param ctx Application context (lastInteractionMs, buzzerRinging)
 * @return true if all sleep conditions are met
 */
bool shouldEnterLightSleep(const AppContext& ctx);

/**
 * Enter the light sleep phase (blocking until a wake event occurs)
 * - Turns the display off and the radio into MODEM_SLEEP
 *   (association kept, ~15-20 mA instead of ~70-80 mA idle)
 * - Loops until wake: button pressed, night window over (06:00) or
 *   room light turned on (LDR) - then restores radio and display
 *
 * Note: real CPU light sleep (wifi_fpm_do_sleep) would drop the WiFi
 * association and force reconnect + NTP resync after every wake -
 * deliberately not used.
 */
void enterLightSleep();

// Sleep policy constants (Standby-Timeout kommt aus ctx.standbyTimeoutMin)
constexpr uint16_t LOW_LIGHT_THRESHOLD = 50;            // readLdrScaled-Skala (0-255)
constexpr uint8_t  NIGHT_START_HOUR = 21;               // 21:00 local
constexpr uint8_t  NIGHT_END_HOUR   = 6;                // 06:00 local
