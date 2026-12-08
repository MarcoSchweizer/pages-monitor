#pragma once
#include <Arduino.h>

// Wird von .gitlab-ci.yml als Version für den OTA-Update-Check ausgelesen.
// Bei jedem OTA-Release erhöhen!
#define FIRMWARE_VERSION "1.1.0"

// =====================================================================
// HALTESTELLEN-KONFIGURATION
// =====================================================================
//
// stopId:  KVV-Haltestellen-ID (die 700....-Nummer, siehe README)
// shortCode: Kürzel auf dem Display
// lineFilter: optionale Linienfilter ("1", "S5", "S*", "" = alle)
// destinationContains: optionale Richtungsfilter (Teilstring des Ziels)
// platformFilter: optionaler Gleisfilter ("Gleis 1", "" = alle)
//
// Die KVV-EFA-Schnittstelle ignoriert den Parameter direction_dm. Deshalb
// wird die Richtung lokal über Linie/Ziel/Gleis gefiltert.
//
// Beispiel: Von der Friedrichschule fährt die Linie 1 Richtung Heide über
// die Untermühlstraße. Von der Gritznerstraße fährt die Linie 2 Richtung
// Knielingen über die Untermühlstraße.
struct StationConfig {
  const char* stopId;
  const char* shortCode;
  const char* lineFilter;
  const char* destinationContains;
  const char* platformFilter;
};

const StationConfig STATIONS[] = {
  { "7000016", "FS", "1", "Heide",     "" }, // Durlach Friedrichschule
  { "7004499", "GS", "2", "Knielingen", "" }, // Durlach Gritznerstraße
};
constexpr size_t NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);

// =====================================================================
// ANZEIGE
// =====================================================================
constexpr int MAX_DEPARTURES      = 5;   // sichtbare Zeilen
constexpr int FETCH_LIMIT         = 10;  // pro Haltestelle abgefragte Abfahrten (größere Antworten überlaufen den SRAM des S3 ohne PSRAM)
constexpr int MAX_MINUTES_AHEAD   = 90;  // ältere/fernere Abfahrten ausblenden
constexpr int TFT_WIDTH           = 320;
constexpr int TFT_HEIGHT          = 170;
constexpr int TFT_BRIGHTNESS      = 180; // 0..255
constexpr int TFT_ROTATION        = 1;   // 1 = Querformat (Layout setzt 320x170 voraus)
constexpr int TFT_OFFSET_X        = 35;  // typisch für 1.9" 170x320 ST7789
constexpr int TFT_OFFSET_Y        = 0;
constexpr bool TFT_INVERT         = true;  // IPS-Panels meist invertiert
constexpr bool TFT_RGB_ORDER      = false; // bei vertauschten Farben auf true setzen
constexpr int TFT_SPI_FREQ_WRITE  = 40000000; // bei Bildfehlern z. B. auf 27000000 senken
constexpr bool TFT_BL_INVERT      = false;    // bei active-low Backlight auf true setzen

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
// ZEIT-INTERVALLE
// =====================================================================
constexpr unsigned long FETCH_INTERVAL_MS      = 45UL * 1000UL;               // normale Aktualisierung
constexpr unsigned long FETCH_RETRY_MS         = 30UL * 1000UL;               // Retry nach Fehler
constexpr unsigned long RENDER_INTERVAL_MS     = 15UL * 1000UL;               // Countdown/Clock neu zeichnen
constexpr unsigned long WIFI_RETRY_MS          = 15UL * 1000UL;
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 15UL * 1000UL;
constexpr unsigned long NTP_RETRY_MS           = 60UL * 1000UL;
constexpr unsigned long NTP_TIMEOUT_MS         = 15UL * 1000UL;
constexpr unsigned long OTA_INTERVAL_MS        = 24UL * 60UL * 60UL * 1000UL; // 24 h
constexpr unsigned long OTA_INITIAL_DELAY_MS   = 60UL * 1000UL;               // erster Check 60 s nach Boot

// Zeitzone: Karlsruhe (CET/CEST inkl. Sommerzeit)
constexpr char TZ_INFO[] = "CET-1CEST,M3.5.0,M10.5.0/3";
