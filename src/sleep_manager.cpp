#include "sleep_manager.h"
#include "gpio.h"
#include "display_manager.h"
#include "net_manager.h"
#include "ui_controller.h"
#include <Arduino.h>
#include <ESP8266WiFi.h>

// =====================================================================
// Private Data & State
// =====================================================================

static struct {
    WakeReason wakeReason;
    uint32_t lastPowerUpdate;
    uint32_t lastActivityTime;
} sleepState = {
    .wakeReason = WAKE_POWER_ON,
    .lastPowerUpdate = 0,
    .lastActivityTime = 0
};

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool shouldEnterLightSleep(const AppContext& ctx) {
    // Check night mode: 21:00 to 06:00
    time_t now = time(nullptr);
    struct tm *timeinfo = localtime(&now);
    
    bool isNightTime = (timeinfo->tm_hour >= NIGHT_START_HOUR || 
                        timeinfo->tm_hour < NIGHT_END_HOUR);
    
    // Check low light conditions
    uint8_t lightLevel = readLdrScaled();
    bool isDark = (lightLevel < LOW_LIGHT_THRESHOLD);
    
    // Check inactivity timeout
    bool isInactive = ((millis() - ctx.lastInteractionMs) > 
                      (UI_INACTIVE_TIMEOUT_MS));
    
    // Check network state
    bool networkIdle = !ctx.buzzerRinging && wifiIsConnected();
    
    return (isNightTime && isDark && isInactive && networkIdle);
}

void enterLightSleep() {
    // Save current power state before sleeping
    sleepState.lastPowerUpdate = millis();

    // System schlafbereit machen: Display aus, Funk in MODEM_SLEEP
    // (Assoziation bleibt, ~15-20 mA statt ~70-80 mA im Idle)
    displaySetPower(false);
    wifiEnterLowPowerMode();

    // Configure wake sources
    configureWakeSources();

    // Enter light sleep mode
    // System will wake on interrupt or RTC timeout

    // After wake: Funk wieder voll bereit (Zustand wie in wifiConnect),
    // dann Display zurueck mit dem letzten Helligkeits-Duty
    wifiExitLowPowerMode();
    displaySetPower(true);
}

void enterDeepSleep(uint32_t wakeDurationMs) {
    // Save state to RTC memory if supported
    // Disable all peripherals
    // Configure wake timer
    // Call ESP.deepSleep(wakeDurationMs);
}

WakeReason getWakeReason() {
    // Determine from system reset reason
    // ESP.getResetReason()
    
    return sleepState.wakeReason;
}

void configureWakeSources() {
    // Button-ISR haengt am GPIO-Modul (onButtonPressed) - hier kein
    // zweites attachInterrupt. Light-Sleep-Wake via GPIO0 konfiguriert
    // gpio.cpp mit (TODO: gpio_pin_wakeup_enable).
}

void updatePowerState(AppContext& ctx) {
    // Adjust display brightness based on LDR
    displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
    
    // Check if display should be powered down
    if (shouldPowerOffDisplay(ctx)) {
        displaySetPower(false);
        ctx.displayOn = false;
    } else {
        ctx.displayOn = true;
    }
    
    // Track activity for sleep timer
    sleepState.lastActivityTime = ctx.lastInteractionMs;
}

bool shouldPowerOffDisplay(const AppContext& ctx) {
    return !ctx.displayOn && (readLdrScaled() < LOW_LIGHT_THRESHOLD);
}

void enterStandby() {
    // Minimal power state
    // Fast wakeup via button interrupt
    // Periodic maintenance without full power on
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static uint16_t calculateSleepDurationMinutes(const AppContext& ctx) {
    // Based on time until 06:00 or until sleep window ends
    // Return duration in minutes
    
    return 0;
}

static void savePowerMetrics() {
    // Log power consumption for diagnostics
    // Update battery level if monitored
}