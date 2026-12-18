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
  const int cx = x + 11;
  const int cy = y + 11;
  // 8 Zaehne im 45°-Raster
  const int8_t teeth[8][2] = {
    {  0, -8 }, {  6, -6 }, {  8,  0 }, {  6,  6 },
    {  0,  8 }, { -6,  6 }, { -8,  0 }, { -6, -6 }
  };
  for (auto& t : teeth) {
    g.fillRect(cx + t[0] - 2, cy + t[1] - 2, 5, 5, fgCol);
  }
  g.fillCircle(cx, cy, 7, fgCol);  // Zahnrad-Koerper
  g.fillCircle(cx, cy, 3, bgCol);  // Bohrung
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
  g.fillEllipse(x + 28, y + 12, 4, 12, fgCol);
  g.fillEllipse(x + 34, y + 13, 3, 11, fgCol);
  g.fillCircle(x + 36, y + 26, 9, fgCol);
  g.fillCircle(x + 39, y + 24, 1, bgCol);
  g.fillCircle(x + 45, y + 27, 1, bgCol);
  g.fillEllipse(x + 22, y + 40, 14, 11, fgCol);
  g.fillEllipse(x + 15, y + 46, 8, 5, fgCol);
  g.fillRoundRect(x + 18, y + 48, 12, 5, 2, fgCol);
  g.fillRoundRect(x + 30, y + 43, 6, 10, 2, fgCol);
  g.fillCircle(x + 7, y + 41, 5, fgCol);
}

void drawBackArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  // Pfeil nach links (Zurueck): Kopf + Schaft, ca. 14x10 px
  g.fillTriangle(x + 6, y, x + 6, y + 10, x, y + 5, fgCol);
  g.fillRect(x + 6, y + 3, 8, 4, fgCol);
}

void drawSubmenuArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t fgCol) {
  // Untermenü-Pfeil als gefuelltes Dreieck (Default-Font hat kein "►"-Glyph)
  g.fillTriangle(x, y, x, y + 10, x + 8, y + 5, fgCol);
}
