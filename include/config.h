#pragma once
#include <Arduino.h>

// Wird von .gitlab-ci.yml als Version für den OTA-Update-Check ausgelesen.
// Bei jedem OTA-Release erhöhen!
#define FIRMWARE_VERSION "1.2.0"

// =====================================================================
// KOMPONENTEN-AUSWAHL
// ---------------------------------------------------------------------
// Standardmäßig ist das komplette Kit aktiv. In den Komponenten-Test-
// Branches wird über den jeweiligen build_flag genau ein Modul aktiviert:
//
//   pio run -e esp8266 -D COMPONENT_ONLY_API      (nur Abfahrts-API + Serial)
//   pio run -e esp8266 -D COMPONENT_ONLY_DISPLAY  (nur Display-Demo)
//   pio run -e esp8266 -D COMPONENT_ONLY_HW       (nur Button + Buzzer)
//
// Ist keines der COMPONENT_ONLY_*-Defines gesetzt, laufen alle Module an.
// =====================================================================
#if defined(COMPONENT_ONLY_API)
  #define COMPONENT_API 1
  #define COMPONENT_DISPLAY 0
  #define COMPONENT_HW 0
#elif defined(COMPONENT_ONLY_DISPLAY)
  #define COMPONENT_API 0
  #define COMPONENT_DISPLAY 1
  #define COMPONENT_HW 0
#elif defined(COMPONENT_ONLY_HW)
  #define COMPONENT_API 0
  #define COMPONENT_DISPLAY 0
  #define COMPONENT_HW 1
#else
  #define COMPONENT_API 1
  #define COMPONENT_DISPLAY 1
  #define COMPONENT_HW 1
#endif

// =====================================================================
// EFA-API (Verbund/Operator)
// ---------------------------------------------------------------------
// Der EFA-Client ist Verbund-unabhängig. Parameter gehören hierher:
// - EFA_BASE_URL:  Basis-URL des EFA-Dienstes (KVV-Prototyp)
// - FETCH_LIMIT:   pro Haltestelle abgefragte Abfahrten
// - MAX_MINUTES_AHEAD: ältere/fernere Abfahrten ausblenden
// - STATIONS[]:    Haltestellen mit optionalem Linien-/Ziel-/Gleisfilter.
//   Für das VVS-Kit werden Haltestellen/Linien hier nur ersetzt.
// =====================================================================
#define EFA_BASE_URL "https://projekte.kvv-efa.de/sl3-alone/XML_DM_REQUEST"

struct StationConfig {
  const char* stopId;             // z. B. "7000016" (KVV) bzw. VVS-ID
  const char* shortCode;          // Kürzel auf dem Display, z. B. "FS"
  const char* lineFilter;         // "1", "S5", "S*", "" = alle
  const char* destinationContains; // Teilstring des Ziels, "" = alle
  const char* platformFilter;     // "Gleis 1", "" = alle
};

// Beispielkonfiguration (KVV Karlsruhe / Durlach) – für das VVS-Kit hier
// die gewünschten Haltestellen eintragen (siehe README "Konfiguration").
const StationConfig STATIONS[] = {
  { "7000016", "FS", "1", "Heide",     "" }, // Durlach Friedrichschule
  { "7004499", "GS", "2", "Knielingen", "" }, // Durlach Gritznerstraße
};
constexpr size_t NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);

constexpr int MAX_DEPARTURES    = 5;   // sichtbare Zeilen
constexpr int FETCH_LIMIT       = 10;  // pro Haltestelle abgefragte Abfahrten
                                       // (ESP8266: wenig SRAM, Antwort < ~30 KB halten)
constexpr int MAX_MINUTES_AHEAD = 90;  // Ausblenden nach 90 Minuten

// =====================================================================
// DISPLAY (ESP8266 NodeMCU -> 1,9" ST7789 170x320, HW-SPI)
// ---------------------------------------------------------------------
// ESP8266 nutzt feste HW-SPI-Pins: SCK=GPIO14(MOSI=GPIO13). CS/DC/RST/BL
// sind frei belegbar. BL hängt an GPIO16 (D0) -> nur On/Off (kein PWM auf
// GPIO16). Andere Pins (nicht 16) könnten per analogWrite gedimmt werden.
// =====================================================================
#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY
constexpr int TFT_WIDTH          = 320;
constexpr int TFT_HEIGHT         = 170;
constexpr int TFT_BRIGHTNESS     = 180; // Referenzwert; wird hier nur On/Off genutzt
constexpr int TFT_ROTATION       = 1;   // 1 = Querformat (Layout setzt 320x170 voraus)
constexpr int TFT_OFFSET_X       = 35;  // typisch für 1,9" 170x320 ST7789
constexpr int TFT_OFFSET_Y       = 0;
constexpr bool TFT_INVERT        = true;   // IPS-Panels meist invertiert
constexpr bool TFT_RGB_ORDER     = false;  // bei vertauschten Farben auf true
constexpr int TFT_SPI_FREQ_WRITE = 20000000; // ESP8266-HSPI; bei Bildfehlern senken
constexpr int TFT_SPI_MODE       = 3;

constexpr int PIN_SCK  = 14;  // D5  (HW-SPI, fest)
constexpr int PIN_MOSI = 13;  // D7  (HW-SPI, fest)
constexpr int PIN_CS   = 15;  // D8
constexpr int PIN_DC   = 12;  // D6  (frei, HW-SPI-MOSI nicht kollidierend)
constexpr int PIN_RST  = -1;  // an Board-RST angeschlossen (software-reset)
constexpr int PIN_BL   = 16;  // D0  (Backlight On/Off)
#endif

// =====================================================================
// BUTTON & BUZZER (ESP8266 NodeMCU)
// =====================================================================
#if defined(COMPONENT_HW) && COMPONENT_HW
constexpr int PIN_BUTTON = 0;  // D3  (taktiiler Taster gegen GND, INPUT_PULLUP)
constexpr int PIN_BUZZER = 2;  // D4  (passiver Piezo, tone())
#endif

// =====================================================================
// ZEIT-INTERVALLE
// =====================================================================
constexpr unsigned long FETCH_INTERVAL_MS       = 45UL * 1000UL;  // normale Aktualisierung
constexpr unsigned long FETCH_RETRY_MS          = 30UL * 1000UL;  // Retry nach Fehler
constexpr unsigned long RENDER_INTERVAL_MS      = 15UL * 1000UL;  // Countdown/Clock neu zeichnen
constexpr unsigned long WIFI_RETRY_MS           = 15UL * 1000UL;
constexpr unsigned long WIFI_CONNECT_TIMEOUT_MS = 15UL * 1000UL;
constexpr unsigned long NTP_RETRY_MS            = 60UL * 1000UL;
constexpr unsigned long NTP_TIMEOUT_MS          = 15UL * 1000UL;
constexpr unsigned long OTA_INTERVAL_MS         = 24UL * 60UL * 60UL * 1000UL; // 24 h
constexpr unsigned long OTA_INITIAL_DELAY_MS    = 60UL * 1000UL; // erster Check 60 s nach Boot

// Zeitzone als Posix-TZ-String (ESP8266: configTime + setTz akzeptiert diesen).
constexpr char TZ_INFO[] = "CET-1CEST,M3.5.0,M10.5.0/3";
