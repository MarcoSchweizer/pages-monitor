#include "ui_controller.h"
#include "display_manager.h"
#include "types.h"

// =====================================================================
// Private Data & State
// =====================================================================

static struct {
    uint8_t     menuCursor;
    ParamMode   currentParam;
    bool        editing;
    uint32_t    lastInteractionTime;
} uiState = {
    .menuCursor = 0,
    .currentParam = PARAM_BRIGHTNESS,
    .editing = false,
    .lastInteractionTime = 0
};

// =====================================================================
// Forward Declarations for Helper Functions
// =====================================================================

static void updateMenuCursor(MenuItem& current, int8_t direction);
static void renderParamValue(ParamMode param, uint8_t cursorPos, AppContext& ctx);
static uint8_t clampCursor(uint8_t cursor, uint8_t max);

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

ButtonGesture pollButtonGesture() {
    // Read volatile button state from GPIO module
    // Perform debounce with timing
    // Determine gesture type:
    // - SHORT_PRESS : < 3s duration
    // - DOUBLE_PRESS : two presses within 500ms
    // - LONG_PRESS_3S : >= 3s duration
    
    ButtonGesture gesture = ButtonGesture::NONE;
    
    // Call readButtonGesture() from gpio.h
    // Count presses, measure duration
    
    return gesture;
}

void handleUiInput(ButtonGesture gesture, AppContext& ctx) {
    // Branch based on current page
    switch (ctx.currentPage) {
        case UiPage::MAIN_BOARD:
            handleMainBoardInput(gesture, ctx);
            break;
            
        case UiPage::SETTINGS_MENU:
            handleSettingsInput(gesture, ctx);
            break;
            
        case UiPage::PARAM_EDIT:
            handleParamEditInput(gesture, ctx);
            break;
    }
    
    // Track interaction time
    uiState.lastInteractionTime = millis();
    ctx.lastInteractionMs = millis();
}

bool uiIsBusy(const AppContext& ctx) {
    // Determine if UI blocking operations are needed:
    // 1. Currently in settings or param edit: BLOCKING
    // 2. Button currently pressed: BLOCKING (guard against long press)
    // 3. Display power state should block if off: BLOCKING
    // 4. Parameter changes in progress: BLOCKING
    // 5. Otherwise: NON-BLOCKING
    
    bool inMenu = (ctx.currentPage != UiPage::MAIN_BOARD);
    bool buttonPressed = readButtonState();
    bool displayPowerOff = !ctx.displayOn;
    bool paramEditing = uiState.editing;
    
    return (inMenu || buttonPressed || displayPowerOff || paramEditing);
}

void renderActivePage(const AppContext& ctx) {
    switch (ctx.currentPage) {
        case UiPage::MAIN_BOARD:
            renderMainBoard(ctx);
            break;
            
        case UiPage::SETTINGS_MENU:
            renderSettingsMenu(ctx);
            break;
            
        case UiPage::PARAM_EDIT:
            renderParamEditor(ctx);
            break;
    }
}

void setUiPage(UiPage page, AppContext& ctx) {
    // Save previous page state if needed
    // Exit editing mode
    uiState.editing = false;
    
    // Transition to new page
    ctx.currentPage = page;
    uiState.menuCursor = 0;
    
    // Render immediately
    renderActivePage(ctx);
}

void enterParamEdit(AppContext& ctx) {
    // Save current menu item
    uiState.currentParam = static_cast<ParamMode>(uiState.menuCursor);
    uiState.editing = true;
    
    // Set page to PARAM_EDIT
    ctx.currentPage = UiPage::PARAM_EDIT;
}

void exitParamEdit(bool saveChanges, AppContext& ctx) {
    if (saveChanges) {
        // Store value based on currentParam
        switch (uiState.currentParam) {
            case PARAM_BRIGHTNESS:
                // Update brightnessFactor
                break;
            case PARAM_ALERT_OFFSET:
                // Update alertOffsetMin
                break;
        }
    }
    
    uiState.editing = false;
    ctx.currentPage = UiPage::SETTINGS_MENU;
}

