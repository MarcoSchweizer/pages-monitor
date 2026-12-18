#include <Arduino.h>
#include "display_manager.h"
#include "display_figures.h"
#include "display_pages.h"
#include "config.h"     // MAX_DEPARTURES, MAX_MINUTES_AHEAD, DELAY_*/LIVE_SOON_MIN
#include "efa_client.h" // efaDepartures - Zeilen des Boards
#include <time.h>

// =====================================================================
// Seite: Abfahrts-Board (DFI-Design)
// =====================================================================

namespace {

constexpr int BOARD_ROW_Y0  = 26;   // erste Abfahrtszeile unter der Kopfzeile
constexpr int BOARD_ROW_H   = 48;   // 3 Zeilen: 26 + 3*48 = 170 (Displayhoehe)
constexpr int BOARD_BADGE_X = 8;    // Linien-Badge (abgerundet, Referenz-Design)
constexpr int BOARD_BADGE_Y = 12;   // Badge-Rand innerhalb der Zeile (12/12)
constexpr int BOARD_BADGE_W = 50;
constexpr int BOARD_BADGE_H = 24;
constexpr int BOARD_DEST_X  = 64;   // Ziel hinter dem Badge (DejaVu9)
constexpr int BOARD_DEST_W  = 200;  // Zielbreite bis zu den Live-Wellen

constexpr int FETCH_DOT_X = 52;     // rechts neben dem Buzzer-Icon
constexpr int FETCH_DOT_Y = 11;     // vertikal mittig in 22px Header
constexpr int FETCH_DOT_R = 4;      // Radius des Punktes

bool isSbahn(const String& line) {
  return line.length() > 0 && (line[0] == 'S' || line[0] == 's');
}

void drawDestTruncated(lgfx::LGFXBase& tft, const String& dest, int x, int y, int maxW) {
  // DejaVu18: an der tatsaechlichen Breite kuerzen, ".." markiert den Schnitt
  String shown = dest;
  if (tft.textWidth(shown) > maxW) {
    while (shown.length() > 1 && tft.textWidth(shown + "..") > maxW) {
      shown.remove(shown.length() - 1);
    }
    shown += "..";
  }
  tft.drawString(shown, x, y);
}

void drawLiveWaves(lgfx::LGFXBase& g, int cx, int cy, uint16_t col) {
  // Drei Bogen nach oben links (Referenz-Design): Echtzeit-Daten vorhanden
  g.drawArc(cx, cy, 2, 3, 180, 270, col);
  g.drawArc(cx, cy, 4, 5, 180, 270, col);
  g.drawArc(cx, cy, 6, 7, 180, 270, col);
}

// Eine Abfahrtszeile: Linien-Badge, Ziel, Minutenzahl (Live-Farbe + Wellen)
void drawBoardRow(lgfx::LGFXBase& tft, const Departure& d, time_t now, int y) {
  // 1) Linien-Badge (S-Bahn rot, Bus blau) mit weisser Liniennummer
  const uint16_t badgeCol = isSbahn(d.line) ? COL_S2_RED : COL_BUS_BLUE;
  tft.fillRoundRect(BOARD_BADGE_X, y + BOARD_BADGE_Y,
                    BOARD_BADGE_W, BOARD_BADGE_H, 6, badgeCol);
  tft.setFont(&fonts::FreeSansBold12pt7b); // falls Badge zu klein: 9pt7b
  tft.setTextColor(COL_WHITE);
  if (isSbahn(d.line)) {
    tft.setTextDatum(lgfx::textdatum::middle_center);
    tft.drawString(d.line, BOARD_BADGE_X + BOARD_BADGE_W / 2,
                   y + BOARD_BADGE_Y + BOARD_BADGE_H / 2 + 2);
  } else {
    tft.setTextDatum(lgfx::textdatum::middle_left);
    tft.drawString(d.line, BOARD_BADGE_X + 3,
                   y + BOARD_BADGE_Y + BOARD_BADGE_H / 2 + 1);
    drawBusIcon(tft, BOARD_BADGE_X + BOARD_BADGE_W - 18,
                y + BOARD_BADGE_Y + BOARD_BADGE_H / 2 - 7, badgeCol, COL_WHITE);
  }

  // 2) Zielhaltestelle (DejaVu18 -> kraeftiger & inkl. ä/ö/ü/ß)
  tft.setTextDatum(lgfx::textdatum::middle_left);
  tft.setFont(&fonts::DejaVu18);
  tft.setTextColor(COL_WHITE);
  drawDestTruncated(tft, d.destination, BOARD_DEST_X, y + BOARD_ROW_H / 2,
                    BOARD_DEST_W);

  // 3) Minuten rechts: Zahl (12pt Bold) + "min" (9pt Regular)
  long minutes = static_cast<long>(d.departureEpoch - now) / 60;
  if (minutes < 0) minutes = 0;
  if (minutes > MAX_MINUTES_AHEAD) minutes = MAX_MINUTES_AHEAD;
  uint16_t timeCol = COL_WHITE;
    if (d.isRealtime) {
    if      (d.delayMin >= DELAY_RED_MIN)    timeCol = COL_RED;
    else if (d.delayMin >= DELAY_ORANGE_MIN) timeCol = COL_ORANGE;
    else if (minutes <= LIVE_SOON_MIN)       timeCol = COL_LIVE_GRN;
    else                                     timeCol = COL_YELLOW;
  }
    tft.setTextColor(timeCol);
  tft.setTextDatum(lgfx::textdatum::bottom_right);
  tft.setFont(&fonts::FreeSans9pt7b);
  tft.drawString("min", tft.width() - 8, y + BOARD_ROW_H / 2 + 11);

  char minBuf[4];
  snprintf(minBuf, sizeof(minBuf), "%ld", minutes);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  const int numRightX = tft.width() - 42;
  tft.drawString(minBuf, numRightX, y + BOARD_ROW_H / 2 + 12);
  /*
  if (d.isRealtime) {
    drawLiveWaves(tft, numRightX - tft.textWidth(minBuf) - 2,
                  y + BOARD_ROW_H / 2 - 2, timeCol);
  }
  */                
  tft.setTextDatum(lgfx::textdatum::top_left);
}

} // namespace

