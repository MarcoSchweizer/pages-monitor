#pragma once
#include <Arduino.h>

// =====================================================================
// DISPLAY-PINOUT & PANEL (ESP8266 NodeMCU v1.0 -> 1,9" ST7789 170x320)
// ---------------------------------------------------------------------
// Achtung ESP8266: GPIO12 (D6) ist der Hardware-MISO-Pin des SPI. Er wird
// von LovyanGFX nach tft.init() als SPI-MISO belegt und muss danach explizit
// wieder als OUTPUT freigegeben werden, sonst bleibt das Panel schwarz
// (siehe main.cpp: pinMode(PIN_DC_MISO_FREE, OUTPUT) nach tft.init()).
//
// Werte stammen aus dem verifizierten Testaufbau:
//  - DC liegt an GPIO4 (D2) -- NICHT GPIO12, das als MISO gebraucht wird.
//  - Geschrieben wird mit 8 MHz (stabil fuer Dupont-Verdrahtung).
// =====================================================================

// SPI-Bus
constexpr int PIN_SCK  = 14; // D5 (HW-SPI, fest)
constexpr int PIN_MOSI = 13; // D7 (HW-SPI, fest)
constexpr int PIN_MISO = -1; // nicht beschaltet
constexpr int PIN_DC   = 4;  // D2 (D/C-Leitung; GPIO4 = frei, nicht MISO)
constexpr int PIN_CS   = 15; // D8
constexpr int PIN_RST  = 5;  // D1
constexpr int PIN_BL   = 16; // D0 (Backlight)

// Nach tft.init() von HW-MISO befreien (kritisch, s.o.)
constexpr int PIN_DC_MISO_FREE = 12; // D6 (GPIO12, HW-MISO des ESP8266)

// SPI-Takt
constexpr int TFT_SPI_FREQ     = 8000000; // 8 MHz: stabil fuer Dupont
constexpr int TFT_SPI_MODE     = 0;

// Panel-Geometrie (ST7789: Treiber native 240x320, sichtbar 170x320)
constexpr int TFT_MEM_WIDTH  = 240;
constexpr int TFT_MEM_HEIGHT = 320;
constexpr int TFT_WIDTH      = 170;
constexpr int TFT_HEIGHT     = 320;
constexpr int TFT_OFFSET_X   = 35;
constexpr int TFT_OFFSET_Y   = 0;
constexpr bool TFT_INVERT    = true;
constexpr bool TFT_RGB_ORDER = false;
constexpr int TFT_ROTATION   = 1;

// Sonstige Panel-Flags (ST7789-Standard, selten aendern)
constexpr int  TFT_DUMMY_READ_PIXEL = 8;
constexpr int  TFT_DUMMY_READ_BITS  = 1;
constexpr bool TFT_READABLE         = false;
constexpr bool TFT_DLEN_16BIT       = false;
constexpr bool TFT_BUS_SHARED       = false;

// =====================================================================
// BASIS-FARBEN (RGB565, AdafruitGFX-kompatibel)
// ---------------------------------------------------------------------
// Damit Header/main.cpp nicht LovyanGFX inkludieren muessen, liegen hier
// die Grundfarben. Weitere Farben ueber rgb565(r,g,b) erzeugen.
// =====================================================================
constexpr uint16_t COL_BLACK = 0x0000;
constexpr uint16_t COL_WHITE = 0xFFFF;
constexpr uint16_t COL_RED   = 0xF800;
constexpr uint16_t COL_GREEN = 0x07E0;
constexpr uint16_t COL_BLUE  = 0x001F;
constexpr uint16_t COL_YELLOW = 0xFFE0;
constexpr uint16_t COL_CYAN   = 0x07FF;
constexpr uint16_t COL_MAGENTA = 0xF81F;
