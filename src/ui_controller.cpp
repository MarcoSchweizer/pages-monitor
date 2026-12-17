#include "ui_controller.h"
#include "display_manager.h"
#include "gpio.h"
#include "audio.h"
#include "settings.h" // settingsSave - Einstellungen überleben den Reboot

// =====================================================================
// Forward Declarations for Helper Functions
// =====================================================================

static bool handleMainBoardInput(ButtonGesture gesture, AppContext& ctx);
static bool handleSettingsInput(ButtonGesture gesture, AppContext& ctx);
static bool handleParamEditInput(ButtonGesture gesture, AppContext& ctx);
static bool handleFirmwareInput(ButtonGesture gesture, AppContext& ctx);
static bool handleSoftwareInfoInput(ButtonGesture gesture, AppContext& ctx);
static void adjustCurrentParameter(MenuItem param, AppContext& ctx);

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

ButtonGesture pollButtonGesture() {
    // gpio-FSM ist die einzige Wahrheit fuer Gesten-Timing (Entprellung,
    // Doppelklick-Fenster, Long-Press, Wert-Ramp)
    return readButtonGesture();
}

bool handleUiInput(ButtonGesture gesture, AppContext& ctx) {
    if (gesture == ButtonGesture::NONE) return false; // Zeitstempel nur bei echter Geste

    bool changed = false;
    switch (ctx.currentPage) {
        case UiPage::MAIN_BOARD:    changed = handleMainBoardInput(gesture, ctx);    break;
        case UiPage::SETTINGS_MENU: changed = handleSettingsInput(gesture, ctx);     break;
        case UiPage::PARAM_EDIT:    changed = handleParamEditInput(gesture, ctx);    break;
        case UiPage::FIRMWARE_INFO: changed = handleFirmwareInput(gesture, ctx);     break;
        case UiPage::SOFTWARE_INFO: changed = handleSoftwareInfoInput(gesture, ctx); break;
    }

    // Feedback-Ton fuer jede erkannte Geste - zentral an einer Stelle, damit
    // alle Seiten gleich klingen. Nach der Aktion: der Snooze im Board-Handler
    // beendet den Alarm zuerst, sonst wuerde der Beep-Guard den Ton
    // unterdruecken. LONG_REPEAT bleibt still (das ist die Wert-Ramp).
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:   audioPlaySound(SOUND_CLICK);    break;
        case ButtonGesture::DOUBLE_PRESS:  audioPlaySound(SOUND_LONG_ACK); break;
        case ButtonGesture::LONG_PRESS_3S: audioPlaySound(SOUND_LONG_ACK); break;
        default: break;
    }

    ctx.lastInteractionMs = millis();
    return changed;
}

bool uiIsBusy(const AppContext& ctx) {
    // Jede Seite ausser dem Board blockiert Hintergrund-Tasks; der
    // gehaltene Taster schuetzt den Long-Press vor dazwischenlaufendem
    // Refresh. (Param-Edit ist ueber currentPage abgedeckt.)
    return ctx.currentPage != UiPage::MAIN_BOARD || readButtonState();
}

void renderActivePage(const AppContext& ctx) {
    // Rendering gehört dem display-Modul; hier nur die Weiche
    displayRenderActivePage(ctx);
}

bool checkUiTimeout(AppContext& ctx) {
    // Menue/Param/Firmware niemals endlos blockieren: nach Timeout zurueck
    // aufs Board. alertEnabled bleibt unberuehrt (kein stiller Alarm-Tod).
    if (ctx.currentPage != UiPage::MAIN_BOARD &&
        (millis() - ctx.lastInteractionMs) > UI_INACTIVE_TIMEOUT_MS) {
        ctx.currentPage = UiPage::MAIN_BOARD;
        settingsSave(ctx); // Timeout kann mitten im Param-Edit zuschlagen
        return true;
    }
    return false;
}

// =====================================================================
// Private Input Handlers (eine pro Seite)
// =====================================================================

static bool handleMainBoardInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            if (ctx.buzzerRinging) {
                audioSnooze();                       // Alarm dieser Abfahrt beenden
            } else {
                ctx.refreshRequested = true;         // main geht in FETCH_DISPLAY
            }
            return true;

        case ButtonGesture::DOUBLE_PRESS:
            // Alarm AUS beendet auch den laufenden Klingelton sofort - sonst
            // klingelt es weiter und das Deaktivieren wirkt unzuverlaessig
            if (ctx.buzzerRinging) audioSnooze();
            ctx.alertEnabled = !ctx.alertEnabled;
            settingsSave(ctx);                   // Einstellung persistieren
            return true;

        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage      = UiPage::SETTINGS_MENU;
            ctx.selectedMenuItem = MenuItem::EXIT;
            return true;

        default:
            return false; // LONG_PRESS_REPEAT gehoert dem Param-Edit
    }
}

