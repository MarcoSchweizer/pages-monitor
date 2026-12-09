#include <Arduino.h>
#include <LovyanGFX.hpp>
#include "config.h"

// ---------------------------------------------------------------------
// Display-Test: 1,9" ST7789 170x320 am ESP8266 (HW-SPI, BL=GPIO16)
// Zeichnet zyklisch Farben, Formen und Text, um Orientation/Offset der
// Panel-Fehlersuche isoliert zu prüfen (kein Netz/API/HW).
// ---------------------------------------------------------------------

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;

public:
  LGFX() {
    {
      // ESP8266: feste HW-SPI-Pins SCK=14, MOSI=13. RST=-1 (Board-RST).
      auto cfg = _bus_instance.config();
      cfg.spi_mode = TFT_SPI_MODE;
      cfg.freq_write = TFT_SPI_FREQ_WRITE;
      cfg.freq_read = 5000000;
      cfg.pin_sclk = PIN_SCK;
      cfg.pin_mosi = PIN_MOSI;
      cfg.pin_miso = -1;
      cfg.pin_dc = PIN_DC;
      cfg.spi_3wire = false;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs = PIN_CS;
      cfg.pin_rst = PIN_RST;
      cfg.panel_width = 170;
      cfg.panel_height = 320;
      cfg.offset_x = TFT_OFFSET_X;
      cfg.offset_y = TFT_OFFSET_Y;
      cfg.invert = TFT_INVERT;
      cfg.rgb_order = TFT_RGB_ORDER;
      cfg.readable = false;
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;

namespace {
constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return static_cast<uint16_t>(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

constexpr uint16_t COL_RED   = rgb565(255, 30, 30);
constexpr uint16_t COL_GREEN = rgb565(30, 255, 30);
constexpr uint16_t COL_BLUE  = rgb565(30, 30, 255);
constexpr uint16_t COL_YELLOW = rgb565(255, 255, 30);
constexpr uint16_t COL_CYAN   = rgb565(30, 255, 255);
constexpr uint16_t COL_MAGENTA = rgb565(255, 30, 255);
constexpr uint16_t COL_WHITE = rgb565(255, 255, 255);
constexpr uint16_t COL_BLACK = rgb565(0, 0, 0);

void testColors() {
  tft.fillScreen(COL_BLACK);
  int w = TFT_WIDTH / 6;
  uint16_t cols[] = {COL_RED, COL_GREEN, COL_BLUE,
                     COL_YELLOW, COL_CYAN, COL_MAGENTA};
  for (int i = 0; i < 6; ++i) tft.fillRect(i * w, 0, w, TFT_HEIGHT, cols[i]);
  Serial.println("Test: 6 Farbbalken gezeichnet");
}

void testShapes() {
  tft.fillScreen(COL_BLACK);
  int cx = TFT_WIDTH / 2, cy = TFT_HEIGHT / 2;

  tft.drawRect(4, 4, TFT_WIDTH - 8, TFT_HEIGHT - 8, COL_WHITE);
  tft.drawFastHLine(0, cy, TFT_WIDTH, COL_GREEN);
  tft.drawFastVLine(cx, 0, TFT_HEIGHT, COL_RED);

  tft.fillCircle(50, cy / 2, 22, COL_CYAN);
  tft.fillTriangle(TFT_WIDTH - 8, cy / 2, TFT_WIDTH - 42, cy / 2 - 34,
                   TFT_WIDTH - 42, cy / 2 + 34, COL_MAGENTA);
  tft.fillRoundRect(cx - 40, cy + 40, 80, 40, 10, COL_YELLOW);
  Serial.println("Test: Formen + Raster gezeichnet");
}

void testText() {
  tft.fillScreen(COL_BLACK);
  tft.setRotation(TFT_ROTATION);
  tft.setTextWrap(false);
  tft.setTextDatum(lgfx::textdatum_t::middle_center);
  tft.setFont(&lgfx::fonts::FreeSansBold24pt7b);
  tft.setTextColor(COL_WHITE, COL_BLACK);
  tft.drawString("170x320", TFT_WIDTH / 2, 30);

  tft.setFont(&lgfx::fonts::FreeSans9pt7b);
  tft.setTextColor(COL_GREEN, COL_BLACK);
  tft.drawString("ST7789 Display Test", TFT_WIDTH / 2, 68);

  tft.setTextColor(COL_YELLOW, COL_BLACK);
  tft.drawString("Rot/Gruen/Blau = OK", TFT_WIDTH / 2, 92);
  Serial.println("Test: Text gezeichnet");
}
} // namespace

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\ncatch-it Display-Test startet...");

  pinMode(PIN_BL, OUTPUT);
  digitalWrite(PIN_BL, HIGH);

  // Expliziter Hardware-Reset des Panels (RST an D1/GPIO5), damit das
  // ST7789 sauber hochfährt (BL an / Bild schwarz).
  pinMode(PIN_RST, OUTPUT);
  digitalWrite(PIN_RST, LOW);
  delay(20);
  digitalWrite(PIN_RST, HIGH);
  delay(120);

  tft.init();
  tft.setRotation(TFT_ROTATION);
  tft.setColorDepth(16);
  tft.fillScreen(COL_BLACK);

  Serial.printf("Panel %dx%d, Rotation %d\n", tft.width(), tft.height(),
                static_cast<int>(tft.getRotation()));
}

void loop() {
  testColors();
  delay(2500);
  testShapes();
  delay(2500);
  testText();
  delay(2500);
}
