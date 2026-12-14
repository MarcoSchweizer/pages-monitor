#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>

#include "config.h"
#include "display_manager.h"

namespace {

// ---------------------------------------------------------------------
// DFI-Farbpalette (RGB565)
// ---------------------------------------------------------------------
constexpr uint16_t COL_DFI_BG   = 0x18EB; // Tiefes DFI-Dunkelblau
constexpr uint16_t COL_DIVIDER  = 0x5B33; // Trennlinie
constexpr uint16_t COL_BUS_BLUE = 0x03B9; // VVS Bus-Blau
constexpr uint16_t COL_S2_RED   = 0xE8E4; // VVS S2-Rot
//constexpr uint16_t COL_WHITE    = 0xFFFF;
constexpr uint16_t COL_LIVE_GRN = 0x6F53; // Echtzeit-Grün (< 5 Min)

constexpr int ROW_WIDTH  = 320;
constexpr int ROW_HEIGHT = 56;

// ---------------------------------------------------------------------
// LGFX-Panelklasse (ST7789 170x320) - Konfiguration aus config.h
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

LGFX        tft;
LGFX_Sprite rowSpr(&tft);
bool        rowSprCreated = false;

void drawMiniBusIcon(LGFX_Sprite& spr, int x, int y, uint16_t bgCol) {
  spr.fillRoundRect(x, y, 13, 14, 2, COL_WHITE);
  spr.fillRect(x + 2, y + 3, 9, 5, bgCol);
  spr.fillCircle(x + 3, y + 11, 1, bgCol);
  spr.fillCircle(x + 9, y + 11, 1, bgCol);
  spr.fillRect(x + 2, y + 14, 2, 2, COL_WHITE);
  spr.fillRect(x + 9, y + 14, 2, 2, COL_WHITE);
}

void drawLiveWaves(LGFX_Sprite& spr, int cx, int cy, uint16_t col) {
  spr.drawArc(cx, cy, 4,  5,  180, 270, col);
  spr.drawArc(cx, cy, 8,  9,  180, 270, col);
  spr.drawArc(cx, cy, 12, 13, 180, 270, col);
}

} // namespace

void DisplayManager::init() {
  beginBacklight();

  tft.init();
  // GPIO12 (D6, HW-MISO): nach SPI-Init freigeben, sonst bleibt das Panel
  // schwarz. Damit ist GPIO12 als freier GPIO nutzbar (kein MISO noetig).
  releaseGpio12();

  tft.setRotation(TFT_ROTATION);
  tft.fillScreen(COL_DFI_BG);

  // Das Zeilen-Sprite wird LAZY in renderBoard() erzeugt und danach wieder
  // freigegeben (8-bit). Ein dauerhaftes 16-bit-Sprite (320x56 = 36 KB)
  // wuerde dem EFA-/OTA-TLS-Verkehr den Heap nehmen (ESP8266: ~40 KB).

  _initialized = true;
}

void DisplayManager::beginBacklight() {
  pinMode(PIN_BL, OUTPUT);
  digitalWrite(PIN_BL, HIGH);
}

void DisplayManager::releaseGpio12() {
  pinMode(PIN_GPIO12_FREE, OUTPUT);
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

void DisplayManager::drawDepartureRow(uint8_t rowIdx, const DepartureItem& item) {
  if (!_initialized || rowIdx >= 3 || !rowSprCreated) return;

  rowSpr.fillSprite(COL_DFI_BG);

  // 1. Linien-Badge links
  const int bx = 8, by = 10, bw = 58, bh = 36;
  const uint16_t badgeCol = item.isSBahn ? COL_S2_RED : COL_BUS_BLUE;
  rowSpr.fillRoundRect(bx, by, bw, bh, 7, badgeCol);
  rowSpr.setTextColor(COL_WHITE);

  if (item.isSBahn) {
    rowSpr.setTextDatum(lgfx::textdatum_t::middle_center);
    rowSpr.setFont(&fonts::FreeSansBold12pt7b);
    rowSpr.drawString(item.line, bx + bw / 2, by + bh / 2);
  } else {
    rowSpr.setTextDatum(lgfx::textdatum_t::middle_left);
    rowSpr.setFont(&fonts::FreeSansBold12pt7b);
    rowSpr.drawString(item.line, bx + 6, by + bh / 2);
    drawMiniBusIcon(rowSpr, bx + bw - 18, by + 10, badgeCol);
  }

  // 2. Zielhaltestelle (inkl. ä, ö, ü, ß)
  rowSpr.setTextDatum(lgfx::textdatum_t::middle_left);
  rowSpr.setFont(&fonts::DejaVu18);
  rowSpr.setTextColor(COL_WHITE);
  rowSpr.drawString(item.destination, 76, ROW_HEIGHT / 2);

  // 3. Abfahrtszeit rechts (überdeckt zu lange Haltestellennamen sauber)
  const int rightAreaX = 225;
  rowSpr.fillRect(rightAreaX, 0, ROW_WIDTH - rightAreaX, ROW_HEIGHT, COL_DFI_BG);

  const bool highlightSoon = item.isLive && item.minutes <= 5;
  const uint16_t timeCol   = highlightSoon ? COL_LIVE_GRN : COL_WHITE;
  rowSpr.setTextColor(timeCol);

  rowSpr.setTextDatum(lgfx::textdatum_t::bottom_right);
  rowSpr.setFont(&fonts::FreeSans9pt7b);
  rowSpr.drawString("min", ROW_WIDTH - 8, ROW_HEIGHT / 2 + 11);

  char minBuf[8];
  snprintf(minBuf, sizeof(minBuf), "%d", item.minutes);
  rowSpr.setFont(&fonts::FreeSansBold12pt7b);
  const int numRightX = ROW_WIDTH - 42;
  rowSpr.drawString(minBuf, numRightX, ROW_HEIGHT / 2 + 12);

  if (item.isLive) {
    const int numWidth = rowSpr.textWidth(minBuf);
    drawLiveWaves(rowSpr, numRightX - numWidth - 2, ROW_HEIGHT / 2 - 2, timeCol);
  }

  // 4. Trennlinie unten (für Zeile 0 und 1)
  if (rowIdx < 2) {
    rowSpr.drawFastHLine(0, ROW_HEIGHT - 1, ROW_WIDTH, COL_DIVIDER);
  }

  rowSpr.pushSprite(0, rowIdx * ROW_HEIGHT + 1);
}

void DisplayManager::renderBoard(const DepartureItem* items, uint8_t count) {
  if (!_initialized || items == nullptr) return;
  const uint8_t rows = count > 3 ? 3 : count;
  if (rows == 0) return;

  // Lazy: Sprite nur fuer die Dauer des Renderings belegen. 8-bit spart
  // weitere 18 KB ggueber 16-bit; Farben werden leicht quantisiert.
  rowSpr.setColorDepth(8);
  rowSpr.createSprite(ROW_WIDTH, ROW_HEIGHT);
  rowSprCreated = true;
  for (uint8_t i = 0; i < rows; ++i) {
    drawDepartureRow(i, items[i]);
  }
  rowSpr.deleteSprite();
  rowSprCreated = false;
}