static bool handleSettingsInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            // immer nur abwaerts scrollen, am Ende wrap nach oben
            ctx.selectedMenuItem = static_cast<MenuItem>(
                (static_cast<uint8_t>(ctx.selectedMenuItem) + 1) %
                static_cast<uint8_t>(MenuItem::COUNT));
            return true;

        case ButtonGesture::DOUBLE_PRESS:
            switch (ctx.selectedMenuItem) {
                case MenuItem::EXIT:
                    ctx.currentPage = UiPage::MAIN_BOARD;
                    break;
                case MenuItem::FIRMWARE_INFO:
                    ctx.currentPage     = UiPage::FIRMWARE_INFO;
                    ctx.firmwareCursor  = 0;         // Cursor startet auf "Zurueck"
                    break;
                default:                             // Helligkeit/Alarm/Standby
                    ctx.currentPage = UiPage::PARAM_EDIT;
                    break;
            }
            return true;

        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage = UiPage::MAIN_BOARD;
            return true;

        default:
            return false;
    }
}

static bool handleParamEditInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            adjustCurrentParameter(ctx.selectedMenuItem, ctx);
            return true;

        case ButtonGesture::LONG_PRESS_3S:     // Rampenstart ...
        case ButtonGesture::LONG_PRESS_REPEAT: // ... und Wiederholungen
            adjustCurrentParameter(ctx.selectedMenuItem, ctx);
            return true;

        case ButtonGesture::DOUBLE_PRESS:      // Wert bleibt (live editing)
            ctx.currentPage = UiPage::SETTINGS_MENU;
            settingsSave(ctx);                     // geaenderten Wert persistieren
            return true;

        default:
            return false;
    }
}

static bool handleFirmwareInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::SHORT_PRESS:
            ctx.firmwareCursor = 1 - ctx.firmwareCursor; // 2 Eintraege: Zurueck <-> Software
            return true;

        case ButtonGesture::DOUBLE_PRESS:
            ctx.currentPage = (ctx.firmwareCursor == 0) ? UiPage::SETTINGS_MENU
                                                        : UiPage::SOFTWARE_INFO;
            return true;

        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage = UiPage::SETTINGS_MENU;
            return true;

        default:
            return false;
    }
}

static bool handleSoftwareInfoInput(ButtonGesture gesture, AppContext& ctx) {
    switch (gesture) {
        case ButtonGesture::DOUBLE_PRESS:
            ctx.currentPage = UiPage::FIRMWARE_INFO;
            return true;

        case ButtonGesture::LONG_PRESS_3S:
            ctx.currentPage = UiPage::SETTINGS_MENU;
            return true;

        default:
            return false; // SHORT = nur Beep, am Bild nichts geaendert
    }
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static void adjustCurrentParameter(MenuItem param, AppContext& ctx) {
    // Nur aufwaerts mit Wrap ("immer nur runter"-Bedienung); Werte wirken
    // live (Display/Helligkeit, Alarm, Sleep-Check lesen ctx direkt)
    switch (param) {
        case MenuItem::BRIGHTNESS_FACTOR: {
            // Zehntel als Integer rechnen - vermeidet Float-Drift (0.999...)
            int tenth = static_cast<int>(ctx.brightnessFactor * 10.0f + 0.5f);
            tenth = (tenth >= 10) ? 0 : tenth + 1;
            ctx.brightnessFactor = tenth * 0.1f;
            break;
        }

        case MenuItem::ALERT_OFFSET:
            ctx.alertOffsetMin = (ctx.alertOffsetMin >= 60) ? 0 : ctx.alertOffsetMin + 1;
            break;

        case MenuItem::VOLUME:
            ctx.volume = (ctx.volume >= 100) ? 0 : ctx.volume + 10;
            break;

        case MenuItem::STANDBY_TIMEOUT:
            ctx.standbyTimeoutMin = (ctx.standbyTimeoutMin >= 60) ? 1 : ctx.standbyTimeoutMin + 1;
            break;

        default:
            break; // EXIT/FIRMWARE_INFO haben keinen editierbaren Wert
    }
}
