// =====================================================================
// Kombinierter HW-Test: Display + Taster (GPIO0) + Piezo-Buzzer (GPIO4)
// ---------------------------------------------------------------------
// Baut Display-Anzeige UND Interaktion zusammen (Ziel-Layout Level 1).
//   pio run -e display_hw_test
//   pio run -e display_hw_test -t upload
//
// Verhalten:
//  - Zeigt die Beispiel-Abfahrten (wie main.cpp) auf dem ST7789.
//  - Taster (D3/GPIO0) druecken -> Pieps (880 Hz) + kurzer Aufschlag auf
//    dem Display (Countdown-Einblendung).
//  - Taster gedrueckt halten (> 1 s): aufsteigende Tonfolge.
//  - Buzzer an GPIO4 (D2, unkritisch), Taster an GPIO0 (D3, boot-kritisch),
//    Display-DC an GPIO5 (D1). Layout: Display-Pins D0+D1, Peripherie D2+D3.
// =====================================================================

#include <Arduino.h>

#include "config.h"
#include "display_manager.h"

DisplayManager display;

namespace {

constexpr int DEBOUNCE_MS = 40;
constexpr int HOLD_MS     = 1000;

bool     lastState = HIGH;
bool     pressed   = false;
bool     longHold  = false;
uint32_t pressTime = 0;

void beep(int freq, int ms) {
  tone(PIN_BUZZER, freq);
  delay(ms);
  noTone(PIN_BUZZER);
}

} // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(F("[HW-Combi] Display + Taster + Buzzer gestartet."));

  display.init();

  const DepartureItem departures[3] = {
    {"74", "Filderstadt Bf",  3, true,  false},
    {"73", "Neuhausen",      11, false, false},
    {"S2", "Schorndorf",      8, true,  true}
  };
  display.renderBoard(departures, 3);

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  beep(600, 200); // Start-Pieps (bestätigt Buzzer + Boot)
}

void loop() {
  // Buzzer-Kommandos via Seriell (nur wenn Seriell offen)
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'b') beep(1000, 100);
    if (c == 'B') { tone(PIN_BUZZER, 1000); delay(1000); noTone(PIN_BUZZER); }
  }

  // Taster entprellt einlesen
  bool raw = digitalRead(PIN_BUTTON);

  if (raw != lastState) {
    delay(DEBOUNCE_MS);
    raw = digitalRead(PIN_BUTTON);
    if (raw != lastState) {
      lastState = raw;
      if (raw == LOW && !pressed) {
        pressed   = true;
        pressTime = millis();
        longHold  = false;
        beep(880, 120);
        Serial.println(F("[Tap] Pieps (880 Hz)"));
      }
    }
  }

  // Loslassen
  if (pressed && raw == HIGH) {
    pressed = false;
    beep(longHold ? 330 : 440, longHold ? 300 : 120);
    Serial.println(longHold ? "[Hold-los] tiefer Ton" : "[Tap] normaler Ton");
  }

  // Lang gedrueckt
  if (pressed && !longHold && (millis() - pressTime) > HOLD_MS) {
    longHold = true;
    beep(440, 80);
    beep(880, 80);
    beep(1320, 120);
    Serial.println(F("[Hold] aufsteigende Tonfolge"));
  }
}
