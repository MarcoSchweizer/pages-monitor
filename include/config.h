#pragma once
#include <Arduino.h>

// =====================================================================
// DISPLAY-PINOUT & PANEL (ESP8266 NodeMCU v1.0 -> 1,9" ST7789 170x320)
// ---------------------------------------------------------------------
// Ziel-Konfiguration (Stand HW-Plan):
//  - RES haengt am HW-RST (PIN_RST = -1); nicht auf einen GPIO legen, denn
//    der Reset passiert eh nur einmal beim Boot -> kein Spielwert.
//  - BL bleibt auf GPIO16 (D0): einziger Pin mit Software-Dimming + Aus
//    (Level 3 Nachtmodus, Level 4 Energiesparen). Nicht an 3V3 legen,
//    sonst sind beide Levels unmoeglich.
//  - GPIO12 (D6) = HW-MISO des ESP8266. Da das Display kein MISO braucht,
//    wird er nach tft.init() explizit als INPUT freigegeben und bleibt
//    damit als freier GPIO nutzbar.
//  - DC liegt an GPIO5 (D1) -- NICHT GPIO12, das sonst frei bleibt.
//    (Layout: Display-Pins D0+D1 nebeneinander, Peripherie D2+D3 nebeneinander.)
//  - Geschrieben wird mit 8 MHz (stabil fuer Dupont-Verdrahtung).
// =====================================================================

// SPI-Bus
constexpr int PIN_SCK  = 14; // D5 (HW-SPI, fest)
constexpr int PIN_MOSI = 13; // D7 (HW-SPI, fest)
constexpr int PIN_MISO = -1; // nicht beschaltet (kein MISO-Anschluss noetig)
constexpr int PIN_DC   = 5;  // D1 (D/C-Leitung; GPIO5, nicht MISO)
constexpr int PIN_CS   = 15; // D8
constexpr int PIN_RST  = -1; // RES am HW-RST (kein eigener GPIO)
constexpr int PIN_BL   = 16; // D0 (Backlight; Software-Dimming/Aus, s.o.)

// GPIO12 (D6, HW-MISO): nach tft.init() von HW-MISO befreien (kritisch, s.o.),
// damit er als gewoehnlicher Input frei nutzbar bleibt.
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
// INTERAKTION & SENSOREN (Zukunftspfad, ESP8266 NodeMCU v1.0)
// ---------------------------------------------------------------------
// Noch nicht verdrahtet. Diese Pins sind fuer die Lernpfad-Levels 1-4
// vorgesehen (Taster, Buzzer ab Level 1; LDR-Dimming ab Level 3).
// Alle Werte koennen sich noch aendern, Markierungen sind final.
//
// Boot-kritisch: GPIO0 (Taster) muss beim Einschalten HIGH sein. Beim Flashen
// den Taster NICHT gedrueckt halten (Flash-Modus).
//
// Jeder GPIO des ESP8266 (ausser GPIO16) ist interruptfaehig via
// attachInterrupt() -- es gibt KEINE separaten Interrupt-Pins.
// =====================================================================

// Taster (ab Level 1; Interrupt + INPUT_PULLUP, gegen GND)
constexpr int PIN_BUTTON = 0;   // D3 (boot-kritisch, GPIO0)

// Piezo-Buzzer (ab Level 1; passiv, Frequenz via tone())
// Auf GPIO4 (D2) statt GPIO2: GPIO2 treibt die Onboard-LED, die beim Tonen
// sonst sichtbar mitblinkt. GPIO2 bleibt damit frei/fuer andere Zwecke.
// Layout: Peripherie-Pins D2+D3 nebeneinander.
constexpr int PIN_BUZZER = 4;   // D2 (unkritisch; GPIO2 nur fuer LED)

// LDR-Lichtsensor (ab Level 3; analoges Dimmen)
// Achtung: A0 ist der EINZIGE analoge Input und misst nur 0..1.0 V
// (nicht 3.3 V). Spannungsteiler am LDR auf ~1 V Peak auslegen,
// sonst ist ab ~1 V nur noch "voll" messbar.
constexpr int PIN_LDR    = A0;  // A0 (analog, 0..1.0 V)

