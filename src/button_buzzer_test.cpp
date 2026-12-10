// =====================================================================
// HW-Selbsttest: Taster (GPIO0/D3) + Piezo-Buzzer (GPIO5/D1)
// ---------------------------------------------------------------------
// Baut ausschliesslich das Loeschen, um Display/Netz auszublenden:
//   pio run -e button_buzzer_test
//   pio run -e button_buzzer_test -t upload
//   pio device monitor --baud 115200
//
// Verhalten:
//  - Nach Boot einmal "Start" piepsen (600 Hz, 200 ms).
//  - Bei jedem Tastendruck (fallende Flanke, entprellt) ein Pieps.
//  - Taster gedrueckt halten (> ~1 s): aufsteigende Tonfolge, dann
//    beim Loslassen einen tieferen Abschlusston (Lautstaerke-Gegenprobe).
//  - Seriell: 'b' = Buzzer-Kurztest, 'B' = 1 s Summen (fuer Messung).
//
// Hinweis: GPIO0 (Taster) ist boot-kritisch und muss beim Einschalten HIGH
// sein (beim Flashen nicht halten). Der Buzzer liegt auf GPIO5 (D1) unkritisch.
// =====================================================================

#include <Arduino.h>
#include "config.h"

namespace {

constexpr int DEBOUNCE_MS  = 40;   // Entprellfenster
constexpr int HOLD_MS      = 1000; // Grenze gedrueckt-halten
constexpr int NOTE_START   = 440;  // Hz (Tonfolge Start)
constexpr int NOTE_END     = 1320; // Hz (Tonfolge Ende, opwaerts)

bool       lastState   = HIGH;       // letzter stabiler Button-Wert (aktiv LOW)
bool       pressed     = false;      // aktueller stabiler Zustand beim Druecken
bool       longHold    = false;      // Prueft, ob lang gedrueckt
uint32_t   pressTime   = 0;          // Zeitpunkt des gedrueckt-Ereignisses

void beep(int freq, int ms) {
  tone(PIN_BUZZER, freq);
  delay(ms);
  noTone(PIN_BUZZER);
}

} // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println(F("[HW-Test] Taster + Buzzer gestartet."));
  Serial.println(F("Taster druecken -> Tonsignal. Seriell: 'b' kurz, 'B' 1 s."));

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  beep(600, 200); // Startpieps
}

void loop() {
  // --- Serielle Buzzer-Kommandos (fuer Messung/Dauerton) ---
  if (Serial.available()) {
    const char c = Serial.read();
    switch (c) {
      case 'b': beep(1000, 100); break;
      case 'B': tone(PIN_BUZZER, 1000); delay(1000); noTone(PIN_BUZZER); break;
      default: /* unbekannt, ignorieren */ break;
    }
  }

  // --- Taster einlesen (entprellt) ---
  bool raw = digitalRead(PIN_BUTTON); // LOW = gedrueckt

  if (raw != lastState) {
    delay(DEBOUNCE_MS);      // kurzes Entprellen
    raw = digitalRead(PIN_BUTTON);
    if (raw != lastState) {
      lastState = raw;
      if (raw == LOW && !pressed) {
        pressed    = true;
        pressTime  = millis();
        longHold   = false;
        beep(880, 120);         // Drueck-Pieps
      }
    }
  }

  // --- Loslassen verarbeiten ---
  if (pressed && raw == HIGH) {
    pressed = false;
    if (longHold) {
      beep(330, 300);           // tieferer Abschlusston nach langem Halten
      Serial.println(F("[Hold] losgelassen"));
    } else {
      Serial.println(F("[Tap] kurz gedrueckt"));
    }
  }

  // --- Lang gedrueckt erkennen ---
  if (pressed && !longHold && (millis() - pressTime) > HOLD_MS) {
    longHold = true;
    // kurzer aufsteigender Sweep
    beep(NOTE_START, 80);
    beep(880, 80);
    beep(NOTE_END, 120);
    Serial.println(F("[Hold] -> aufsteigende Tonfolge (Buzzer-Lautstaerke pruefen)"));
  }
}
