#pragma once
#include <Arduino.h>
#include <vector>
#include "kvv_client.h"

class DisplayManager {
public:
  void init();
  void showStatus(const String& title, const String& subtitle = "",
                  uint16_t accent = 0);
  void renderDepartures(const std::vector<Departure>& departures,
                        bool online, bool stale);

private:
  void drawHeader(bool online, bool stale);
  void drawRow(int index, const Departure& departure, int minutes);
  bool _initialized = false;
};
