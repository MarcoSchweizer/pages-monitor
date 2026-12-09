#include <Arduino.h>

#include "config.h"
#include "display_manager.h"

DisplayManager display;

void setup() {
  display.init();
  display.clear(COL_RED);
}

void loop() {
  display.fill(COL_RED);
  delay(1000);
  display.fill(COL_GREEN);
  delay(1000);
  display.fill(COL_BLUE);
  delay(1000);
}
