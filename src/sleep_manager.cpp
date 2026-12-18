#include "sleep_manager.h"
#include "gpio.h"            // readButtonState, readLdrScaled
#include "display_manager.h" // displaySetPower
#include "net_manager.h"     // wifiEnter/ExitLowPowerMode, wifiIsConnected
#include <Arduino.h>

// Poll-Intervall des Schlaf-Loops: Weck-Latenz fuer den Taster
constexpr uint32_t SLEEP_POLL_MS = 100;

// =====================================================================
// Private Helper Functions
// =====================================================================

// Nachtschlaf-Fenster 21:00-06:00 (lokal, DST-korrekt via localtime)
static bool isNightNow() {
    const time_t now = time(nullptr);
    const struct tm* timeinfo = localtime(&now);
    return (timeinfo->tm_hour >= NIGHT_START_HOUR ||
            timeinfo->tm_hour < NIGHT_END_HOUR);
}

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool shouldEnterLightSleep(const AppContext& ctx) {
    const bool isNight     = isNightNow();
    const bool isDark      = (readLdrScaled() < LOW_LIGHT_THRESHOLD);
    const bool isInactive  = ((millis() - ctx.lastInteractionMs) >
                              ctx.standbyTimeoutMin * 60000UL);
    const bool networkIdle = !ctx.buzzerRinging && wifiIsConnected();

    return (isNight && isDark && isInactive && networkIdle);
}

void enterLightSleep() {
    // Einschlafen: Display aus, Funk in MODEM_SLEEP (Assoziation bleibt,
    // ~15-20 mA statt ~70-80 mA im Idle)
    displaySetPower(false);
    wifiEnterLowPowerMode();

    // Blockierender Schlaf-Loop (Header-Vertrag: kehrt erst nach Wake
    // zurueck). Weck-Bedingungen:
    //  - Taster gedrueckt (Level-Abfrage; die Geste liefert die FSM
    //    danach ganz normal an die IDLE-Verarbeitung)
    //  - Nacht-Fenster vorbei (06:00)
    //  - Raumlicht an (LDR hell) - Display waere wieder nuetzlich
    // delay() federt den WiFi-Stack, MODEM_SLEEP idelt das Funk zwischen
    // den DTIM-Beacons. Kein echter CPU-Sleep (fpm): der wuerde die
    // WLAN-Assoziation trennen (Reconnect + NTP-Resync nach jedem Wake).
    while (!readButtonState() &&
           isNightNow() &&
           readLdrScaled() < LOW_LIGHT_THRESHOLD) {
        delay(SLEEP_POLL_MS);
    }

    // Aufwachen: Funk wieder voll bereit (Zustand wie in wifiConnect),
    // dann Display zurueck mit dem letzten Helligkeits-Duty
    wifiExitLowPowerMode();
    displaySetPower(true);
}
