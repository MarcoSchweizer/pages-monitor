#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// UI Controller Module
//
// Responsibilities:
// - Managing current UI page state
// - Handling button gestures
// - Navigation through menu systems
// - Parameter editing
// - Providing non-blocking UI feedback
// =====================================================================

/**
 * Poll current button gesture with debouncing
 * - Checks ISR-managed button state
 * - Handles debounce timing internally
 * - Returns gesture type based on timing
 *
 * @return Detected button gesture
 */
ButtonGesture pollButtonGesture();

/**
 * Handle UI input based on detected gesture
 * - Updates AppContext based on current page
 * - Handles MAIN_BOARD, SETTINGS_MENU, PARAM_EDIT modes
 * - Manages navigation, selection, and parameter changes
 *
 * @param gesture Detected button gesture
 * @param ctx Application context to modify
 */
void handleUiInput(ButtonGesture gesture, AppContext& ctx);

/**
 * Check if UI is currently busy
 * - Should block background operations (fetch, OTA)
 * - Returns true during menu navigation
 * - Returns false when on main screen or after idle timeout
 *
 * @param ctx Application context
 * @return true if UI operations should block other processes
 */
bool uiIsBusy(const AppContext& ctx);

/**
 * Render the current UI page
 * - Calls appropriate render function based on ctx.currentPage
 * - Updates display with current context
 * - Handles page transitions
 *
 * @param ctx Application context
 */
void renderActivePage(const AppContext& ctx);

/**
 * Set UI page to specific value
 * - Handles page transition cleanup
 * - Resets cursor position for new page
 * - Updates ctx
 *
 * @param page UI page to set
 * @param ctx Application context
 */
void setUiPage(UiPage page, AppContext& ctx);

/**
 * Enter parameter edit mode
 * - Saves current context for potential cancel
 * - Sets ctx to PARAM_EDIT mode
 * - Highlights current parameter
 *
 * @param ctx Application context
 */
void enterParamEdit(AppContext& ctx);

/**
 * Exit parameter edit mode
 * - Saves or discards changes based on user action
 * - Returns to previous page
 *
 * @param saveChanges Whether to persist changes
 * @param ctx Application context
 */
void exitParamEdit(bool saveChanges, AppContext& ctx);

/**
 * Update menu selection
 * - Navigates up/down in menu
 * - Handles wrap-around at boundaries
 * - Provides visual feedback
 *
 * @param direction 1 for next, -1 for previous
 * @param ctx Application context
 */
void navigateMenu(int8_t direction, AppContext& ctx);

/**
 * Check inactive timeout and reset UI if needed
 * - Resets to MAIN_BOARD if timeout exceeded
 * - Updates ctx.lastInteractionMs
 *
 * @param ctx Application context
 */
void checkUiTimeout(AppContext& ctx);

/**
 * Render main board page (departure monitor)
 * - Displays departure times
 * - Shows platform information
 * - Indicates alert status
 *
 * @param ctx Application context
 */
void renderMainBoard(const AppContext& ctx);

/**
 * Render settings menu
 * - Lists menu items (Exit, Brightness, Alert, Firmware)
 * - Highlights selected item
 * - Shows current values
 *
 * @param ctx Application context
 */
void renderSettingsMenu(const AppContext& ctx);

/**
 * Render parameter editor
 * - Displays parameter name and value
 * - Shows controls for adjustment
 * - Handles overflow/wrap-around
 *
 * @param ctx Application context
 */
void renderParamEditor(const AppContext& ctx);

/**
 * Render error display
 * - Shows error code and message
 * - Optionally offers recovery options
 *
 * @param error Error code to display
 */
void renderErrorDisplay(error_code error);

/**
 * Render firmware information
 * - Displays version numbers
 * - Shows OTA status if relevant
 * - Provides update option if available
 *
 * @param ctx Application context
 */
void renderFirmwareInfo(const AppContext& ctx);

// Constants for UI behavior
constexpr uint32_t UI_INACTIVE_TIMEOUT_MS = 300000; // 5 minutes
constexpr uint8_t  MENU_SCROLL_SPEED = 1;          // Items per button press
constexpr uint16_t PARAMETER_ADJUST_STEP = 10;    // Step size for value changes
constexpr uint16_t MAX_BRIGHTNESS_VALUE = 100;    // Brightness as percentage
constexpr uint8_t  ALERT_OFFSET_MIN = 1;           // Minimum alert offset
constexpr uint8_t  ALERT_OFFSET_MAX = 60;          // Maximum alert offset

// Notification durations
constexpr uint16_t SHORT_NOTIFICATION_MS = 1000;
constexpr uint16_t LONG_NOTIFICATION_MS = 3000;