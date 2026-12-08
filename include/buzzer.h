#pragma once
#include <Arduino.h>
#include "config.h"

#if defined(COMPONENT_HW) && COMPONENT_HW

// Ansteuerung eines passiven Piezo-Buzzers über die tone()-API.
class Buzzer {
public:
  void init();
  void some();                    // kurzer Bestätigungston
  void alert();                   // auffälliges Alarm-Muster („Jetzt losgehen!“)
  void melody();                  // kleine Startmelodie
  void off();

private:
  void play(int freqHz, int durationMs);
};

#else
class Buzzer {};
#endif
