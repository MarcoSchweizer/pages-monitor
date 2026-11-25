#pragma once
#include <Arduino.h>
#include <vector>
#include "kvv_client.h"

class DisplayManager {
public:
  void init();
  void showStatus(const String& title, const String& subtitle = "");
  void renderDepartures(const std::vector<Departure>& departures);
};