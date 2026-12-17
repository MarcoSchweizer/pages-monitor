// =====================================================================
// gestureRecognition - Diagnose-Build: NUR der Taster wird eingelesen
// und seriell ausgegeben. Display/Audio/Netz/Settings bleiben unangerufen.
//
// Ziel: Rohe Klick-Impulse (Dauer, Pause zwischen den Klicks) gegen die
// erkannten Gesten zu halten, um das Doppelklick-Problem einzugrenzen:
//   - Pause UP->DOWN > BUTTON_DOUBLE_PRESS_MS  -> Fenster zu knapp
//   - Impulsdauer < BUTTON_DEBOUNCE_MS         -> Klick wird verschluckt
// =====================================================================
#include <Arduino.h>

#include "gpio.h"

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
        case ButtonGesture::LONG_PRESS_3S:
            Serial.println(F("[GEST] LONG_PRESS_3S"));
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
    Serial.println(F("Doppelklick schnell, Doppelklick langsam, 3 s halten."));
    if (!gpioInit()) {
        Serial.println(F("gpioInit fehlgeschlagen"));
    }
}

void loop() {
    const uint32_t now = millis();

    // Rohe Pin-Flanken mit Zeitstempel (unabhaengig von der FSM-Entprellung)
    const bool pressed = readButtonState();
    if (pressed != lastRaw) {
        lastRaw = pressed;
        printRawEdge(pressed, now);
    }

    // Erkannte Gesten aus der FSM
    printGesture(readButtonGesture());
}
