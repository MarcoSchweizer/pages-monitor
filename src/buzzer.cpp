#include "config.h"

#if defined(COMPONENT_HW) && COMPONENT_HW

#include "buzzer.h"

void Buzzer::init() {
  pinMode(PIN_BUZZER, OUTPUT);
  off();
}

void Buzzer::play(int freqHz, int durationMs) {
  tone(PIN_BUZZER, freqHz, durationMs);
}

void Buzzer::off() {
  noTone(PIN_BUZZER);
}

void Buzzer::some() {
  // Kurzer, dezenter Bestätigungston (Level 1).
  play(1200, 60);
  delay(70);
  off();
}

void Buzzer::alert() {
  // Zwei kräftige auf- und absteigende Signale für den Alarm.
  for (int i = 0; i < 3; ++i) {
    play(880, 120);
    delay(140);
    play(440, 160);
    delay(180);
  }
  off();
}

void Buzzer::melody() {
  // Kleine Startmelodie (geringe Lautstärke durch kurze Töne).
  const int notes[] = {660, 880, 990, 1320};
  for (int n : notes) {
    play(n, 90);
    delay(100);
  }
  off();
}

#endif // COMPONENT_HW
