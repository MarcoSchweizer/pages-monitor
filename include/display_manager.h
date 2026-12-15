// display_manager.h
#pragma once
#include "types.h"

bool displayInit();                                    // SPI + ST7789 + Startscreen
void displaySetPower(bool on);                         // Backlight aus/ein (PIN_BL)
void displayApplyBrightness(int ldrRaw, float factor); // LDR-Wert + Faktor -> Dimmen
void displayRenderActivePage(const AppContext& ctx);   // wählt Main-Board oder Settings-Menü
void displayShowStatus(const char* title, const char* sub); // Lade-/Statusbild
void displayShowError(ErrorCode error);                // gesetzte ErrorFlags als Text
