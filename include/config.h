#pragma once
#include <Arduino.h>

// =====================================================================
// INTERAKTION & SENSOREN
// =====================================================================
constexpr int PIN_BUTTON = 0;   // D3 (boot-kritisch, GPIO0)
constexpr int PIN_BUZZER = 4;   // D2 (unkritisch; GPIO2 nur fuer LED)
constexpr int PIN_LDR    = A0;  // A0 (analog, 0..1.0 V)

// LDR-Dimming: duty-Rampe zwischen den Schwellen (unter DARK aus, oberhalb
// LIGHT voll, dazwischen linear). Schwellen je nach Spannungsteiler
// kalibrieren (LDR-Wert im Serial-Monitor beobachten).
constexpr int LDR_ADC_MAX         = 1023;
constexpr int LDR_DARK_THRESHOLD  = 200; // unterhalb -> Nachtmodus an
constexpr int LDR_LIGHT_THRESHOLD = 350; // oberhalb -> Nachtmodus aus

// =====================================================================
// DISPLAY-PINOUT & PANEL (ESP8266 NodeMCU v1.0 -> 1,9" ST7789 170x320)
// =====================================================================
constexpr int PIN_SCK  = 14; // D5 (HW-SPI, fest)
constexpr int PIN_MOSI = 13; // D7 (HW-SPI, fest)
constexpr int PIN_MISO = -1; // nicht beschaltet (kein MISO-Anschluss noetig)
constexpr int PIN_DC   = 16; // D0 (D/C-Leitung; digital genuegt - GPIO16 kann kein PWM)
constexpr int PIN_CS   = 15; // D8
constexpr int PIN_RST  = -1; // RES am HW-RST (kein eigener GPIO)
constexpr int PIN_BL   = 5;  // D1 (Backlight; GPIO5 ist PWM-faehig -> echtes Dimmen)
constexpr int BL_PWM_MAX = 255; // Duty-Skala (analogWriteRange in displayInit)
constexpr int PIN_GPIO12_FREE = 12; // D6 (GPIO12, HW-MISO des ESP8266)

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
// EFA-API (Verbund) & Haltestellen (VVS)
// =====================================================================
constexpr const char* EFA_BASE_URL = "https://www3.vvs.de/mngvvs/XML_DM_REQUEST";

struct StationConfig {
  const char* stopId;                // EFA-Haltestellen-ID
  const char* shortCode;             // Kürzel auf dem Display
  const char* lineFilter;            // "74", "S2", "S*", "" = alle Linien
  const char* const* destinationAny; // nullptr-terminierte Ziel-Teilstrings
  const char* platformFilter;        // "Gleis 1" oder "" = alle
};

// 1. Sielmingen Kantstraße -> Bernhausen Bahnhof / Degerloch ZOB (Linie 74)
const char* const DIR_DEGERLOCH[]  = { 
  "Bernhausen", 
  "Degerloch", 
  nullptr };

// 2. Bernhausen Bahnhof -> Richtung Stuttgart / Waiblingen / Schorndorf (S2)
const char* const DIR_SCHORNDORF[] = {
  "Schorndorf",
  "Waiblingen",
  "Endersbach",
  nullptr
};

const StationConfig STATIONS[] = {
  // stopId           Kurz  Linie  Ziel(e)          Plattform
  { "5002033",       "SI", "74", DIR_DEGERLOCH,  "" }, // Sielmingen, Kantstraße
  { "de:08116:2006", "BH", "S2", DIR_SCHORNDORF, "" }, // Bernhausen, Bahnhof
};

constexpr size_t NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);

// Anzeige & Abfrage-Parameter
constexpr int  MAX_DEPARTURES    = 4;
constexpr int  FETCH_LIMIT       = 6;
constexpr int  MAX_MINUTES_AHEAD = 90;
constexpr unsigned long FETCH_INTERVAL_MS   = 45UL * 1000UL;
constexpr unsigned long FETCH_RETRY_MS      = 30UL * 1000UL;

// =====================================================================
// ZEIT (NTP & Zeitzone)
// =====================================================================
constexpr const char* NTP_SERVER_1 = "pool.ntp.org";
constexpr const char* NTP_SERVER_2 = "de.pool.ntp.org";
// POSIX-TZ Deutschland: MEZ/MESZ, Sommerzeit automatisch
constexpr const char* TZ_INFO = "CET-1CEST,M3.5.0,M10.5.0/3";

// =====================================================================
// OTA (GitLab Generic Package Registry)
// =====================================================================
#define FIRMWARE_VERSION "1.0.0"

// Paketname in der GitLab Registry; per build_flag -D OTA_PACKAGE=... aus
// platformio.ini überschrieben (firmware/firmware_dev).
#ifndef OTA_PACKAGE
#define OTA_PACKAGE "esp8266-firmware"
#endif
constexpr unsigned long OTA_INITIAL_DELAY_MS    = 60UL * 1000UL; // erster Check nach Boot
constexpr unsigned long OTA_CHECK_INTERVAL_MS   = 24UL * 60UL * 60UL * 1000UL; // danach täglich
constexpr unsigned long OTA_RETRY_MS            = 5UL * 60UL * 1000UL; // nach Fehlversuch
