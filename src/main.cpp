#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI      _bus_instance;

public:
  LGFX(void) {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_mode   = 0;
      cfg.spi_3wire  = false;
      cfg.freq_write = 8000000;
      cfg.freq_read  = 8000000;
      cfg.pin_sclk   = 14; // D5
      cfg.pin_mosi   = 13; // D7
      cfg.pin_miso   = -1;
      cfg.pin_dc     = 4; // D6 (Hardware-MISO beim ESP8266!)
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }

    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs           = 15; // D8
      cfg.pin_rst          = 5;  // D1
      cfg.pin_busy         = -1;
      cfg.memory_width     = 240;
      cfg.memory_height    = 320;
      cfg.panel_width      = 170;
      cfg.panel_height     = 320;
      cfg.offset_x         = 35;
      cfg.offset_y         = 0;
      cfg.offset_rotation  = 0;
      cfg.dummy_read_pixel = 8;
      cfg.dummy_read_bits  = 1;
      cfg.readable         = false;
      cfg.invert           = true;
      cfg.rgb_order        = false;
      cfg.dlen_16bit       = false;
      cfg.bus_shared       = false;
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;

void setup() {
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH); // Backlight D0 an

  tft.init();
  pinMode(12, OUTPUT);    // WICHTIG: Löst GPIO 12 (D6) nach SPI-Init wieder vom HW-MISO!

  tft.setRotation(1);
  tft.fillScreen(TFT_RED);
}

void loop() {
  tft.fillScreen(TFT_RED);
  delay(1000);
  tft.fillScreen(TFT_GREEN);
  delay(1000);
}