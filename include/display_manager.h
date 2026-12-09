#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "config.h"

// Kapselt das ST7789-Panel am ESP8266 und stellt eine schlanke
// Zeichen-API bereit. Konfiguration (Pins/Geometrie) kommt aus config.h.
// Enthält den kritischen GPIO12-Freigabe-Schritt nach tft.init().
class DisplayManager {
public:
  void init();
  void clear(uint16_t color = COL_BLACK);
  void fill(uint16_t color);                 // Vollbild färben (Test)
  void drawString(const char* text, int x, int y,
                  uint8_t size = 2, uint16_t color = COL_WHITE);
  void setRotation(int rotation);

  int width() const;
  int height() const;

private:
  void beginBacklight();
  void releaseMisoPin();
  bool _initialized = false;
};
