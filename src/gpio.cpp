#include "gpio.h"
#include <Arduino.h>

// =====================================================================
// Private Data & State
// =====================================================================

// ISR flags for button handling
static volatile bool flagButtonEdge = false;
static volatile uint32_t buttonPressDuration = 0;

// ISR flags for timer triggers (taken by main loop)
static volatile bool flagFetchDue = false;
static volatile bool flagOtaDue = false;

// Current hardware states
static bool buzzerActive = false;
static uint8_t lastLdrValue = 0;

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool gpioInit() {
    // Initialize hardware pins:
    // - Button (GPIO0): INPUT_PULLUP, attach interrupt
    // - Buzzer (GPIO4): pinMode, initial off
    // - LDR (A0): analog reference setup
    // - Backlight (GPIO16): output for display power control
    
    // Set initial states
    digitalWrite(PIN_BL, LOW); // Display off initially
    
    return true;
}

void timersInit() {
    // Initialize NodeMCU timers for:
    // - Periodic 40s fetch trigger
    // - Periodic 24h OTA check trigger
    // - Possibly RTC for wake scheduling
}

bool takeFetchDueFlag() {
    const bool due = flagFetchDue;
    flagFetchDue = false;
    return due;
}

bool takeOtaDueFlag() {
    const bool due = flagOtaDue;
    flagOtaDue = false;
    return due;
}

ButtonGesture readButtonGesture() {
    // Read volatile ISR flags
    // Debounce current button state
    // Determine gesture type based on press duration
    // Reset ISR flags after reading
    
    ButtonGesture gesture = ButtonGesture::NONE;
    
    // Logic for SHORT_PRESS, DOUBLE_PRESS, LONG_PRESS_3S
    // Use buttonPressDuration and flagButtonEdge
    
    return gesture;
}

bool readButtonState() {
    // Read current GPIO0 state directly
    return digitalRead(PIN_BUTTON) == LOW;
}

int readLdrRaw() {
    // Read A0 analog value
    // Return raw ADC reading
    return analogRead(PIN_LDR);
}

uint8_t readLdrScaled() {
    // Read raw LDR
    // Apply exponential moving average for stability
    // Map to 0-255 range
    // lastLdrValue = filtered value
    return lastLdrValue; // TODO: implement filter
}

bool shouldEnterSleep(const AppContext& ctx) {
    // Combine conditions:
    // 1. Light level low (readLdrScaled() < threshold)
    // 2. Time in sleep window (21:00-06:00)
    // 3. Inactivity timeout (ctx.lastInteractionMs > timeout)
    // 4. Not in middle of important operation
    
    return false;
}

void setDisplayPower(bool on) {
    // Control GPIO16
    // Additional power sequencing if needed
    digitalWrite(PIN_BL, on ? HIGH : LOW);
}

bool isBuzzerActive() {
    // Return buzzerActive flag
    return buzzerActive;
}

bool debouncePin(uint8_t pin, uint8_t stableState, uint32_t timeoutMs) {
    // Wait for pin to stabilize in specified state
    // Handle timing with millis()
    // Return success/failure
    return true; // TODO: implement stabilization wait
}

// =====================================================================
// Interrupt Service Routines (Private)
// =====================================================================

void IRAM_ATTR onButtonPressed() {
    // Set edge flag
    // Record press start time with millis()
    flagButtonEdge = true;
    buttonPressDuration = 0;
}

void IRAM_ATTR onTimer40s() {
    // Set volatile flag for main loop
    flagFetchDue = true;
}

void IRAM_ATTR onTimer24h() {
    // Set volatile flag for main loop
    flagOtaDue = true;
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static uint8_t calculateAverageLdr() {
    // Implement moving average filter
    // Prevents flickering display brightness
    return 0; // TODO: implement moving average
}