#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// UI Controller Module
//
// Responsibilities:
// - Ein-Taster-Bedienung: Gesten der gpio-FSM an die Seiten-Handler
//   weiterreichen (SHORT=scrollen/+1, DOUBLE=auswaehlen/zurueck,
//   LONG 3s="nach Hause", LONG_REPEAT nur im Param-Edit)
// - Seiten-Zustand lebt komplett im AppContext (currentPage,
//   selectedMenuItem, firmwareCursor) - kein privater UI-State
// - Menue-Auto-Rueckkehr (checkUiTimeout), damit Fetches nie blockiert
//   bleiben
//
// Seitenkarte (siehe docs/gui.md):
//   BOARD --LONG--> MENU --LONG--> BOARD
//   MENU --DOUBLE--> PARAM_EDIT | FIRMWARE_INFO
//   FIRMWARE_INFO --DOUBLE--> SOFTWARE_INFO | (Zurueck) --> MENU
// =====================================================================

/**
 * Poll current button gesture
 * - Pure delegation to the gpio state machine (single source of truth)
 *
 * @return Detected button gesture
 */
ButtonGesture pollButtonGesture();

/**
 * Handle UI input based on detected gesture
 * - Dispatches to the handler of ctx.currentPage
 * - Ignores NONE (timestamps are only refreshed on real gestures, so
 *   UI timeout and sleep inactivity can actually elapse)
 *
 * @param gesture Detected button gesture
 * @param ctx Application context to modify
 * @return true if the gesture changed page or value (caller re-renders);
 *         false for NONE and ignored gestures (no flicker while holding)
 */
bool handleUiInput(ButtonGesture gesture, AppContext& ctx);

/**
 * Check if UI is currently busy
 * - Blocks background operations (fetch, OTA, sleep) while off the
 *   main board or while the button is held (long-press guard)
 *
 * @param ctx Application context
 * @return true if UI operations should block other processes
 */
bool uiIsBusy(const AppContext& ctx);

/**
 * Render the current UI page
 * - Delegates to the display module (page selection by ctx.currentPage)
 *
 * @param ctx Application context
 */
void renderActivePage(const AppContext& ctx);

/**
 * Check inactive timeout and return to the main board
 * - Auto-leaves menu/param/firmware pages after UI_INACTIVE_TIMEOUT_MS
 *   so background fetches resume; does NOT touch alert settings
 *
 * @param ctx Application context
 * @return true if the page was changed back to MAIN_BOARD (caller
 *         should re-render, the display still shows the old page)
 */
bool checkUiTimeout(AppContext& ctx);

// Constants for UI behavior
constexpr uint32_t UI_INACTIVE_TIMEOUT_MS = 300000; // 5 min bis Auto-Rueckkehr aufs Board
