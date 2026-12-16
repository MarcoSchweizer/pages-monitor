#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// Audio Feedback Module (Piezo Buzzer)
//
// Responsibilities:
// - Startup alert (brief beep)
// - Alarm tones when active
// - User interaction feedback (button presses)
// - Snooze functionality for alarms
// =====================================================================

/**
 * Initialize audio subsystem
 * - Configures GPIO4 for PWM tone output
 * - Performs startup test beep (short, non-blocking)
 * - Sets default volume
 *
 * @return true if initialization succeeded
 */
bool audioInit();

/**
 * Check if an alarm should sound based on current departures
 * - Compares departure time with alertOffsetMin
 * - Triggers buzzer with appropriate frequency if alert is active
 * - Sets ctx.buzzerRinging flag
 *
 * @param ctx Application context for alert settings
 */
void audioCheckAlarm(const AppContext& ctx);

/**
 * Trigger snooze function
 * - Stops current alarm
 * - Sets snoozed state
 * - Updates ctx.buzzerSnoozed
 */
void audioSnooze();

/**
 * Update audio state machine
 * - Handles tone completion
 * - Advances through alarm melody
 * - Returns when audio is idle
 * - Updates ctx.buzzerRinging
 */
void audioUpdate();

/**
 * Generate a beep for user feedback
 * - Short tone with given frequency
 * - Non-blocking (uses tone() API)
 *
 * @param frequency Frequency in Hz
 * @param duration Duration in milliseconds
 */
void audioPlayBeep(uint16_t frequency, uint32_t duration);

/**
 * Play a melody pattern (array of tone, duration pairs)
 * - Used for startup and success indicators
 * - Non-blocking with internal state tracking
 *
 * @param pattern Array of (frequency, duration) pairs
 * @param length Length of pattern array
 */
void audioPlayMelody(const uint16_t pattern[][2], size_t length);

/**
 * Set audio volume level
 * - Maps to PWM duty cycle for buzzer
 * - 0 = silent, 255 = max volume
 *
 * @param level Volume level (0-255)
 */
void audioSetVolume(uint8_t level);

/**
 * Get current volume setting
 * 
 * @return Current volume level (0-255)
 */
uint8_t audioGetVolume();

// Audio state constants
constexpr uint16_t ALERT_FREQ_HIGH = 2000;  // Hz for warning tones
constexpr uint16_t ALERT_FREQ_LOW  = 1200;  // Hz for info tones
constexpr uint32_t ALERT_DURATION   = 1000;  // ms for continuous alarm
constexpr uint16_t AUDIO_BOOT_BEEP_MS = 80;  // kurzer Testton bei audioInit
constexpr uint8_t  VOLUME_DEFAULT   = 128;   // 50% volume
