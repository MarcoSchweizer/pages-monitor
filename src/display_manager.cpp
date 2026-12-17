#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <time.h>
#include "config.h"
#include "display_manager.h"
#include "display_figures.h"
#include "efa_client.h"
#include "net_manager.h" // wifiGetLocalIp (Firmware-Seite)

// =====================================================================
// Display Manager (ST7789 170x320 via LovyanGFX)
// =====================================================================

// Panel-Konfiguration (ST7789 170x320) - Werte aus config.h
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  LGFX() {
    auto b = _bus.config();      // SPI-Bus
    b.pin_sclk   = PIN_SCK;
    b.pin_mosi   = PIN_MOSI;
    b.pin_miso   = PIN_MISO;
    b.pin_dc     = PIN_DC;
    b.freq_write = TFT_SPI_FREQ;
    _bus.config(b);
    _panel.setBus(&_bus);

    auto p = _panel.config();    // Panel
    p.pin_cs        = PIN_CS;
    p.pin_rst       = PIN_RST;
    p.memory_width  = TFT_MEM_WIDTH;
    p.memory_height = TFT_MEM_HEIGHT;
    p.panel_width   = TFT_WIDTH;
    p.panel_height  = TFT_HEIGHT;
    p.offset_x      = TFT_OFFSET_X;
    p.offset_y      = TFT_OFFSET_Y;
    p.invert        = TFT_INVERT;
    p.rgb_order     = TFT_RGB_ORDER;
    _panel.config(p);
    setPanel(&_panel);
  }
};
LGFX tft;

static bool       checklistDrawnOnce  = false;
static uint8_t    lastChecklistActive = 255;
static uint8_t    lastChecklistCount  = 0;
static CheckState lastChecklistStates[8]; // reicht fuer bis zu 8 Boot-Checks

bool displayInit() {
  analogWriteRange(BL_PWM_MAX);       // Duty-Skala fixieren (core-abhaengiger Default)
  analogWrite(PIN_BL, BL_PWM_MAX);    // Backlight an (Splash hell)

  tft.init();
  pinMode(PIN_GPIO12_FREE, OUTPUT);   // GPIO12 nach SPI-Init freigeben (HW-MISO)
  tft.setRotation(TFT_ROTATION);

  // Startbildschirm (wird vom ersten Render ueberschrieben)
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(2);
  tft.drawString("catch-it", tft.width() / 2, tft.height() / 2);

  checklistDrawnOnce = false;
  return true;
}

// =====================================================================
// Backlight & Dimmen (PIN_BL/GPIO5: PWM via analogWrite)
// =====================================================================
static bool blPower    = true;       // displaySetPower-Zustand (LIGHT_SLEEP schaltet ab)
static int  wantedDuty = BL_PWM_MAX; // Ziel-Duty aus displayApplyBrightness

static void blApply() { analogWrite(PIN_BL, blPower ? wantedDuty : 0); }

void displaySetPower(bool powerOn) {
  if (blPower == powerOn) return;
  blPower = powerOn;
  blApply();
}

void displayApplyBrightness(int ldrRaw, float factor) {
  // Sanfte Rampe: unter DARK aus, oberhalb LIGHT voll, dazwischen linear.
  // Der Nutzer-Faktor skaliert das Ergebnis (0.0 = aus, 1.0 = volle Rampe).
  int duty = 0;
  if (ldrRaw >= LDR_LIGHT_THRESHOLD) {
    duty = BL_PWM_MAX;
  } else if (ldrRaw > LDR_DARK_THRESHOLD) {
    duty = (ldrRaw - LDR_DARK_THRESHOLD) * BL_PWM_MAX /
           (LDR_LIGHT_THRESHOLD - LDR_DARK_THRESHOLD);
  }
  duty = static_cast<int>(duty * factor);

  if (duty != wantedDuty) {  // nur bei Aenderung schreiben (jede Loop-Iteration)
    wantedDuty = duty;
    blApply();
  }
}