void navigateMenu(int8_t direction, AppContext& ctx) {
    // Update cursor with wrap-around
    uiState.menuCursor = clampCursor(uiState.menuCursor + direction, 
                                     static_cast<uint8_t>(MenuItem::COUNT) - 1);
    
    // Play navigation beep
    audioPlayBeep(ALERT_FREQ_LOW, 50);
}

void checkUiTimeout(AppContext& ctx) {
    // If timeout exceeded, return to main board
    if ((millis() - uiState.lastInteractionTime) > UI_INACTIVE_TIMEOUT_MS) {
        ctx.currentPage = UiPage::MAIN_BOARD;
        ctx.alertEnabled = false; // Clear alert state on timeout
    }
}

// =====================================================================
// Private Rendering Implementations
// =====================================================================

static void renderMainBoard(const AppContext& ctx) {
    // Display current departures
    // Show alert status if active
    // Update lastInteractionMs for dimming
    displayRenderActivePage(ctx);
}

static void renderSettingsMenu(const AppContext& ctx) {
    // Draw menu with cursor
    // Show current values for parameters
    displayRenderActivePage(ctx);
}

static void renderParamEditor(const AppContext& ctx) {
    // Display parameter name and current value
    // Show +/- indicators for adjustment
    // Highlight current setting
    renderParamValue(uiState.currentParam, uiState.menuCursor, ctx);
    displayRenderActivePage(ctx);
}

static void renderErrorDisplay(error_code error) {
    // Display error code and message
    // Provide recovery options
    displayShowError(error);
}

static void renderFirmwareInfo(const AppContext& ctx) {
    // Show version numbers
    // Display OTA status if update available
    displayRenderActivePage(ctx);
}

// =====================================================================
// Input Handlers
// =====================================================================

static void handleMainBoardInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            if (ctx.buzzerRinging) {
                audioSnooze();
            }
            audioPlayBeep(ALERT_FREQ_LOW, 50);
            break;
            
        case ButtonGesture::DOUBLE_PRESS:
            ctx.alertEnabled = !ctx.alertEnabled;
            audioPlayBeep(ALERT_FREQ_HIGH, 100);
            break;
            
        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage = UiPage::SETTINGS_MENU;
            uiState.menuCursor = static_cast<uint8_t>(MenuItem::EXIT);
            break;
            
        case ButtonGesture::NONE:
        default:
            break;
    }
}

static void handleSettingsInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            navigateMenu(1, ctx);
            break;
            
        case ButtonGesture::DOUBLE_PRESS:
            if (uiState.menuCursor == static_cast<uint8_t>(MenuItem::EXIT)) {
                ctx.currentPage = UiPage::MAIN_BOARD;
            } else {
                enterParamEdit(ctx);
            }
            break;
            
        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage = UiPage::MAIN_BOARD;
            break;
            
        case ButtonGesture::NONE:
        default:
            break;
    }
}

static void handleParamEditInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            // Adjust current parameter
            adjustCurrentParameter(uiState.currentParam, true);
            break;
            
        case ButtonGesture::DOUBLE_PRESS:
            ctx.currentPage = UiPage::SETTINGS_MENU;
            break;
            
        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage = UiPage::SETTINGS_MENU;
            break;
            
        case ButtonGesture::NONE:
        default:
            break;
    }
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static void adjustCurrentParameter(ParamMode param, bool increment) {
    // Update parameter based on current value
    // Apply overflow and clamping
    
    switch (param) {
        case PARAM_BRIGHTNESS:
            ctx.brightnessFactor += (increment ? 0.1 : -0.1);
            if (ctx.brightnessFactor > 1.0) ctx.brightnessFactor = 0.0;
            break;
            
        case PARAM_ALERT_OFFSET:
            ctx.alertOffsetMin += (increment ? 1 : -1);
            if (ctx.alertOffsetMin > 60) ctx.alertOffsetMin = 0;
            break;
    }
}

static uint8_t clampCursor(uint8_t cursor, uint8_t max) {
    if (cursor > max) return 0;
    if (cursor < 0) return max;
    return cursor;
}