// Frei verfuegbare GPIOs fuer weitere Erweiterungen:
//  - GPIO12 (D6)  frei (Display braucht kein MISO; nach init freigegeben)
//  - GPIO2  (D4)  frei (Onboard-LED; nicht fuer Buzzer/DC belegt)
//  - GPIO1/3 (D9/D10 = TX/RX) nur als Notfall, seriell belegt.
// Nicht fuer neue Signale nutzbar: GPIO13/14 (SPI), GPIO15/16 (Display,
// CS/BL), GPIO4 (Buzzer), GPIO5 (DC), GPIO0 (Taster).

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

// =====================================================================
// EFA-API (Verbund) & Haltestellen (VVS)
// ---------------------------------------------------------------------
// Der EFA-Client ist Verbund-unabhängig. Verbund-Basis + Haltestellen liegen
// hier. Aktuell: VVS (Stuttgart-Fils), Haltestelle Sielmingen, Kantstraße.
// Siehe docs/adr/adr001_vvs-anbindung.md.
// =====================================================================

// VVS-EFA-Endpunkt (Abfahrten). Stopfinder liegt z. B. unter
// https://www3.vvs.de/mngvvs/XML_STOPFINDER_REQUEST
constexpr const char* EFA_BASE_URL =
    "https://www3.vvs.de/mngvvs/XML_DM_REQUEST";

// Jede Haltestelle: stopId + Anzeige-Kürzel + optionaler Linien-/Ziel-Filter.
// destinationAny = nullptr-terminierte Liste von Ziel-Teilstrings: eine Abfahrt
// wird angezeigt, wenn ihr Ziel EINEN der Einträge enthält. Leere/nur-null-Liste
// = alle Richtungen. So lässt sich die gewünschte Richtung (z. B. nach
// Bernhausen/Degerloch) festlegen.
struct StationConfig {
  const char* stopId;             // EFA-Haltestellen-ID, z. B. "5002033"
  const char* shortCode;          // Kürzel auf dem Display, z. B. "SI"
  const char* lineFilter;         // "74", "S*", "" = alle Linien
  const char* const* destinationAny; // siehe oben (nullptr-terminiert)
  const char* platformFilter;     // "Gleis 1" oder "" = alle
};

// Richtung Sielmingen -> Bernhausen Bahnhof / Degerloch ZOB (gleiche Fahrt).
// Nürtingen ZOB (Gegenrichtung) bleibt dadurch ausgeblendet.
const char* const DIR_DEGERLOCH[] = { "Bernhausen", "Degerloch", nullptr };

const StationConfig STATIONS[] = {
  // stopId     Kurz  Linie  Ziel(e)             Plattform
  { "5002033", "SI", "74", DIR_DEGERLOCH, "" },  // Sielmingen, Kantstraße
};

constexpr size_t NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);

// Anzeige & Abfrage-Parameter
constexpr int  MAX_DEPARTURES    = 3;   // sichtbare Zeilen
// FETCH_LIMIT klein halten: Jede VVS-stopEvent ist ~3,5 KB. Real bricht der
// TLS-Stream (WiFiClientSecure) hier schon bei ~17-18 KB ab (read<want bei
// connected=0 -> IncompleteInput). limit=3 -> ~9 KB (empirisch stabil, siehe
// AGENTS.md). Entspricht 1:1 der Anzeige (MAX_DEPARTURES=3).
constexpr int  FETCH_LIMIT       = 3;   // pro Haltestelle abgefragte Abfahrten
constexpr int  MAX_MINUTES_AHEAD = 90;  // Abfahrten weiter als 90 min ausblenden
constexpr unsigned long FETCH_INTERVAL_MS   = 45UL * 1000UL; // normale Aktualisierung
constexpr unsigned long FETCH_RETRY_MS      = 30UL * 1000UL; // Retry nach Fehler
