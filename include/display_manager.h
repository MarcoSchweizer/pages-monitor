#pragma once

#include <Arduino.h>
#include <stdint.h>

#include "config.h"

// Kapselt das ST7789-Panel am ESP8266 und stellt eine schlanke
// Zeichen-API bereit. Konfiguration (Pins/Geometrie) kommt aus config.h.
// Enthält den kritischen GPIO12-Freigabe-Schritt nach tft.init().
struct DepartureItem {
  const char* line;        // z. B. "74", "73", "S2"
  const char* destination; // z. B. "Filderstadt Bf", "Schorndorf"
  int         minutes;     // Abfahrt in Minuten
  bool        isLive;      // Echtzeit-Wellen anzeigen
  bool        isSBahn;     // Rotes S-Bahn-Badge statt blauem Bus-Badge
};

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

  // VVS-Abfahrtsanzeige (3 Zeilen)
  void drawDepartureRow(uint8_t rowIdx, const DepartureItem& item);
  void renderBoard(const DepartureItem* items, uint8_t count);

private:
  void beginBacklight();
  void releaseMisoPin();
  bool _initialized = false;
};
