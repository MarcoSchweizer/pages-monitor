#include <Arduino.h>
#include "display_manager.h"
#include "display_figures.h" // drawBackArrowIcon, drawSubmenuArrowIcon, drawFirmwareIcon
#include "display_pages.h"
#include "config.h"      // FIRMWARE_VERSION
#include "net_manager.h" // wifiGetLocalIp (IP auf der Firmware-Seite)

// =====================================================================
// Seiten: Firmware-Info & Software-Info (Easter Egg)
// =====================================================================

namespace {

void drawFirmwareCursorRows(uint8_t cursor) {
  lgfx::LGFXBase& tft = displayPanel();

  // Zeile 0: Zurueck (y = 8)
  const bool selBack = (cursor == 0);
  tft.fillRect(0, 4, tft.width(), 24, COL_BLACK);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_left);
  tft.setTextColor(selBack ? COL_YELLOW : COL_WHITE);
  tft.drawString("Zurueck", 8, 16);
  drawBackArrowIcon(tft, tft.width() - 24, 11, COL_BLACK, selBack ? COL_YELLOW : COL_WHITE);

  // Zeile 1: Software (y = 136 -> endet bei 160 <= 170 px!)
  const bool selSw = (cursor == 1);
  tft.fillRect(0, 134, tft.width(), 26, COL_BLACK);
  tft.setTextColor(selSw ? COL_YELLOW : COL_WHITE);
  tft.drawString("Software", 8, 147);
  drawSubmenuArrowIcon(tft, tft.width() - 18, 142, selSw ? COL_YELLOW : COL_WHITE);

  tft.setTextDatum(lgfx::textdatum::top_left);
}

} // namespace

void renderFirmwarePage(const AppContext& ctx) {
  lgfx::LGFXBase& tft = displayPanel();

  if (!fwDrawnOnce) {
    tft.fillScreen(COL_BLACK);
    tft.setTextSize(2);
    tft.setTextDatum(lgfx::textdatum::top_left);

    // Statische Infos nur einmal zeichnen: Version (y = 38..62)
    tft.setTextColor(COL_WHITE);
    tft.drawString("Version", 8, 38);
    tft.setTextColor(COL_GREY);
    tft.drawString(FIRMWARE_VERSION, 24, 58);

    // IP (y = 84..108)
    tft.setTextColor(COL_WHITE);
    tft.drawString("IP", 8, 84);
    const String ip = wifiGetLocalIp().toString();
    tft.setTextColor(COL_GREY);
    tft.drawString(ip, 24, 104);

    // Trennlinie vor "Software"
    tft.drawFastHLine(8, 128, tft.width() - 16, COL_GREY);

    fwDrawnOnce  = true;
    lastFwCursor = 255;
  }

  if (ctx.firmwareCursor != lastFwCursor) {
    drawFirmwareCursorRows(ctx.firmwareCursor);
    lastFwCursor = ctx.firmwareCursor;
  }
}

void renderSoftwareInfoPage() {
  lgfx::LGFXBase& tft = displayPanel();
  tft.fillScreen(COL_BLACK);

  // Grosser Hase von der Seite mittig, Caption darunter
  drawFirmwareIcon(tft, tft.width() / 2 - 28, tft.height() / 2 - 44, COL_BLACK, COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextColor(COL_GREY);
  tft.drawString("catch it", tft.width() / 2, tft.height() / 2 + 34);
  tft.setTextDatum(lgfx::textdatum::top_left);
}
