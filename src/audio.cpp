#include "audio.h"
#include <Arduino.h>
#include <core_esp8266_waveform.h> // startWaveform/stopWaveform (pro-Pin-Frequenz)
#include <time.h>
#include "config.h"     // PIN_BUZZER
#include "efa_client.h" // efaDepartures - Alarm gegen die naechste Abfahrt
#include "types.h"

// Buzzer-Status (buzzerRinging/buzzerSnoozed) - gleiches Muster wie
// ui_controller/settings: die globalen Objekte aus main.cpp
extern AppContext ctx;

// =====================================================================
// Private Data & State
// =====================================================================

// Alarm-Muster: Doppelton + Tiefton + Pause, loopt bis Snooze/Abfahrt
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

// Current audio state (Lautstaerke lebt im AppContext: ctx.volume)
static struct {
    bool     melodyActive;
    size_t   melodyIndex;
    uint32_t noteEndMs;    // Ende der laufenden Note (millis-Basis)
    uint32_t beepUntilMs;  // 0 = kein Beep aktiv
    time_t   alarmEpoch;   // Abfahrt, fuer die alarmiert wurde/wird (0 = keine)
} audioState = {
    .melodyActive = false,
    .melodyIndex = 0,
    .noteEndMs = 0,
    .beepUntilMs = 0,
    .alarmEpoch = 0,
};

// Nach Snooze ruhig bleiben, bis keine Abfahrt mehr im Vorlauffenster ist
// (sonst springt der Alarm sofort auf die naechste Verbindung um)
static bool snoozeWindowActive = false;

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
static void endAlarm(bool dismissed);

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

void audioCheckAlarm(const AppContext& settings) {
    if (!settings.alertEnabled || ctx.buzzerRinging) return;

    const time_t now = time(nullptr);

    // Snooze-Ruhe: solange noch IRGENDEINE Abfahrt im Vorlauffenster steht,
    // nicht erneut alarmieren (der Abflug der snoozed-Verbindung allein
    // reicht nicht - die naechste steht ja oft schon im Fenster).
    if (snoozeWindowActive) {
        for (const Departure& d : efaDepartures()) {
            const long sec = static_cast<long>(d.departureEpoch - now);
            if (sec > static_cast<long>(settings.alertOffsetMin) * 60L) break;
            if (sec < 0) continue; // bereits abgefahren
            return; // Fenster noch belegt -> still bleiben
        }
        snoozeWindowActive = false; // Fenster frei -> Alarm wieder scharf
    }

    // Naechste (frueheste) Abfahrt innerhalb des Vorlaufs suchen; die Liste
    // ist nach Abfahrtszeit sortiert, deshalb genuegt der erste Treffer.
    for (const Departure& d : efaDepartures()) {
        const long sec = static_cast<long>(d.departureEpoch - now);
        if (sec > static_cast<long>(settings.alertOffsetMin) * 60L) break;
        if (sec < 0) continue; // bereits abgefahren
        if (d.departureEpoch == audioState.alarmEpoch) continue; // schon gelaufen

        // Alarm starten: Muster loopt bis Snooze oder Abfahrt erreicht ist
        audioState.alarmEpoch = d.departureEpoch;
        ctx.buzzerSnoozed     = false;
        ctx.buzzerRinging     = true;
        audioPlaySound(SOUND_ALARM);
        return;
    }
}

void audioSnooze() {
    // Snooze = Dismiss: der Alarm fuer DIESE Abfahrt ist beendet (alarmEpoch
    // bleibt als Merker gesetzt, kein erneutes Anspringen)
    endAlarm(true);
}

void audioUpdate() {
    const uint32_t now = millis();

    // 1) Beep abgelaufen -> Ton aus (sofern keine Melodie/Alarm laeuft)
    if (audioState.beepUntilMs != 0 &&
        static_cast<int32_t>(now - audioState.beepUntilMs) >= 0) {
        audioState.beepUntilMs = 0;
        if (!audioState.melodyActive) stopTone();
    }

    // 2) Alarm automatisch beenden, wenn die Abfahrt erreicht ist
    if (ctx.buzzerRinging && time(nullptr) >= audioState.alarmEpoch) {
        endAlarm(false);
    }

    // 3) Melodie weiterschalten, sobald die aktuelle Note abgelaufen ist
    if (audioState.melodyActive &&
        static_cast<int32_t>(now - audioState.noteEndMs) >= 0) {
        if (audioState.melodyIndex >= activeMelodyLength) {
            if (ctx.buzzerRinging) {
                audioState.melodyIndex = 0; // Alarm: Muster von vorn
                playNextMelodyNote();
            } else {
                endAlarm(false); // einmalige Melodie fertig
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

void audioPlayBeep(uint16_t frequency, uint32_t duration) {
    if (ctx.buzzerRinging || audioState.melodyActive) return; // Alarm hat Vorrang
    audioState.beepUntilMs = millis() + duration;
    startTone(frequency);
}

void audioPlayMelody(const uint16_t pattern[][2], size_t length) {
    if (ctx.buzzerRinging) return; // Alarm hat Vorrang
    activeMelody       = pattern;
    activeMelodyLength = length;
    audioState.melodyActive = true;
    audioState.melodyIndex  = 0;
    playNextMelodyNote();
}

void audioPlaySound(SoundId id) {
    // Vokabular aus types.h: eine Stelle, die Sounds definiert
    switch (id) {
        case SOUND_CLICK:    audioPlayBeep(ALERT_FREQ_LOW, 50);   break;
        case SOUND_LONG_ACK: audioPlayBeep(ALERT_FREQ_HIGH, 100); break;
        case SOUND_ALARM:
            // Interner Pfad: Muster direkt starten - audioPlayMelody wuerde
            // abbrechen, weil der Aufrufer (audioCheckAlarm) buzzerRinging
            // bereits auf true gesetzt hat ("Alarm hat Vorrang"-Guard)
            activeMelody            = ALARM_PATTERN;
            activeMelodyLength      = ALARM_PATTERN_LEN;
            audioState.melodyActive = true;
            audioState.melodyIndex  = 0;
            playNextMelodyNote();
            break;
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
    // aus ctx.volume (0..100 %, Menue-Parameter).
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

static void endAlarm(bool dismissed) {
    stopTone();
    audioState.melodyActive = false;
    audioState.beepUntilMs  = 0;
    if (ctx.buzzerRinging) {
        ctx.buzzerRinging = false;
        ctx.buzzerSnoozed = dismissed;
    }
    if (dismissed) {
        snoozeWindowActive = true; // Ruhe, bis das Vorlauffenster frei ist
    }
}