static bool lastAlertEnabled = true; // Buzzer-Icon nur bei Aenderung neu zeichnen

void renderBoardPage(const AppContext& ctx) {
  lgfx::LGFXBase& tft = displayPanel();
  const time_t now = time(nullptr);
  char clock[6] = "";
  strftime(clock, sizeof(clock), "%H:%M", localtime(&now));

  // 1) Vollbild + statische Header-Elemente nur beim ersten Betreten
  if (!boardDrawnOnce) {
    tft.fillScreen(COL_DFI_BG);
    tft.fillRect(0, 0, tft.width(), HEADER_H, HEADER_BG);
    drawWifiIcon(tft, 8, 4, HEADER_BG);
    boardDrawnOnce = true;
    lastAlertEnabled = !ctx.alertEnabled; // Erzwingt einmaliges Zeichnen des Buzzer-Icons
  }

  // 2) Buzzer-Icon nur neu zeichnen, wenn sich alertEnabled geaendert hat
  if (ctx.alertEnabled != lastAlertEnabled) {
    tft.fillRect(26, 2, 18, 18, HEADER_BG);
    drawBuzzerIcon(tft, 28, 3, HEADER_BG, ctx.alertEnabled ? COL_WHITE : COL_GREY);
    if (!ctx.alertEnabled) {
      tft.fillTriangle(28, 16, 31, 16, 41, 4, COL_GREY);
      tft.fillTriangle(28, 16, 38, 4, 41, 4, COL_GREY);
    }
    lastAlertEnabled = ctx.alertEnabled;
  }

  // Gruenen Fetch-Punkt im Header wieder entfernen
  tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, HEADER_BG);

  // 3) Uhrzeit aktualisieren (mit Hintergrundfarbe HEADER_BG -> kein fillRect noetig!)
  tft.setTextSize(2);
  tft.setTextColor(COL_WHITE, HEADER_BG);
  tft.setTextDatum(lgfx::textdatum::middle_right);
  tft.drawString(clock, tft.width() - 8, HEADER_H / 2);
  
  tft.setTextSize(1);

  // 4) Abfahrts-Bereich: zeilenweise aktualisieren statt fillScreen
  const std::vector<Departure>& deps = efaDepartures();
  if (deps.empty()) {
    tft.fillRect(0, BOARD_ROW_Y0, tft.width(), tft.height() - BOARD_ROW_Y0, COL_DFI_BG);
    tft.setTextDatum(lgfx::textdatum::middle_center);
    tft.setFont(&fonts::DejaVu18);
    tft.setTextColor(COL_RED);
    tft.drawString("Keine Abfahrten", tft.width() / 2, tft.height() / 2 + 10);
    tft.setFont(&fonts::Font0);
    tft.setTextDatum(lgfx::textdatum::top_left);
    return;
  }

  const uint8_t count = deps.size() > MAX_DEPARTURES ? MAX_DEPARTURES : deps.size();
  tft.setTextDatum(lgfx::textdatum::top_left);

  for (uint8_t i = 0; i < MAX_DEPARTURES; ++i) {
    const int y = BOARD_ROW_Y0 + i * BOARD_ROW_H;
    tft.fillRect(0, y, tft.width(), BOARD_ROW_H, COL_DFI_BG);
    if (i < MAX_DEPARTURES - 1) {
      tft.drawFastHLine(0, y + BOARD_ROW_H - 1, tft.width(), COL_DFI_DIVIDER);
    }
    if (i < count) drawBoardRow(tft, deps[i], now, y);
  }

  tft.setFont(&fonts::Font0);
  tft.setTextDatum(lgfx::textdatum::top_left);
}

void displaySetFetching(bool active) {
  // Gruener Punkt im Header waehrend des Fetches (nur wenn das Board
  // ueberhaupt gezeichnet ist)
  if (!boardDrawnOnce) return;

  lgfx::LGFXBase& tft = displayPanel();
  if (active) {
    tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, COL_GREEN);
  } else {
    tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, HEADER_BG);
  }
}
