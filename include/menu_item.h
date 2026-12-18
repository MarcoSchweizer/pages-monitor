// menu_item.h
#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// Menue-Metadaten: eine Wahrheitsquelle pro MenuItem
//
// Label, Wertanzeige, Schrittweite und Wertebereich lebten bisher
// doppelt bis vierfach verteilt (display_manager: Menue-Zeile +
// Param-Editor, ui_controller: Schritte, settings: Validierung).
// Diese Tabelle ist der eine Ort - Renderer, Eingabe und Persistenz
// lesen daraus.
// =====================================================================

// Wertebereiche der Parameter (Menue-Schritte UND Settings-Validierung)
constexpr float   MENU_BRIGHTNESS_MIN   = 0.0f;  // Faktor (0 = Display aus)
constexpr float   MENU_BRIGHTNESS_MAX   = 1.0f;
constexpr int16_t MENU_ALERT_OFFSET_MIN = 0;     // min Vorlauf
constexpr int16_t MENU_ALERT_OFFSET_MAX = 60;
constexpr int16_t MENU_STANDBY_MIN      = 1;     // min Inaktivitaet
constexpr int16_t MENU_STANDBY_MAX      = 60;    // Volume: 0 .. AUDIO_VOLUME_MAX (types.h)

struct MenuItemInfo {
  const char* label;                             // Menue-Zeile & Editor-Titel
  String    (*valueText)(const AppContext& ctx); // Wert als Text, nullptr = kein Wert
  void      (*adjust)(AppContext& ctx);          // einen Schritt aufwaerts (Wrap)
};

// Metadaten eines Eintrags (gueltig fuer alle MenuItem-Werte)
const MenuItemInfo& menuItemInfo(MenuItem item);
