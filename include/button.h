#pragma once
#include <Arduino.h>
#include "config.h"

#if defined(COMPONENT_HW) && COMPONENT_HW

// Einfacher Eingabe-Helper für einen taktilen Taster (aktiv LOW, gegen GND,
// per INPUT_PULLUP). Liefert im loop() aufgerufenen, entprellten Zustand.
class Button {
public:
  void init();                      // pinConfig, INPUT_PULLUP
  bool pressed();                   // true, sobald ein einzelner Druck erkannt wurde
  bool held();                      // true, solange gedrückt (für Doppel-/Lang-Features)

private:
  unsigned long _lastDebounce = 0;
  bool _lastState = HIGH;
  bool _stableState = HIGH;
  bool _reported = false;
};

#else
class Button {};
#endif
