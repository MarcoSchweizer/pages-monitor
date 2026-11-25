#include "display_manager.h"
#include "config.h"
#include <LovyanGFX.hpp>

namespace {
  class LGFX : public lgfx::LGFX_Device {
    lgfx::Panel_ST7789 _panel_instance;
    lgfx::Bus_SPI      _bus_instance;
    lgfx::Light_PWM    _light_instance;

  public:
    LGFX(void) {
      {
        auto cfg = _bus_instance.config();
        cfg.spi_host   = SPI2_HOST;
        cfg.spi_mode   = 3;
        cfg.freq_write = 40000000;
        cfg.pin_sclk   = PIN_SCK;
        cfg.pin_mosi   = PIN_MOSI;
        cfg.pin_miso   = -1;
        cfg.pin_dc     = PIN_DC;
        _bus_instance.config(cfg);
        _panel_instance.setBus(&_bus_instance);
      }
      {
        auto cfg = _panel_instance.config();
        cfg.pin_cs          = PIN_CS;
        cfg.pin_rst         = PIN_RST;
        cfg.panel_width     = 170;
        cfg.panel_height    = 320;
        cfg.offset_x        = 35;
        cfg.offset_y        = 0;
        cfg.invert          = true;
        cfg.rgb_order       = false;
        _panel_instance.config(cfg);
      }
      {
        auto cfg = _light_instance.config();
        cfg.pin_bl      = PIN_BLK;
        cfg.invert      = false;
        cfg.freq        = 12000;
        cfg.pwm_channel = 0;
        _light_instance.config(cfg);
        _panel_instance.setLight(&_light_instance);
      }
      setPanel(&_panel_instance);
    }
  };

  LGFX tft;
}

void DisplayManager::init() {
  tft.init();
  tft.setRotation(1);     // 320 x 170 Querformat
  tft.setBrightness(180); // ~70% Helligkeit (schont 3.3V LDO)
}

void DisplayManager::showStatus(const String& title, const String& subtitle) {
  tft.startWrite();
  tft.fillScreen(TFT_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.setCursor(10, 40);
  tft.println(title);

  if (subtitle.length() > 0) {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(10, 70);
    tft.println(subtitle);
  }
  tft.endWrite();
}

void DisplayManager::renderDepartures(const std::vector<Departure>& deps) {
  tft.startWrite();
  tft.fillScreen(TFT_BLACK);

  // Kopfzeile
  tft.fillRect(0, 0, 320, 26, TFT_ORANGE);
  tft.setTextColor(TFT_BLACK, TFT_ORANGE);
  tft.setTextSize(2);
  tft.setCursor(8, 5);
  tft.print("KVV LIVE ABFAHRTEN");

  if (deps.empty()) {
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setCursor(10, 60);
    tft.print("Keine Abfahrten gefunden.");
    tft.endWrite();
    return;
  }

  int maxRows = min((int)deps.size(), 5);
  for (int i = 0; i < maxRows; i++) {
    int y = 32 + i * 27;
    const Departure& d = deps[i];

    // Linien-Badge
    tft.fillRoundRect(4, y, 42, 22, 4, TFT_DARKGREY);
    tft.setTextColor(TFT_WHITE, TFT_DARKGREY);
    tft.setTextSize(2);
    tft.setCursor(8, y + 3);
    tft.print(d.line.substring(0, 3));

    // Ziel + Stationskürzel
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.setCursor(54, y + 3);
    String label = d.destination.substring(0, 12) + " (" + d.stationCode + ")";
    tft.print(label);

    // Minuten rechtsbündig
    String minStr = (d.minutesUntil == 0) ? "jetzt" : (String(d.minutesUntil) + "m");
    tft.setTextColor(d.isRealtime ? TFT_GREEN : TFT_LIGHTGREY, TFT_BLACK);
    int textWidth = minStr.length() * 12;
    tft.setCursor(316 - textWidth, y + 3);
    tft.print(minStr);
  }

  tft.endWrite();
}