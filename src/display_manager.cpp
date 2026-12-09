#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#include "config.h"
#include "display_manager.h"

namespace {

// ---------------------------------------------------------------------
// LGFX-Panelklasse (ST7789 170x320) – Konfiguration aus config.h.
// ---------------------------------------------------------------------
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI      _bus_instance;

public:
  LGFX(void) {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_mode   = TFT_SPI_MODE;
      cfg.spi_3wire  = false;
      cfg.freq_write = TFT_SPI_FREQ;
      cfg.freq_read  = TFT_SPI_FREQ;
      cfg.pin_sclk   = PIN_SCK;
      cfg.pin_mosi   = PIN_MOSI;
      cfg.pin_miso   = PIN_MISO;
      cfg.pin_dc     = PIN_DC;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }

    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs           = PIN_CS;
      cfg.pin_rst          = PIN_RST;
      cfg.pin_busy         = -1;
      cfg.memory_width     = TFT_MEM_WIDTH;
      cfg.memory_height    = TFT_MEM_HEIGHT;
      cfg.panel_width      = TFT_WIDTH;
      cfg.panel_height     = TFT_HEIGHT;
      cfg.offset_x         = TFT_OFFSET_X;
      cfg.offset_y         = TFT_OFFSET_Y;
      cfg.offset_rotation  = 0;
      cfg.dummy_read_pixel = TFT_DUMMY_READ_PIXEL;
      cfg.dummy_read_bits  = TFT_DUMMY_READ_BITS;
      cfg.readable         = TFT_READABLE;
      cfg.invert           = TFT_INVERT;
      cfg.rgb_order        = TFT_RGB_ORDER;
      cfg.dlen_16bit       = TFT_DLEN_16BIT;
      cfg.bus_shared       = TFT_BUS_SHARED;
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;

} // namespace

void DisplayManager::init() {
  beginBacklight();

  tft.init();
  // Kritisch: GPIO12 (D6, HW-MISO) nach SPI-Init wieder als OUTPUT freigeben,
  // sonst bleibt das Panel schwarz.
  releaseMisoPin();

  tft.setRotation(TFT_ROTATION);
  _initialized = true;
}

void DisplayManager::beginBacklight() {
  pinMode(PIN_BL, OUTPUT);
  digitalWrite(PIN_BL, HIGH);
}

void DisplayManager::releaseMisoPin() {
  pinMode(PIN_DC_MISO_FREE, OUTPUT);
}

void DisplayManager::clear(uint16_t color) {
  if (!_initialized) return;
  tft.fillScreen(color);
}

void DisplayManager::fill(uint16_t color) {
  if (!_initialized) return;
  tft.fillScreen(color);
}

void DisplayManager::drawString(const char* text, int x, int y, uint8_t size,
                                uint16_t color) {
  if (!_initialized) return;
  tft.setTextSize(size);
  tft.setTextColor(color);
  tft.setCursor(x, y);
  tft.println(text);
}

void DisplayManager::setRotation(int rotation) {
  if (_initialized) tft.setRotation(rotation);
}

int DisplayManager::width() const {
  return tft.width();
}

int DisplayManager::height() const {
  return tft.height();
}
