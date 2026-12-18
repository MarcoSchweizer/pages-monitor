#include "audio.h"
#include <Arduino.h>
#include <core_esp8266_waveform.h> // startWaveform/stopWaveform (pro-Pin-Frequenz)
#include "config.h"     // PIN_BUZZER
#include "types.h"

// Lautstaerke lebt im AppContext (ctx.volume, Menue-Parameter) - das
// Audio-Modul ist reiner Ton-Generator, die Alarm-Policy liegt im
// alarm-Modul (alarm.cpp)
extern AppContext ctx;

// =====================================================================
// Private Data & State
// =====================================================================

// Alarm-Muster: Doppelton + Tiefton + Pause; das alarm-Modul startet es
// (SOUND_ALARM, Loop) und beendet es per audioStop() bei Snooze/Abfahrt
static const uint16_t ALARM_PATTERN[][2] = {
  { ALERT_FREQ_HIGH, 150 },
  { ALERT_FREQ_HIGH, 150 },
  { ALERT_FREQ_LOW,  300 },
  { 0,               400 },  // 0 = Pause
};
constexpr size_t ALARM_PATTERN_LEN =
    sizeof(ALARM_PATTERN) / sizeof(ALARM_PATTERN[0]);

// Start-Melodie: kurze aufsteigende Dreiklang-Fanfare (Level 4), läuft
// einmalig beim ersten IDLE-Betreten (nicht-blockierend über audioUpdate)
static const uint16_t STARTUP_MELODY[][2] = {
  { 523, 110 },  // C5
  { 659, 110 },  // E5
  { 784, 200 },  // G5
};
constexpr size_t STARTUP_MELODY_LEN =
    sizeof(STARTUP_MELODY) / sizeof(STARTUP_MELODY[0]);

// Aktueller Audio-Zustand (Lautstaerke lebt im AppContext: ctx.volume)
static struct {
    bool     melodyActive;
    bool     melodyLoop;    // Muster endlos wiederholen (Alarm) bis audioStop()
    size_t   melodyIndex;
    uint32_t noteEndMs;     // Ende der laufenden Note (millis-Basis)
    uint32_t beepUntilMs;   // 0 = kein Beep aktiv
} audioState = {
    .melodyActive = false,
    .melodyLoop = false,
    .melodyIndex = 0,
    .noteEndMs = 0,
    .beepUntilMs = 0,
};

// Laufende Melodie (Zeiger auf {Frequenz, Dauer}-Paare)
static const uint16_t (*activeMelody)[2] = nullptr;
static size_t activeMelodyLength = 0;

// Läuft aktuell ein startWaveform-Ton auf dem Buzzer? Guard gegen redundante
// stopWaveform-Aufrufe (die im Core Force-Timer-IRQ + Spin-Warteschleife nach
// sich ziehen) und gegen Stops auf inaktiven Pins.
static bool toneActive = false;

// =====================================================================
// Forward Declarations for Helper Functions
// =====================================================================

static void startTone(uint16_t frequency);
static void stopTone();
static void playNextMelodyNote();
static void startMelody(const uint16_t pattern[][2], size_t length, bool loop);

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool audioInit() {
    // GPIO4 fuer PWM-Ton-Ausgabe (bewusst dupliziert zu gpioInit: das
    // Audio-Modul bleibt unabhaengig nutzbar; pinMode ist idempotent)
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);

    // Kurzer Testton als Lebenszeichen - ueber den eigenen Beep-Pfad statt
    // tone(..., duration): die Core-Variante erzeugt eine Waveform mit
    // Ablaufzeit, deren Stop im Timer-IRQ (NMI) laeuft - genau der Pfad, der
    // im Feld in einem StoreProhibited in stopWaveform_weak endete.
    // audioUpdate() beendet den Ton stattdessen im Loop-Kontext.
    //audioPlayBeep(ALERT_FREQ_LOW, AUDIO_BOOT_BEEP_MS);

    return true; // Always succeed on ESP8266
}

