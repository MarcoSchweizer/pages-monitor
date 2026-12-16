#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "config.h"
#include "display_manager.h"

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

bool displayInit() {
  pinMode(PIN_BL, OUTPUT);            // Backlight an
  digitalWrite(PIN_BL, HIGH);

  tft.init();
  pinMode(PIN_GPIO12_FREE, OUTPUT);   // GPIO12 nach SPI-Init freigeben (HW-MISO)
  tft.setRotation(TFT_ROTATION);

  // Startbildschirm (wird vom ersten Render ueberschrieben)
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(2);
  tft.drawString("catch-it", tft.width() / 2, tft.height() / 2);
  return true;
}

void displaySetPower(bool on) {
  // TODO(Level 3): Backlight PIN_BL schalten (on ? HIGH : LOW)
}

void displayApplyBrightness(int ldrRaw, float factor) {
  // TODO(Level 3): LDR-Rohwert + Faktor -> PWM-Dimming
}

void displayRenderActivePage(const AppContext& ctx) {
  // Skizze:
  //   MAIN_BOARD    -> renderDepartures(departures, ctx.alertEnabled)
  //   SETTINGS_MENU -> renderMenu(ctx, editMode=false)
  //   PARAM_EDIT    -> renderMenu(ctx, editMode=true)
}

void displayShowStatus(const char* title, const char* sub) {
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

void displayRenderChecklist(const char* title, const CheckItem* items,
                            uint8_t count, uint8_t activeIndex) {
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);

  tft.drawString(title, 8, 4);

  // 6 Zeilen * 22 px + Titel <= 170 px (Rotation 1: 320x170)
  for (uint8_t i = 0; i < count; ++i) {
    const int y = 26 + i * 22;
    if (i == activeIndex) {
      tft.fillRect(0, y, tft.width(), 22, COL_HIGHLIGHT);
    }
    drawCheckGlyph(tft, 16, y + 11, items[i].state);
    tft.drawString(items[i].label, 30, y + 3);
  }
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
