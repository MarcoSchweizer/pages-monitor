#include "config.h"

#if defined(COMPONENT_HW) && COMPONENT_HW

#include "button.h"

void Button::init() {
  pinMode(PIN_BUTTON, INPUT_PULLUP);
  _lastState = digitalRead(PIN_BUTTON);
  _stableState = _lastState;
}

bool Button::pressed() {
  const bool raw = digitalRead(PIN_BUTTON);
  if (raw != _lastState) {
    _lastDebounce = millis();
    _lastState = raw;
  }
  // Zustand erst nach stabiler, entprellter Zeit übernehmen.
  if ((millis() - _lastDebounce) > 20 && raw != _stableState) {
    _stableState = raw;
    if (raw == LOW) {
      return true; // einmaliger Druckbeginn
    }
  }
  return false;
}

bool Button::held() {
  return digitalRead(PIN_BUTTON) == LOW;
}

#endif // COMPONENT_HW