// =====================================================================
// Seiten (Pages) - Abfahrts-Board & Einstellungs-Menue
// =====================================================================
namespace {

constexpr int BOARD_ROW_Y0  = 26;   // erste Abfahrtszeile unter der Kopfzeile
constexpr int BOARD_ROW_H   = 48;   // 3 Zeilen: 26 + 3*48 = 170 (Displayhoehe)
constexpr int BOARD_BADGE_X = 8;    // Linien-Badge (abgerundet, Referenz-Design)
constexpr int BOARD_BADGE_Y = 6;    // Badge-Rand innerhalb der Zeile
constexpr int BOARD_BADGE_W = 58;
constexpr int BOARD_BADGE_H = 36;
constexpr int BOARD_DEST_X  = 76;   // Ziel hinter dem Badge (DejaVu18)
constexpr int BOARD_DEST_W  = 152;  // Zielbreite bis zu den Live-Wellen

constexpr int      HEADER_H  = 22;     // Hoehe der Kopfzeile (BOARD_ROW_Y0 ist 26)
constexpr uint16_t HEADER_BG = 0x1947; // dezentes Dunkelblau-Grau (oder COL_HIGHLIGHT)
constexpr int      FETCH_DOT_X = 52;   // rechts neben dem Buzzer-Icon
constexpr int      FETCH_DOT_Y = 11;   // vertikal mittig in 22px Header
constexpr int      FETCH_DOT_R = 4;    // Radius des Punktes

bool isSbahn(const String& line) {
  return line.length() > 0 && (line[0] == 'S' || line[0] == 's');
}

void drawDestTruncated(const String& dest, int x, int y, int maxW) {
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
  g.drawArc(cx, cy, 4,  5,  180, 270, col);
  g.drawArc(cx, cy, 8,  9,  180, 270, col);
  g.drawArc(cx, cy, 12, 13, 180, 270, col);
}

static bool boardDrawnOnce = false;
static bool lastAlertEnabled = true;

void renderBoardPage(const AppContext& ctx) {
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
    // Nur diese eine Zeile loeschen -> kaum sichtbares Flackern
    tft.fillRect(0, y, tft.width(), BOARD_ROW_H, COL_DFI_BG);
    if (i < MAX_DEPARTURES - 1) { // Trennlinie, auch wenn die Zeile leer bleibt
      tft.drawFastHLine(0, y + BOARD_ROW_H - 1, tft.width(), COL_DFI_DIVIDER);
    }

    if (i >= count) continue; // Alte Zeile leer lassen, falls weniger Abfahrten

    const Departure& d = deps[i];

    // 1) Linien-Badge (S-Bahn rot, Bus blau) mit weisser Liniennummer
    const uint16_t badgeCol = isSbahn(d.line) ? COL_S2_RED : COL_BUS_BLUE;
    tft.fillRoundRect(BOARD_BADGE_X, y + BOARD_BADGE_Y,
                      BOARD_BADGE_W, BOARD_BADGE_H, 7, badgeCol);
    tft.setFont(&fonts::FreeSansBold12pt7b);
    tft.setTextColor(COL_WHITE);
    if (isSbahn(d.line)) {
      tft.setTextDatum(lgfx::textdatum::middle_center);
      tft.drawString(d.line, BOARD_BADGE_X + BOARD_BADGE_W / 2,
                     y + BOARD_BADGE_Y + BOARD_BADGE_H / 2);
    } else {
      tft.setTextDatum(lgfx::textdatum::middle_left);
      tft.drawString(d.line, BOARD_BADGE_X + 6,
                     y + BOARD_BADGE_Y + BOARD_BADGE_H / 2);
      drawBusIcon(tft, BOARD_BADGE_X + BOARD_BADGE_W - 18,
                  y + BOARD_BADGE_Y + 11, badgeCol, COL_WHITE);
    }

    // 2) Zielhaltestelle (DejaVu18, inkl. ae/oe/ue/SS)
    tft.setTextDatum(lgfx::textdatum::middle_left);
    tft.setFont(&fonts::DejaVu18);
    tft.setTextColor(COL_WHITE);
    drawDestTruncated(d.destination, BOARD_DEST_X, y + BOARD_ROW_H / 2,
                      BOARD_DEST_W);

    // 3) Minuten rechts: Zahl + "min" (Referenz-Layout), Live-Wellen bei
    //    Echtzeit; Verzoegerung orange/rot hat Vorrang vor Live-Gruen
    long minutes = static_cast<long>(d.departureEpoch - now) / 60;
    if (minutes < 0) minutes = 0;
    if (minutes > MAX_MINUTES_AHEAD) minutes = MAX_MINUTES_AHEAD; // Anzeige-Cap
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

    if (d.isRealtime) {
      drawLiveWaves(tft, numRightX - tft.textWidth(minBuf) - 2,
                    y + BOARD_ROW_H / 2 - 2, timeCol);
    }
    tft.setTextDatum(lgfx::textdatum::top_left);
  }

