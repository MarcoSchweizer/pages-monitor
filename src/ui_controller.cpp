#include "ui_controller.h"
#include "display_manager.h"
#include "gpio.h"
#include "audio.h"
#include "types.h"

// Laufzeit-Kontext aus main.cpp (gleiches Muster wie settings.cpp)
extern AppContext ctx;

// =====================================================================
// Private Data & State
// =====================================================================

static struct {
    uint8_t   menuCursor;
    MenuItem  currentParam;
    bool      editing;
    uint32_t  lastInteractionTime;
} uiState = {
    .menuCursor = 0,
    .currentParam = MenuItem::BRIGHTNESS_FACTOR,
    .editing = false,
    .lastInteractionTime = 0
};

// =====================================================================
// Forward Declarations for Helper Functions
// =====================================================================

static void updateMenuCursor(MenuItem& current, int8_t direction);
static void renderParamValue(MenuItem param, uint8_t cursorPos, const AppContext& ctx);
static uint8_t clampCursor(uint8_t cursor, uint8_t max);
static void handleMainBoardInput(ButtonGesture gesture, AppContext& ctx);
static void handleSettingsInput(ButtonGesture gesture, AppContext& ctx);
static void handleParamEditInput(ButtonGesture gesture, AppContext& ctx);
static void adjustCurrentParameter(MenuItem param, bool increment);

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
    uiState.currentParam = static_cast<MenuItem>(uiState.menuCursor);
    uiState.editing = true;
    
    // Set page to PARAM_EDIT
    ctx.currentPage = UiPage::PARAM_EDIT;
}

void exitParamEdit(bool saveChanges, AppContext& ctx) {
    if (saveChanges) {
        // Store value based on currentParam
        switch (uiState.currentParam) {
            case MenuItem::BRIGHTNESS_FACTOR:
                // Update brightnessFactor
                break;
            case MenuItem::ALERT_OFFSET:
                // Update alertOffsetMin
                break;
            default:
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

void renderMainBoard(const AppContext& ctx) {
    // Display current departures
    // Show alert status if active
    // Update lastInteractionMs for dimming
    displayRenderActivePage(ctx);
}

void renderSettingsMenu(const AppContext& ctx) {
    // Draw menu with cursor
    // Show current values for parameters
    displayRenderActivePage(ctx);
}

void renderParamEditor(const AppContext& ctx) {
    // Display parameter name and current value
    // Show +/- indicators for adjustment
    // Highlight current setting
    renderParamValue(uiState.currentParam, uiState.menuCursor, ctx);
    displayRenderActivePage(ctx);
}

void renderErrorDisplay(ErrorCode error) {
    // Display error code and message
    // Provide recovery options
    displayShowError(error);
}

void renderFirmwareInfo(const AppContext& ctx) {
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

static void adjustCurrentParameter(MenuItem param, bool increment) {
    // Update parameter based on current value
    // Apply overflow and clamping
    
    switch (param) {
        case MenuItem::BRIGHTNESS_FACTOR:
            ctx.brightnessFactor += (increment ? 0.1 : -0.1);
            if (ctx.brightnessFactor > 1.0) ctx.brightnessFactor = 0.0;
            break;
            
        case MenuItem::ALERT_OFFSET:
            ctx.alertOffsetMin += (increment ? 1 : -1);
            if (ctx.alertOffsetMin > 60) ctx.alertOffsetMin = 0;
            break;

        default:
            break;
    }
}

static void renderParamValue(MenuItem param, uint8_t cursorPos, const AppContext& ctx) {
    // TODO(Level 3): Parametername + Wert rendern (ueber display_manager)
}

static uint8_t clampCursor(uint8_t cursor, uint8_t max) {
    if (cursor > max) return 0;
    if (cursor < 0) return max;
    return cursor;
}