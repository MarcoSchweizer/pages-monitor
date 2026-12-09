#pragma once
#include <Arduino.h>

// Hinweis (Display-Test-Branch):
// Das Panel (ST7789 170x320) ist aktuell HART in src/main.cpp über die
// LovyanGFX-`config()`-Aufrufe konfiguriert, weil die kritische
// DC-Pin-Freigabe (GPIO12 vom HW-MISO loslösen nach tft.init()) nur dort
// sinnvoll untergebracht ist. Sobald die Display-Konfig in ein eigenes
// Modul wandert, kommen die Panel-/Pin-Konstanten hierher.