  tft.setFont(&fonts::Font0); // Default-Font zurueck (Menue/Statusseiten)
  tft.setTextDatum(lgfx::textdatum::top_left);
}

// Untermenü-Pfeil als gefuelltes Dreieck (Default-Font hat kein "►"-Glyph)
static void drawSubmenuArrow(lgfx::LGFXBase& g, int x, int y, uint16_t col) {
  g.fillTriangle(x, y, x, y + 10, x + 8, y + 5, col);
}

// =====================================================================
// Menue-Zustand fuer Teil-Redraw & Scroll-Fenster (in namespace { ... })
// =====================================================================
static bool    menuDrawnOnce = false;
static uint8_t lastScrollOff = 0;
static uint8_t lastSelected  = 255;

void drawMenuRow(const AppContext& ctx, uint8_t itemIdx, int rowY, bool selected) {
  static const char* LABELS[] = {
    "Zurueck", "Helligkeit", "Alarmvorlauf", "Lautstaerke", "Standby", "Firmware"
  };

  // Nur diese eine Zeile loeschen (statt fillScreen)
  tft.fillRect(0, rowY, tft.width() - 8, 28, COL_BLACK);

  const uint16_t rowCol = selected ? COL_YELLOW : COL_WHITE;
  tft.setTextSize(2);
  tft.setTextColor(rowCol);
  tft.setTextDatum(lgfx::textdatum::middle_left);
  tft.drawString(LABELS[itemIdx], 10, rowY + 14);

  switch (static_cast<MenuItem>(itemIdx)) {
    case MenuItem::EXIT:
      drawBackArrowIcon(tft, tft.width() - 28, rowY + 9, COL_BLACK, rowCol);
      break;
    case MenuItem::BRIGHTNESS_FACTOR:
      tft.setTextDatum(lgfx::textdatum::middle_right);
      tft.drawString(String(static_cast<int>(ctx.brightnessFactor * 100)) + "%",
                     tft.width() - 14, rowY + 14);
      break;
    case MenuItem::ALERT_OFFSET:
      tft.setTextDatum(lgfx::textdatum::middle_right);
      tft.drawString(String(ctx.alertOffsetMin) + " min",
                     tft.width() - 14, rowY + 14);
      break;
    case MenuItem::VOLUME:
      tft.setTextDatum(lgfx::textdatum::middle_right);
      tft.drawString(String(ctx.volume) + " %",
                     tft.width() - 14, rowY + 14);
      break;
    case MenuItem::STANDBY_TIMEOUT:
      tft.setTextDatum(lgfx::textdatum::middle_right);
      tft.drawString(String(ctx.standbyTimeoutMin) + " min",
                     tft.width() - 14, rowY + 14);
      break;
    case MenuItem::FIRMWARE_INFO:
      drawSubmenuArrow(tft, tft.width() - 22, rowY + 9, rowCol);
      break;
    default:
      break;
  }
  tft.setTextDatum(lgfx::textdatum::top_left);
}

void renderMenuPage(const AppContext& ctx) {
  constexpr uint8_t TOTAL_ITEMS  = static_cast<uint8_t>(MenuItem::COUNT);
  constexpr uint8_t VISIBLE_ROWS = 4;   // 4 * 29px = 116px -> passt locker in 170px
  constexpr int     LIST_Y0      = 46;
  constexpr int     ROW_H        = 29;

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
  tft.fillScreen(COL_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::top_left);

  // Titel = Parametername; der Cursor ist hier der Menue-Eintrag selbst
  static const char* NAMES[] =
      { "", "Helligkeit", "Alarmvorlauf", "Lautstaerke", "Standby", "" };
  const MenuItem param = ctx.selectedMenuItem;
  tft.drawString(NAMES[static_cast<uint8_t>(param)], 8, 4);

  // Wert gross + gelb, mittig
  String value;
  switch (param) {
    case MenuItem::BRIGHTNESS_FACTOR: value = String(static_cast<int>(ctx.brightnessFactor * 100)) + "%"; break;
    case MenuItem::ALERT_OFFSET:      value = String(ctx.alertOffsetMin) + " min";    break;
    case MenuItem::VOLUME:            value = String(ctx.volume) + " %";             break;
    case MenuItem::STANDBY_TIMEOUT:   value = String(ctx.standbyTimeoutMin) + " min"; break;
    default:                          value = "-"; break;
  }
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(4);
  tft.setTextColor(COL_YELLOW);
  tft.drawString(value, tft.width() / 2, tft.height() / 2 - 10);

  // Bedienhinweise klein + grau
  tft.setTextSize(1);
  tft.setTextColor(COL_GREY);
  tft.drawString("Kurz: +1   Halten: schnell", tft.width() / 2, 280);
  tft.drawString("Doppel: zurueck", tft.width() / 2, 294);
  tft.setTextDatum(lgfx::textdatum::top_left);
}

