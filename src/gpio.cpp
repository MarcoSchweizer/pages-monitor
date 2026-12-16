#include "gpio.h"
#include <Arduino.h>
#include <Ticker.h>

// =====================================================================
// Private Data & State
// =====================================================================

// ISR-Flags fuer den Taster (AGENTS.md: ISR setzt nur Flags)
static volatile bool     flagButtonEdge = false;
static volatile uint32_t pressStartMs   = 0;  // Zeitstempel des rawen Druck-Edges

// Gesten-FSM: nicht-blockierend, wird jede Loop-Iteration abgefragt
enum class BtnFsm : uint8_t { IDLE, PRESSED, WAIT_SECOND };
static BtnFsm   btnFsm         = BtnFsm::IDLE;
static bool     btnLongFired   = false;      // Long-Press dieses Drucks schon gefeuert
static uint32_t btnPressStart  = 0;
static uint32_t btnWindowStart = 0;          // Start des Doppelklick-Fensters

// Entprellung: roher Pin vs. stabiler Zustand (BUTTON_DEBOUNCE_MS)
static bool     btnRawLast     = false;
static bool     btnStable      = false;
static uint32_t btnRawChangeMs = 0;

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

    // Buzzer (PIN_BUZZER/GPIO4) gehoert dem Audio-Modul (audioInit).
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
    const uint32_t now = millis();
    ButtonGesture gesture = ButtonGesture::NONE;

    // --- Entprellung: Wechsel gilt erst nach BUTTON_DEBOUNCE_MS stabil ---
    const bool rawPressed = (digitalRead(PIN_BUTTON) == LOW);
    if (rawPressed != btnRawLast) {
        btnRawLast     = rawPressed;
        btnRawChangeMs = now;
    }
    bool stableEdge = false;
    if (rawPressed != btnStable && (now - btnRawChangeMs) >= BUTTON_DEBOUNCE_MS) {
        btnStable  = rawPressed;
        stableEdge = true;
    }

    // Verwaistes ISR-Flag verwerfen (Druck war kuerzer als die Entprellung)
    if (btnFsm == BtnFsm::IDLE && !btnStable && !rawPressed && flagButtonEdge) {
        flagButtonEdge = false;
    }

    // --- Gesten-FSM auf Basis der stabilen Edges ---
    if (stableEdge) {
        if (btnStable) {  // Druck-Edge
            if (btnFsm == BtnFsm::WAIT_SECOND) {
                gesture      = ButtonGesture::DOUBLE_PRESS;
                btnLongFired = true;  // zweiter Druck gilt als konsumiert
            } else {
                btnLongFired = false;
            }
            btnFsm = BtnFsm::PRESSED;
            if (flagButtonEdge) {
                flagButtonEdge = false;
                btnPressStart  = pressStartMs;  // echte Haltedauer ab rawem Edge
            }
        } else {          // Release-Edge
            if (btnFsm == BtnFsm::PRESSED && !btnLongFired) {
                btnFsm         = BtnFsm::WAIT_SECOND;
                btnWindowStart = now;
            } else {
                btnFsm = BtnFsm::IDLE;  // Release nach Long-Press unterdrueckt
            }
        }
    }

    // Halten: Long-Press feuert einmalig bei Erreichen der Schwelle
    if (btnFsm == BtnFsm::PRESSED && btnStable && !btnLongFired &&
        (now - btnPressStart) >= BUTTON_LONG_PRESS_MS) {
        gesture      = ButtonGesture::LONG_PRESS_3S;
        btnLongFired = true;
    }

    // Doppelklick-Fenster abgelaufen -> einfacher Kurzdruck
    if (btnFsm == BtnFsm::WAIT_SECOND &&
        (now - btnWindowStart) >= BUTTON_DOUBLE_PRESS_MS) {
        gesture = ButtonGesture::SHORT_PRESS;
        btnFsm  = BtnFsm::IDLE;
    }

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
    // AGENTS.md: ISR moeglichst kurz - nur Flag + Zeitstempel
    pressStartMs   = millis();
    flagButtonEdge = true;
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