#pragma once
#include <Arduino.h>
#include <vector>

#include "config.h"
#include "efa_client.h"

#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY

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

#else
// Komponente deaktiviert (z. B. im Abfahrt-/HW-Test-Branch).
class DisplayManager {};
#endif
