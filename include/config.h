#pragma once
#include <Arduino.h>

// Versionsnummer für GitLab OTA (wird von .gitlab-ci.yml ausgelesen)
#define FIRMWARE_VERSION "1.0.0"

// =====================================================================
// HALTESTELLEN-KONFIGURATION (Durlach -> Richtung Untermühlstraße)
// =====================================================================
struct StationConfig {
  const char* stopId;      // Start-Haltestelle
  const char* directionId; // Ziel-/Richtungshaltestelle (leer "" = alle)
  const char* shortCode;   // Kürzel für die Anzeige (max. 2-3 Zeichen)
};

// TODO: Platzhalter durch ermittelte 700...-IDs ersetzen
const StationConfig STATIONS[] = {
  { "ID_FRIEDRICHSCHULE", "ID_UNTERMUEHLSTRASSE", "FS" }, // Durlach Friedrichschule
  { "ID_GRITZNERSTRASSE", "ID_UNTERMUEHLSTRASSE", "GS" }  // Durlach Gritznerstraße
};
const int NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);

// =====================================================================
// DISPLAY-PINOUT (ESP32-C3 SuperMini -> 1.9" ST7789 170x320)
// =====================================================================
constexpr int PIN_SCK  = 4;   // SCL / SCK
constexpr int PIN_MOSI = 6;   // SDA / MOSI
constexpr int PIN_CS   = 7;   // CS
constexpr int PIN_DC   = 3;   // DC / RS
constexpr int PIN_RST  = 10;  // RES / RST
constexpr int PIN_BLK  = 5;   // BLK (Hintergrundbeleuchtung PWM)

// =====================================================================
// INTERVALLE
// =====================================================================
constexpr unsigned long FETCH_INTERVAL_MS = 45UL * 1000UL;               // 45 Sekunden
constexpr unsigned long OTA_INTERVAL_MS   = 24UL * 60UL * 60UL * 1000UL; // 24 Stunden