#include "gpio.h"
#include <Arduino.h>
#include <Ticker.h>

// =====================================================================
// Private Data & State
// =====================================================================

// ISR flags for button handling
static volatile bool flagButtonEdge = false;
static volatile uint32_t buttonPressDuration = 0;

static void IRAM_ATTR onButtonPressed();

// ISR flags for timer triggers (taken by main loop)
static volatile bool flagFetchDue = false;
static volatile bool flagOtaDue = false;

static void IRAM_ATTR onTimer40s();
static void IRAM_ATTR onTimer24h();

// Ticker-Instanzen (ESP8266-Core-Lib): Callbacks laufen im SYS-Timer-Kontext
// und setzen deshalb nur volatile Flags
static Ticker tickerFetch;
static Ticker tickerOta;

// Current hardware states
static bool buzzerActive = false;
static uint8_t lastLdrValue = 0;

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool gpioInit() {
    // Taster: GPIO0 gegen GND, Pull-up -> gedrueckt = LOW; Interrupt (FALLING = Druck): ISR setzt nur Flags
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButtonPressed, FALLING);

    // Buzzer: passiver Piezo an GPIO4, Ruhesignal LOW (kein Floaten)
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);

    // LDR an A0: Festbelegung des ESP8266 (10 Bit, 0-1,0 V) - kein
    // pinMode noetig, readLdrRaw() liest direkt analogRead(A0).

    // Backlight (PIN_BL/GPIO16) bewusst NICHT anfassen: das Display-Modul
    // besitzt es (displayInit schaltet an, displaySetPower/dimmen steuern).

    return true;
}

void timersInit() {
    // 40 s: regelmaessiger EFA-Abruf (Flag -> State FETCH_DISPLAY)
    tickerFetch.attach_ms(FETCH_PERIOD_MS, onTimer40s);
    // 24 h: taeglicher OTA-Check (Flag -> State CHECK_OTA)
    tickerOta.attach_ms(OTA_CHECK_PERIOD_MS, onTimer24h);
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

static void IRAM_ATTR onButtonPressed() {
    // Set edge flag
    // Record press start time with millis()
    flagButtonEdge = true;
    buttonPressDuration = 0;
}

static void IRAM_ATTR onTimer40s() {
    // Set volatile flag for main loop
    flagFetchDue = true;
}

static void IRAM_ATTR onTimer24h() {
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