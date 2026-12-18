#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "config.h"
#include "display_manager.h"
#include "display_figures.h"
#include "display_pages.h" // Seiten-Renderer + Redraw-Marker

// =====================================================================
// Display Manager (ST7789 170x320 via LovyanGFX) - Fassade des Moduls:
// Panel-Init, Backlight/Dimmen, Boot-Checkliste, Fehlerbild und die
// Weiche auf die aktive Seite. Die Seiten-Renderer liegen in
// display_page_*.cpp (interner Header: display_pages.h).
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

// Redraw-Marker der Seiten (extern deklariert in display_pages.h)
bool    boardDrawnOnce = false;
bool    menuDrawnOnce  = false;
uint8_t lastScrollOff  = 0;
uint8_t lastSelected   = 255;
bool    fwDrawnOnce    = false;
uint8_t lastFwCursor   = 255;

// Checklisten-Zustand (Teil-Redraw der Boot-Pruefzeilen)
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
// Seiten-Weiche & Statusbilder
// =====================================================================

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

lgfx::LGFXBase& displayPanel() { return tft; }
