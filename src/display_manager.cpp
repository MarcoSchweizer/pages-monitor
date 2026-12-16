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
  // TODO: Lade-/Statusbild
}

void displayShowError(ErrorCode error) {
  // TODO: gesetzte ErrorFlags als Text ausgeben
}

lgfx::LGFXBase& displayPanel() { return tft; }
