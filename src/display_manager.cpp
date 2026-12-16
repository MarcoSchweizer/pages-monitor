#include "display_manager.h"

// =====================================================================
// Display Manager (ST7789 170x320 via LovyanGFX) - Stub-Stand
// =====================================================================

bool displayInit() {
    // TODO(Level 1): LovyanGFX konfigurieren (config.h: TFT_*/PIN_*),
    // Startbildschirm zeigen
    return true; // Stub: ohne Display weiterlaufen (serielles Debugging)
}

void displaySetPower(bool on) {
    // TODO(Level 3): Backlight PIN_BL schalten (on ? HIGH : LOW)
}

void displayApplyBrightness(int ldrRaw, float factor) {
    // TODO(Level 3): LDR-Rohwert + Faktor -> PWM-Dimming
}

void displayRenderActivePage(const AppContext& ctx) {
    // Skizze:
    //   MAIN_BOARD    -> renderDepartures(departures, ctx.alertEnabled)
    //   SETTINGS_MENU -> renderMenu(ctx, editMode=false)
    //   PARAM_EDIT    -> renderMenu(ctx, editMode=true)
}

void displayShowStatus(const char* title, const char* sub) {
    // TODO: Lade-/Statusbild
}

void displayShowError(ErrorCode error) {
    // TODO: gesetzte ErrorFlags als Text ausgeben
}