static bool    fwDrawnOnce = false;
static uint8_t lastFwCursor = 255;

static void drawFirmwareCursorRows(uint8_t cursor) {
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
  drawSubmenuArrow(tft, tft.width() - 18, 142, selSw ? COL_YELLOW : COL_WHITE);

  tft.setTextDatum(lgfx::textdatum::top_left);
}

void renderFirmwarePage(const AppContext& ctx) {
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
  tft.fillScreen(COL_BLACK);

  // Grosser Hase von der Seite mittig, Caption darunter
  drawFirmwareIcon(tft, tft.width() / 2 - 28, tft.height() / 2 - 44, COL_BLACK, COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextColor(COL_GREY);
  tft.drawString("catch it", tft.width() / 2, tft.height() / 2 + 34);
  tft.setTextDatum(lgfx::textdatum::top_left);
}

} // namespace

void displayRenderActivePage(const AppContext& ctx) {
  checklistDrawnOnce = false;
  if (ctx.currentPage != UiPage::MAIN_BOARD)    boardDrawnOnce = false;
  if (ctx.currentPage != UiPage::SETTINGS_MENU) menuDrawnOnce  = false;
  if (ctx.currentPage != UiPage::FIRMWARE_INFO) fwDrawnOnce    = false;
  switch (ctx.currentPage) {
    case UiPage::MAIN_BOARD:    renderBoardPage(ctx);       break;
    case UiPage::SETTINGS_MENU: renderMenuPage(ctx);        break;
    case UiPage::PARAM_EDIT:    renderParamEditorPage(ctx); break;
    case UiPage::FIRMWARE_INFO: renderFirmwarePage(ctx);    break;
    case UiPage::SOFTWARE_INFO: renderSoftwareInfoPage();   break;
    default:                    renderBoardPage(ctx);       break;
  }
}

void displayShowStatus(const char* title, const char* sub) {
  checklistDrawnOnce = false;
  boardDrawnOnce     = false;
  menuDrawnOnce      = false;
  fwDrawnOnce        = false;
  // Lade-/Statusbild: Titel oben, optionale Info-Zeile darunter
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.drawString(title, tft.width() / 2, tft.height() / 2 - 16);
  if (sub && sub[0]) {
    tft.drawString(sub, tft.width() / 2, tft.height() / 2 + 16);
  }
}

// =====================================================================
// Checklisten-Glyphen (Haken / X / Spinner / offener Kreis)
// =====================================================================
static void drawCheckGlyph(lgfx::LGFXBase& g, int cx, int cy, CheckState state) {
  switch (state) {
    case CheckState::PASS:
      g.fillCircle(cx, cy, 6, COL_GREEN);
      g.drawLine(cx - 3, cy,     cx - 1, cy + 3, COL_WHITE);  // Haken
      g.drawLine(cx - 1, cy + 3, cx + 4, cy - 3, COL_WHITE);
      g.drawLine(cx - 3, cy + 1, cx - 1, cy + 4, COL_WHITE);
      g.drawLine(cx - 1, cy + 4, cx + 4, cy - 2, COL_WHITE);
      break;
    case CheckState::FAIL:
      g.fillCircle(cx, cy, 6, COL_RED);
      g.drawLine(cx - 3, cy - 3, cx + 3, cy + 3, COL_WHITE);  // X
      g.drawLine(cx - 3, cy + 3, cx + 3, cy - 3, COL_WHITE);
      g.drawLine(cx - 4, cy - 3, cx + 2, cy + 3, COL_WHITE);
      g.drawLine(cx - 4, cy + 3, cx + 2, cy - 3, COL_WHITE);
      break;
    case CheckState::RUNNING:
      for (int a = 0; a < 360; a += 90) {                     // 4 Bogen mit Luecken
        g.drawArc(cx, cy, 6, 5, a + 10, a + 70, COL_CYAN);
      }
      break;
    case CheckState::PENDING:
    default:
      g.drawCircle(cx, cy, 6, COL_BLUE);
      break;
  }
}

