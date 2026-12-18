#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// Audio Feedback Module (Piezo Buzzer)
//
// Responsibilities:
// - Tone output: beeps, melodies, alarm pattern (pure sound generation)
// - User interaction feedback (button presses)
// - Non-blocking playback state machine (audioUpdate)
//
// Die Alarm-Policy (wann der Alarm klingelt, Snooze-Fenster) liegt im
// alarm-Modul (alarm.h) - dieses Modul kennt nur Toene.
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
 * Update audio state machine
 * - Handles tone completion
 * - Advances through melodies (one-shot ends itself, alarm pattern
 *   loops until audioStop())
 * - Returns when audio is idle
 * - Must be called every loop iteration
 */
void audioUpdate();

/**
 * Stop the current tone immediately without touching melody/beep state
 * - For blocking phases (fetch/OTA) where audioUpdate() cannot run;
 *   the melody resumes and pending beeps expire at the next audioUpdate()
 */
void audioPauseTone();

/**
 * Stop everything: tone, melody and pending beep
 * - Used by the alarm module when the alarm ends (snooze/departure)
 */
void audioStop();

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
 *   (Alarm-Muster, loopt bis audioStop() - Steuerung durch das
 *   alarm-Modul), SOUND_START (Dreiklang-Fanfare beim ersten IDLE)
 *
 * @param id Sound to play
 */
void audioPlaySound(SoundId id);

// Audio state constants
constexpr uint16_t ALERT_FREQ_HIGH = 2000;  // Hz for warning tones
constexpr uint16_t ALERT_FREQ_LOW  = 1200;  // Hz for info tones
constexpr uint16_t AUDIO_BOOT_BEEP_MS = 80;  // kurzer Testton bei audioInit
