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
 * - Targets the soonest departure within alertOffsetMin minutes
 * - Fires once per departure (alarmEpoch marker); the pattern loops
 *   until audioSnooze() or the departure time is reached
 * - Updates ctx.buzzerRinging (via the global from main.cpp)
 *
 * @param settings Application context for alert settings
 */
void audioCheckAlarm(const AppContext& settings);

/**
 * Stop the alarm for the current departure (dismiss)
 * - Stops tone and melody loop
 * - Marks the departure as alarmed (no re-trigger)
 * - Sets ctx.buzzerSnoozed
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
 * Stop the current tone immediately without touching melody/beep state
 * - For blocking phases (fetch/OTA) where audioUpdate() cannot run;
 *   the melody resumes and pending beeps expire at the next audioUpdate()
 */
void audioPauseTone();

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
 * - Used for startup and success indicators (Level 4 hook)
 * - Non-blocking with internal state tracking
 *
 * @param pattern Array of (frequency, duration) pairs
 * @param length Length of pattern array
 */
void audioPlayMelody(const uint16_t pattern[][2], size_t length);

/**
 * Play a named sound from the SoundId vocabulary (types.h)
 * - Maps: SOUND_CLICK (kurz), SOUND_LONG_ACK (lang), SOUND_ALARM
 *   (Alarm-Muster, loopt solange ctx.buzzerRinging), SOUND_START
 *   (Dreiklang-Fanfare beim ersten IDLE)
 *
 * @param id Sound to play
 */
void audioPlaySound(SoundId id);

// Audio state constants
constexpr uint16_t ALERT_FREQ_HIGH = 2000;  // Hz for warning tones
constexpr uint16_t ALERT_FREQ_LOW  = 1200;  // Hz for info tones
constexpr uint16_t AUDIO_BOOT_BEEP_MS = 80;  // kurzer Testton bei audioInit
