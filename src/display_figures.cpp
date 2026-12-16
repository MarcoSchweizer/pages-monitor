#include "display_figures.h"
#include "display_manager.h" // COL_* Display-Palette

void drawBusIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillRoundRect(x, y, 13, 14, 2, fgCol);  // Bus-Karosserie
  g.fillRect(x + 2, y + 3, 9, 5, bgCol);    // Fenster
  g.fillCircle(x + 3, y + 11, 1, bgCol);    // Räder
  g.fillCircle(x + 9, y + 11, 1, bgCol);
}

void drawTrainIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillRoundRect(x, y, 15, 10, 2, fgCol);  // Wagenkasten
  g.fillRect(x + 2, y + 2, 11, 3, bgCol);   // Fensterband
  g.fillCircle(x + 3, y + 11, 2, bgCol);    // Räder
  g.fillCircle(x + 11, y + 11, 2, bgCol);
}

void drawSettingsIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  const int cx = x + 7;
  const int cy = y + 7;
  // 8 Zähne als 3x3-Quadrate im 45°-Raster um den Körper
  const int8_t teeth[8][2] = {
    { 0, -5}, { 4, -4}, { 5,  0}, { 4,  4},
    { 0,  5}, {-4,  4}, {-5,  0}, {-4, -4}
  };
  for (auto& t : teeth) {
    g.fillRect(cx + t[0] - 1, cy + t[1] - 1, 3, 3, fgCol);
  }
  g.fillCircle(cx, cy, 4, fgCol);  // Zahnrad-Körper
  g.fillCircle(cx, cy, 2, bgCol);  // Bohrung
}

void drawWifiIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  const int cx = x + 7;
  const int cy = y + 8;              // Mittelpunkt unten (Punkt), Bogen nach oben
  g.fillCircle(cx, cy, 1, fgCol);    // Sende-Punkt
  g.fillArc(cx, cy, 3, 4, 225.0f, 315.0f, fgCol);  // innerer Bogen
  g.fillArc(cx, cy, 6, 7, 225.0f, 315.0f, fgCol);  // äußerer Bogen
}

void drawBuzzerIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillRect(x, y + 4, 2, 4, fgCol);               // Treiber-Box
  g.fillTriangle(x + 2, y + 4, x + 2, y + 8, x + 6, y + 1, fgCol);   // Membrane oben
  g.fillTriangle(x + 2, y + 4, x + 2, y + 8, x + 6, y + 11, fgCol);  // Membrane unten
  g.fillArc(x + 5, y + 6, 3, 4, 300.0f, 420.0f, fgCol);  // Welle klein (rechts offen)
  g.fillArc(x + 5, y + 6, 6, 7, 300.0f, 420.0f, fgCol);  // Welle groß
}

void drawFirmwareIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillEllipse(x + 4, y + 4, 1, 4, fgCol);  // Ohren
  g.fillEllipse(x + 8, y + 4, 1, 4, fgCol);
  g.fillCircle(x + 6, y + 11, 4, fgCol);     // Kopf
  g.fillCircle(x + 4, y + 10, 1, bgCol);     // Augen
  g.fillCircle(x + 8, y + 10, 1, bgCol);
  g.fillCircle(x + 6, y + 12, 1, bgCol);     // Nase
}

void drawBackArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  // Pfeil nach links (Zurueck): Kopf + Schaft, ca. 14x10 px
  g.fillTriangle(x + 6, y, x + 6, y + 10, x, y + 5, fgCol);
  g.fillRect(x + 6, y + 3, 8, 4, fgCol);
}
