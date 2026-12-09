#pragma once
#include <Arduino.h>

constexpr int TFT_WIDTH = 320;
constexpr int TFT_HEIGHT = 170;
constexpr int TFT_ROTATION = 1;
constexpr int TFT_OFFSET_X = 0;
constexpr int TFT_OFFSET_Y = 0;
constexpr bool TFT_INVERT = false;
constexpr bool TFT_RGB_ORDER = false;
constexpr int TFT_SPI_FREQ_WRITE = 8000000; // 8 MHz: stabil für Dupont-Verdrahtung
constexpr int TFT_SPI_MODE = 3;
constexpr int PIN_SCK = 14;
constexpr int PIN_MOSI = 13;
constexpr int PIN_CS = 15;
constexpr int PIN_DC = 12;
constexpr int PIN_RST = 5; // D1 (GPIO5): expliziter Reset des Displays
constexpr int PIN_BL = 16;
