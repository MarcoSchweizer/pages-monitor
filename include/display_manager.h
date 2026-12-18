// display_manager.h
#pragma once
#include <LovyanGFX.hpp>
#include "types.h"

// =====================================================================
// BASIS-FARBEN (RGB565) - Display-Palette
// ---------------------------------------------------------------------
// Grundfarben für Panel, Pages & Figuren. Weitere Farben bei Bedarf
// ueber lgfx::color565(r,g,b) erzeugen.
// =====================================================================
constexpr uint16_t COL_BLACK    = 0x0000;
constexpr uint16_t COL_WHITE    = 0xFFFF;
constexpr uint16_t COL_RED      = 0xF800;
constexpr uint16_t COL_GREEN    = 0x07E0;
constexpr uint16_t COL_BLUE     = 0x001F;
constexpr uint16_t COL_YELLOW   = 0xFFE0;
constexpr uint16_t COL_ORANGE   = 0xFD20; // Verspaetung ab +3 min (Level 3)
constexpr uint16_t COL_CYAN     = 0x07FF;
constexpr uint16_t COL_MAGENTA  = 0xF81F;
constexpr uint16_t COL_GREY     = 0xC618; // helles Grau (sekundaere Werte, Hinweise)
constexpr uint16_t COL_HIGHLIGHT = 0x1905; // dunkles Grau (aktive Checklisten-Zeile)

// DFI-Palette des Abfahrts-Boards (Referenz: main-Branch)
constexpr uint16_t COL_DFI_BG      = 0x18EB; // tiefes DFI-Dunkelblau (Board-Hintergrund)
constexpr uint16_t COL_DFI_DIVIDER = 0x5B33; // Trennlinie zwischen den Zeilen
constexpr uint16_t COL_BUS_BLUE    = 0x03B9; // VVS Bus-Blau (Linien-Badge)
constexpr uint16_t COL_S2_RED      = 0xE8E4; // VVS S-Bahn-Rot (Linien-Badge)
constexpr uint16_t COL_LIVE_GRN    = 0x6F53; // Echtzeit-Gruen (Abfahrt < 5 min)

// Gemeinsame Kopfzeile der Vollbild-Seiten (Board & Boot-Checkliste)
constexpr int      HEADER_H  = 22;     // Hoehe der Kopfzeile
constexpr uint16_t HEADER_BG = 0x1947; // dezentes Dunkelblau-Grau (oder COL_HIGHLIGHT)

bool displayInit();                                    // SPI + ST7789 + Startbildschirm
void displaySetPower(bool powerOn);                    // Backlight aus/ein (PIN_BL)
void displayApplyBrightness(int ldrRaw, float factor); // LDR + Faktor -> PWM-Duty
void displayRenderActivePage(const AppContext& ctx);   // wählt Seite: Board/Menü/Param/Firmware
void displayShowStatus(const char* title, const char* sub); // Lade-/Statusbild
void displayShowError(ErrorCode error);                // gesetzte ErrorFlags als Text
void displayRenderChecklist(const char* title, const CheckItem* items,
                            uint8_t count, uint8_t activeIndex); // Boot-Checkliste
void displaySetFetching(bool active);                            

lgfx::LGFXBase& displayPanel();                        // Zeichenfläche für display_figures & Sprites