void audioUpdate() {
    const uint32_t now = millis();

    // 1) Beep abgelaufen -> Ton aus (sofern keine Melodie laeuft)
    if (audioState.beepUntilMs != 0 &&
        static_cast<int32_t>(now - audioState.beepUntilMs) >= 0) {
        audioState.beepUntilMs = 0;
        if (!audioState.melodyActive) stopTone();
    }

    // 2) Melodie weiterschalten, sobald die aktuelle Note abgelaufen ist;
    //    einmalige Melodien enden selbst, Loop-Muster (Alarm) laufen bis
    //    audioStop() (aufgerufen vom alarm-Modul)
    if (audioState.melodyActive &&
        static_cast<int32_t>(now - audioState.noteEndMs) >= 0) {
        if (audioState.melodyIndex >= activeMelodyLength) {
            if (audioState.melodyLoop) {
                audioState.melodyIndex = 0; // Muster von vorn
                playNextMelodyNote();
            } else {
                stopTone();
                audioState.melodyActive = false;
            }
        } else {
            playNextMelodyNote();
        }
    }
}

void audioPauseTone() {
    // Ton sofort aus, Melodie-/Beep-Zustand bleibt erhalten: nach der
    // blockierenden Phase schaltet audioUpdate die Noten weiter bzw.
    // beendet den abgelaufenen Beep. Fuer blockierende States (Fetch/OTA)
    // gedacht, in denen audioUpdate() nicht laufen kann.
    stopTone();
}

void audioStop() {
    // Ton UND Melodie vollstaendig beenden - der alarm-Modul ruft das
    // bei Snooze bzw. erreichter Abfahrt
    stopTone();
    audioState.melodyActive = false;
    audioState.beepUntilMs  = 0;
}

void audioPlayBeep(uint16_t frequency, uint32_t duration) {
    if (audioState.melodyActive) return; // laufende Melodie (z.B. Alarm) hat Vorrang
    audioState.beepUntilMs = millis() + duration;
    startTone(frequency);
}

void audioPlayMelody(const uint16_t pattern[][2], size_t length) {
    startMelody(pattern, length, false);
}

void audioPlaySound(SoundId id) {
    // Vokabular aus types.h: eine Stelle, die Sounds definiert. Jede neue
    // Melodie ersetzt die laufende (der Alarm-Klingel-Loop laeuft daher
    // nur, bis das alarm-Modul ihn per audioStop() beendet).
    switch (id) {
        case SOUND_CLICK:    audioPlayBeep(ALERT_FREQ_LOW, 50);   break;
        case SOUND_LONG_ACK: audioPlayBeep(ALERT_FREQ_HIGH, 100); break;
        case SOUND_ALARM:    startMelody(ALARM_PATTERN, ALARM_PATTERN_LEN, true); break;
        case SOUND_START:    audioPlayMelody(STARTUP_MELODY, STARTUP_MELODY_LEN); break;
        default:             break; // SOUND_NONE = still
    }
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static void startTone(uint16_t frequency) {
    if (frequency == 0) {
        stopTone();
        return;
    }
    // Pro-Pin-Waveform statt tone()/analogWrite: Frequenz UND Duty (=
    // Lautstaerke) pro Pin einstellbar; analogWriteFreq waere global und
    // wuerde das Backlight-PWM (PIN_BL) mitverstellen. Lautstaerke = Duty
    // aus ctx.volume (0..AUDIO_VOLUME_MAX, Menue-Parameter).
    const int vol = constrain(static_cast<int>(ctx.volume), 0, AUDIO_VOLUME_MAX);
    if (vol == 0) {
        stopTone();
        return;
    }

    const uint32_t periodUs = 1000000UL / frequency;
    const uint32_t highUs   = (periodUs * static_cast<uint32_t>(vol)) / 100UL;
    if (highUs == 0 || highUs >= periodUs) {
        stopTone();
        return;
    }

    stopTone();
    startWaveform(PIN_BUZZER, highUs, periodUs - highUs);
    toneActive = true;
}

static void stopTone() {
    if (toneActive) {
        stopWaveform(PIN_BUZZER);
        toneActive = false;
    }
    digitalWrite(PIN_BUZZER, LOW);
}

static void playNextMelodyNote() {
    if (!audioState.melodyActive ||
        audioState.melodyIndex >= activeMelodyLength) {
        return;
    }
    const uint16_t* note = activeMelody[audioState.melodyIndex];
    ++audioState.melodyIndex;
    if (note[0] == 0) stopTone(); // Pause
    else              startTone(note[0]);
    audioState.noteEndMs = millis() + note[1];
}

static void startMelody(const uint16_t pattern[][2], size_t length, bool loop) {
    activeMelody            = pattern;
    activeMelodyLength      = length;
    audioState.melodyActive = true;
    audioState.melodyLoop   = loop;
    audioState.melodyIndex  = 0;
    playNextMelodyNote();
}
