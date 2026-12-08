#include <Arduino.h>

#include "config.h"
#include "display_manager.h"

#include <LovyanGFX.hpp>

// ---------------------------------------------------------------------
// Display-Selbsttest (COMPONENT_ONLY_DISPLAY)
//
// Bringt das 1,9"-ST7789-Panel ohne Netz/API/HW in Betrieb und durchläuft
// zyklisch Farben, Formen und Text. So lässt sich die TFT-Ansteuerung und
// Fehlersuche (Orientation, Offset, Invert, RGB-Order) isoliert testen.
// ---------------------------------------------------------------------

// Panel-Bring-up identisch zur Produktion (siehe include/config.h).
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;

public:
  LGFX() {
    {
      auto cfg = _bus_instance.config();
      cfg.spi_mode = TFT_SPI_MODE;
      cfg.freq_write = TFT_SPI_FREQ_WRITE;
      cfg.freq_read = 10000000;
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

// Primärfarben / Graustufen zum Prüfen von Farbauflösung und Rändern.
constexpr uint16_t COL_RED   = rgb565(255, 30, 30);
constexpr uint16_t COL_GREEN = rgb565(30, 255, 30);
constexpr uint16_t COL_BLUE  = rgb565(30, 30, 255);
constexpr uint16_t COL_WHITE = rgb565(255, 255, 255);
constexpr uint16_t COL_BLACK = rgb565(0, 0, 0);
constexpr uint16_t COL_MAGENTA = rgb565(255, 30, 255);
constexpr uint16_t COL_YELLOW  = rgb565(255, 255, 30);
constexpr uint16_t COL_CYAN    = rgb565(30, 255, 255);

String foldUmlauts(String text) {
  text.replace("ä", "ae");
  text.replace("ö", "oe");
  text.replace("ü", "ue");
  text.replace("Ä", "Ae");
  text.replace("Ö", "Oe");
  text.replace("Ü", "Ue");
  text.replace("ß", "ss");
  return text;
}

void testSolidColors() {
  const uint16_t colors[] = {COL_RED, COL_GREEN, COL_BLUE,
                             COL_YELLOW, COL_CYAN, COL_MAGENTA};
  const int n = sizeof(colors) / sizeof(colors[0]);
  const int w = TFT_WIDTH / n;

  tft.fillScreen(COL_BLACK);
  for (int i = 0; i < n; ++i) {
    tft.fillRect(i * w, 0, w, TFT_HEIGHT, colors[i]);
  }
}

void testShapes() {
  tft.fillScreen(COL_BLACK);
  const int cx = TFT_WIDTH / 2;
  const int cy = TFT_HEIGHT / 2;

  // Rahmen und Rasterlinien
  tft.drawRect(4, 4, TFT_WIDTH - 8, TFT_HEIGHT - 8, COL_WHITE);
  tft.drawFastHLine(0, cy, TFT_WIDTH, COL_GREEN);
  tft.drawFastVLine(cx, 0, TFT_HEIGHT, COL_RED);

  // Gefüllte Formen in den Quadranten
  tft.fillCircle(50, cy / 2, 22, COL_CYAN);
  tft.fillTriangle(TFT_WIDTH - 8, cy / 2, TFT_WIDTH - 8 - 34, cy / 2 - 34,
                   TFT_WIDTH - 8 - 34, cy / 2 + 34, COL_MAGENTA);
  tft.fillRoundRect(TFT_WIDTH / 2 - 40, cy + 40, 80, 40, 10, COL_YELLOW);

  // Kontur-Diagonale zur Orientierungsprüfung
  for (int i = 0; i < 6; ++i) {
    tft.drawLine(6, cy + 6, cx - 30, TFT_HEIGHT - 6 - i * 20, COL_WHITE);
  }
}

void testText() {
  tft.fillScreen(COL_BLACK);
  tft.setTextWrap(false);

  tft.setTextDatum(lgfx::textdatum_t::middle_center);
  tft.setFont(&lgfx::fonts::FreeSansBold24pt7b);
  tft.setTextColor(COL_WHITE, COL_BLACK);
  tft.drawString("123", TFT_WIDTH / 2, 30);

  tft.setFont(&lgfx::fonts::FreeSansBold12pt7b);
  tft.setTextColor(COL_GREEN, COL_BLACK);
  tft.drawString(foldUmlauts("Abfahrten-Monitor"), TFT_WIDTH / 2, 68);

  tft.setFont(&lgfx::fonts::FreeSans9pt7b);
  tft.setTextColor(COL_YELLOW, COL_BLACK);
  tft.drawString("Rot/Grün = Linien-Test", TFT_WIDTH / 2, 96);

  tft.setFont(&lgfx::fonts::FreeSans9pt7b);
  tft.setTextColor(COL_MAGENTA, COL_BLACK);
  tft.drawString("170x320 ST7789 farbig OK", TFT_WIDTH / 2, 118);

  // Farbstreifen-Leiste unten
  const uint16_t bars[] = {COL_RED, COL_YELLOW, COL_GREEN, COL_CYAN,
                           COL_BLUE, COL_MAGENTA, COL_WHITE};
  const int n = sizeof(bars) / sizeof(bars[0]);
  const int w = TFT_WIDTH / n;
  for (int i = 0; i < n; ++i) {
    tft.fillRect(i * w, 142, w, TFT_HEIGHT - 142, bars[i]);
  }
}

} // namespace

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("catch-it Display-Selbsttest startet...");

  pinMode(PIN_BL, OUTPUT);
  digitalWrite(PIN_BL, HIGH);

  tft.init();
  tft.setRotation(TFT_ROTATION);
  tft.setColorDepth(16);
  tft.fillScreen(COL_BLACK);

  Serial.printf("Panel %dx%d, Rotation %d\n", tft.width(), tft.height(),
                static_cast<int>(tft.getRotation()));
}

void loop() {
  testSolidColors();
  delay(2500);

  testShapes();
  delay(2500);

  testText();
  delay(2500);
}
