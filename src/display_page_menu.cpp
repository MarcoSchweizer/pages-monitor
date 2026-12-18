#include <Arduino.h>
#include "display_manager.h"
#include "display_figures.h" // drawBackArrowIcon, drawSettingsIcon
#include "display_pages.h"
#include "menu_item.h"       // Label & Werttext aus der Metadaten-Tabelle

// =====================================================================
// Seiten: Einstellungs-Menue & Parameter-Editor
// =====================================================================

namespace {

constexpr uint8_t VISIBLE_ROWS = 4;   // 4 * 29px = 116px -> passt locker in 170px
constexpr int     LIST_Y0      = 46;
constexpr int     ROW_H        = 29;

void drawMenuRow(const AppContext& ctx, uint8_t itemIdx, int rowY, bool selected) {
  lgfx::LGFXBase& tft = displayPanel();

  // Nur diese eine Zeile loeschen (statt fillScreen)
  tft.fillRect(0, rowY, tft.width() - 8, 28, COL_BLACK);

  const MenuItem      item   = static_cast<MenuItem>(itemIdx);
  const MenuItemInfo& info   = menuItemInfo(item);
  const uint16_t      rowCol = selected ? COL_YELLOW : COL_WHITE;
  tft.setTextSize(2);
  tft.setTextColor(rowCol);
  tft.setTextDatum(lgfx::textdatum::middle_left);
  tft.drawString(info.label, 10, rowY + 14);

  switch (item) {
    case MenuItem::EXIT:
      drawBackArrowIcon(tft, tft.width() - 28, rowY + 9, COL_BLACK, rowCol);
      break;
    case MenuItem::FIRMWARE_INFO:
      drawSubmenuArrowIcon(tft, tft.width() - 22, rowY + 9, rowCol);
      break;
    default:
      if (info.valueText) { // Wert rechts, Einheit aus der Metadaten-Tabelle
        tft.setTextDatum(lgfx::textdatum::middle_right);
        tft.drawString(info.valueText(ctx), tft.width() - 14, rowY + 14);
      }
      break;
  }
  tft.setTextDatum(lgfx::textdatum::top_left);
}

} // namespace

void renderMenuPage(const AppContext& ctx) {
  lgfx::LGFXBase& tft = displayPanel();
  constexpr uint8_t TOTAL_ITEMS = static_cast<uint8_t>(MenuItem::COUNT);

  const uint8_t sel = static_cast<uint8_t>(ctx.selectedMenuItem);

  // Scroll-Offset automatisch nachfuehren
  uint8_t scrollOff = lastScrollOff;
  if (sel < scrollOff) {
    scrollOff = sel;
  } else if (sel >= scrollOff + VISIBLE_ROWS) {
    scrollOff = sel - VISIBLE_ROWS + 1;
  }

  // 1) Vollbild nur beim ersten Betreten der Seite zeichnen
  if (!menuDrawnOnce) {
    tft.fillScreen(COL_BLACK);

    // Kopfzeile: grosses Zahnrad LINKS neben "Einstellungen" (Size 3)
    const char* title = "Einstellungen";
    tft.setTextSize(3);
    const int titleW = tft.textWidth(title);
    const int iconW  = 22;
    const int gap    = 10;
    const int startX = (tft.width() - (iconW + gap + titleW)) / 2;

    drawSettingsIcon(tft, startX, 9, COL_BLACK, COL_WHITE);
    tft.setTextColor(COL_WHITE);
    tft.setTextDatum(lgfx::textdatum::middle_left);
    tft.drawString(title, startX + iconW + gap, 20);

    // Trennlinie unter der Kopfzeile
    tft.drawFastHLine(8, 39, tft.width() - 16, COL_GREY);

    menuDrawnOnce = true;
    lastSelected  = 255;
    lastScrollOff = 255;
  }

  // 2) Wenn gescrollt wurde oder erster Draw -> sichtbare 4 Zeilen zeichnen
  if (scrollOff != lastScrollOff) {
    for (uint8_t r = 0; r < VISIBLE_ROWS; ++r) {
      const uint8_t itemIdx = scrollOff + r;
      if (itemIdx < TOTAL_ITEMS) {
        drawMenuRow(ctx, itemIdx, LIST_Y0 + r * ROW_H, itemIdx == sel);
      }
    }
    // Dezente Scrollbar rechts
    const int barTrackX = tft.width() - 5;
    const int barTrackH = VISIBLE_ROWS * ROW_H;
    const int thumbH    = max(12, barTrackH * VISIBLE_ROWS / TOTAL_ITEMS);
    const int maxOff    = TOTAL_ITEMS - VISIBLE_ROWS;
    const int thumbY    = LIST_Y0 + (maxOff > 0 ? (barTrackH - thumbH) * scrollOff / maxOff : 0);
    tft.fillRect(barTrackX, LIST_Y0, 3, barTrackH, COL_BLACK);
    tft.fillRoundRect(barTrackX, thumbY, 3, thumbH, 1, COL_GREY);

    lastScrollOff = scrollOff;
    lastSelected  = sel;
  }
  // 3) Nur Cursor bewegt innerhalb des Fensters -> nur 2 Zeilen neu zeichnen!
  else if (sel != lastSelected) {
    if (lastSelected >= scrollOff && lastSelected < scrollOff + VISIBLE_ROWS) {
      drawMenuRow(ctx, lastSelected, LIST_Y0 + (lastSelected - scrollOff) * ROW_H, false);
    }
    drawMenuRow(ctx, sel, LIST_Y0 + (sel - scrollOff) * ROW_H, true);
    lastSelected = sel;
  }
}

void renderParamEditorPage(const AppContext& ctx) {
  lgfx::LGFXBase& tft = displayPanel();
  tft.fillScreen(COL_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::top_left);

  // Titel = Parametername; der Cursor ist hier der Menue-Eintrag selbst
  const MenuItem      param = ctx.selectedMenuItem;
  const MenuItemInfo& info  = menuItemInfo(param);
  tft.drawString(info.label, 8, 4);

  // Wert gross + gelb, mittig
  String value;
  if (info.valueText) value = info.valueText(ctx);
  else                value = "-";
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(4);
  tft.setTextColor(COL_YELLOW);
  tft.drawString(value, tft.width() / 2, tft.height() / 2 - 10);

  // Bedienhinweise klein + grau, unten im sichtbaren Bereich (Rotation 1:
  // 320 x 170 px - die alte Position y=280/294 lag unterhalb des Panels)
  tft.setTextSize(1);
  tft.setTextColor(COL_GREY);
  tft.drawString("Kurz: +1   Halten: schnell", tft.width() / 2, 146);
  tft.drawString("Doppel: zurueck", tft.width() / 2, 158);
  tft.setTextDatum(lgfx::textdatum::top_left);
}