static void drawChecklistRow(const CheckItem& item, uint8_t i, bool active) {
  const int y  = 26 + i * 20;
  const uint16_t bg = active ? COL_HIGHLIGHT : COL_BLACK;

  tft.fillRect(0, y, tft.width(), 20, bg);
  drawCheckGlyph(tft, 16, y + 10, item.state);

  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);
  tft.setTextColor(COL_WHITE, bg);
  tft.drawString(item.label, 30, y + 2);
}

void displayRenderChecklist(const char* title, const CheckItem* items,
                            uint8_t count, uint8_t activeIndex) {
  if (!checklistDrawnOnce || count != lastChecklistCount) {
    tft.fillScreen(COL_BLACK);

    // Header-Zeile: erst Hintergrund, dann Text
    tft.fillRect(0, 0, tft.width(), HEADER_H, HEADER_BG);
    tft.setTextSize(2);
    tft.setTextDatum(lgfx::textdatum::middle_left);
    tft.setTextColor(COL_WHITE, HEADER_BG);
    tft.drawString(title, 8, HEADER_H / 2);

    // Alle Zeilen sofort zeichnen (inkl. PENDING)
    for (uint8_t i = 0; i < count; ++i) {
      drawChecklistRow(items[i], i, i == activeIndex);
      if (i < 8) lastChecklistStates[i] = items[i].state;
    }

    checklistDrawnOnce  = true;
    lastChecklistCount  = count;
    lastChecklistActive = activeIndex;
    return;
  }

  // Danach nur noch geaenderte Zeilen (Icon / Hintergrundmarkierung) updaten
  for (uint8_t i = 0; i < count; ++i) {
    const bool stateChanged  = (i < 8 && items[i].state != lastChecklistStates[i]);
    const bool activeChanged = ((i == activeIndex) != (i == lastChecklistActive));
    if (stateChanged || activeChanged) {
      drawChecklistRow(items[i], i, i == activeIndex);
      if (i < 8) lastChecklistStates[i] = items[i].state;
    }
  }
  lastChecklistActive = activeIndex;
}

void displayShowError(ErrorCode error) {
  // Zeichnet nur bei geaenderter Fehlermaske neu (SYS_ERROR ruft jede
  // Loop-Iteration auf); aeussert sich als "steht das Fehlerbild"
  static ErrorCode lastShown = 0xFFFF;
  if (error == lastShown) return;
  lastShown = error;

  struct FlagText {
    ErrorCode   flag;
    const char* text;
  };
  static const FlagText FLAGS[] = {
    { GPIO_ERR,    "GPIO"    },
    { DISPLAY_ERR, "Display" },
    { WIFI_ERR,    "WLAN"    },
    { TIME_ERR,    "Time"    },
    { OTA_ERR,     "OTA"     },
    { EFA_ERR,     "EFA"     },
    { AUDIO_ERR,   "Audio"   },
    { SYS_ERR,     "System"  },
  };

  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);
  tft.drawString("System Error", 8, 4);

  // Eine Zeile pro gesetztem Flag, rotes X wie in der Boot-Checkliste
  int y = 30;
  for (auto& f : FLAGS) {
    if (!(error & f.flag)) continue;
    if (y + 22 > tft.height() - 16) break;  // Platz fuer Hinweiszeile
    drawCheckGlyph(tft, 16, y + 11, CheckState::FAIL);
    tft.drawString(f.text, 30, y + 3);
    y += 22;
  }

  tft.setTextSize(1);
  tft.drawString("Press button to restart", 8, tft.height() - 12);
}

void displaySetFetching(bool active) {
  if (!boardDrawnOnce) return;
  
  if (active) {
    tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, COL_GREEN);
  } else {
    tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, HEADER_BG);
  }
}

lgfx::LGFXBase& displayPanel() { return tft; }
