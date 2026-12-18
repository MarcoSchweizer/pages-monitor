// display_pages.h - INTERNER Header des display-Moduls (liegt in src/,
// gehoert bewusst nicht zur Modul-Oberflaeche nach include/)
#pragma once
#include "types.h"

// =====================================================================
// Seiten-Renderer des display-Moduls (display_page_*.cpp), geschaltet
// von display_manager.displayRenderActivePage()
//
// Die Redraw-Marker setzt display_manager beim Seitenwechsel bzw. vor
// Statusbildern zurueck; die Seiten nutzen sie fuer Teil-Redraws. Die
// Zeichenflaeche kommt ueber displayPanel() (display_manager.h).
// =====================================================================

// Redraw-Marker (Definition in display_manager.cpp)
extern bool    boardDrawnOnce; // BOARD: Vollbild inkl. Header beim ersten Betreten
extern bool    menuDrawnOnce;  // SETTINGS_MENU
extern uint8_t lastScrollOff;  // SETTINGS_MENU: Scroll-Fenster-Offset
extern uint8_t lastSelected;   // SETTINGS_MENU: Cursor-Position
extern bool    fwDrawnOnce;    // FIRMWARE_INFO
extern uint8_t lastFwCursor;   // FIRMWARE_INFO: 0=Zurueck, 1=Software

void renderBoardPage(const AppContext& ctx);
void renderMenuPage(const AppContext& ctx);
void renderParamEditorPage(const AppContext& ctx);
void renderFirmwarePage(const AppContext& ctx);
void renderSoftwareInfoPage();
