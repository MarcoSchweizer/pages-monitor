#pragma once
#include <Arduino.h>
#include "display_manager.h"

class NetworkManager {
public:
  void ensureConnected(DisplayManager& display);
  void checkForOtaUpdate(DisplayManager& display);
};