// =====================================================================
// gestureRecognition - Diagnose-Build: NUR der Taster wird eingelesen
// und seriell ausgegeben. Display/Netz/Settings bleiben unangerufen;
// Audio liefert nur den Bestaetigungston fuer erkannte Gesten.
//
// Ziel: Rohe Klick-Impulse (Dauer, Pause zwischen den Klicks) gegen die
// erkannten Gesten zu halten, um das Doppelklick-Problem einzugrenzen:
//   - Pause UP->DOWN > BUTTON_DOUBLE_PRESS_MS  -> Fenster zu knapp
//   - Impulsdauer < BUTTON_DEBOUNCE_MS         -> Klick wird verschluckt
// =====================================================================
#include <Arduino.h>

#include "audio.h"
#include "gpio.h"

// Das Audio-Modul liest Lautstaerke/Ring-Status aus dem globalen ctx
// (extern in audio.cpp). Im Diagnose-Build genuegen die Defaults aus
// types.h: volume = 50 %, kein Alarm, nichts ringt.
AppContext ctx;

namespace {

bool     lastRaw    = false;
uint32_t lastDownMs = 0;
uint32_t lastUpMs   = 0;

void printRawEdge(bool pressed, uint32_t now) {
    if (pressed) {
        Serial.printf("[RAW ] DOWN @ %6lu ms", (unsigned long)now);
        if (lastUpMs != 0) {
            Serial.printf("  (Pause seit UP: %lu ms)",
                          (unsigned long)(now - lastUpMs));
        }
        lastDownMs = now;
    } else {
        Serial.printf("[RAW ] UP   @ %6lu ms  (Dauer: %lu ms)",
                      (unsigned long)now,
                      (unsigned long)(now - lastDownMs));
        lastUpMs = now;
    }
    Serial.println();
}

void printGesture(ButtonGesture gesture) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            Serial.println(F("[GEST] SHORT_PRESS"));
            break;
        case ButtonGesture::DOUBLE_PRESS:
            Serial.println(F("[GEST] DOUBLE_PRESS"));
            break;
        case ButtonGesture::LONG_PRESS:
            Serial.println(F("[GEST] LONG_PRESS"));
            break;
        case ButtonGesture::LONG_PRESS_REPEAT:
            Serial.println(F("[GEST] LONG_PRESS_REPEAT"));
            break;
        default:
            break;
    }
}

} // namespace

void setup() {
    Serial.begin(115200);
    delay(100);
    Serial.println();
    Serial.println(F("=== gestureRecognition: Button-Diagnose ==="));
    Serial.printf("Schwellen: Debounce=%lu ms, Doppelklick-Fenster=%lu ms, "
                  "Long=%lu ms\n",
                  (unsigned long)BUTTON_DEBOUNCE_MS,
                  (unsigned long)BUTTON_DOUBLE_PRESS_MS,
                  (unsigned long)BUTTON_LONG_PRESS_MS);
    Serial.println(F("Taster an GPIO0/D3 gegen GND. Testfolge: Einzelklick,"));
    Serial.println(F("Doppelklick schnell, Doppelklick langsam, 0,6 s+ halten."));
    if (!gpioInit()) {
        Serial.println(F("gpioInit fehlgeschlagen"));
    }
    audioInit(); // Buzzer an GPIO4: kurzer Testton (80 ms) als Lebenszeichen
}

void loop() {
    const uint32_t now = millis();

    // Rohe Pin-Flanken mit Zeitstempel (unabhaengig von der FSM-Entprellung)
    const bool pressed = readButtonState();
    if (pressed != lastRaw) {
        lastRaw = pressed;
        printRawEdge(pressed, now);
    }

    // Erkannte Gesten: ausgeben + kurzer Bestaetigungston. Nur echte Gesten
    // loesen den Ton aus (nicht RAW); LONG_PRESS_REPEAT bleibt still, das
    // ist die Wert-Ramp.
    const ButtonGesture gesture = readButtonGesture();
    printGesture(gesture);
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
        case ButtonGesture::DOUBLE_PRESS:
        case ButtonGesture::LONG_PRESS:
            audioPlaySound(SOUND_CLICK); // 50 ms, 1200 Hz, Duty = ctx.volume
            break;
        default:
            break;
    }

    audioUpdate(); // Ton-Ende/Melodie weiterschalten (jede Loop-Iteration)
}
