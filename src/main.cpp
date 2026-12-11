#include <Arduino.h>

#include "config.h"
#include "display_manager.h"

DisplayManager display;

void setup() {
  display.init();

  const DepartureItem departures[3] = {
    {"74", "Filderstadt Bf",  3, true,  false},
    {"73", "Neuhausen",      11, false, false},
    {"S2", "Schorndorf",      8, true,  true}
  };

  display.renderBoard(departures, 3);
}

void loop() {
}