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
static uint32_t btnLastRepeatMs = 0;         // letzter LONG_PRESS_REPEAT (Wert-Ramp)
static bool     btnRampActive  = false;     // Wert-Ramp laeuft erst nach gefeuertem LONG_PRESS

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
static int  ldrEma      = 0;     // EMA-geglätteter LDR-Rohwert (0-1023)
static bool ldrEmaValid = false; // erster Messwert initialisiert ohne Rampe

static void IRAM_ATTR onButtonPressed();
static int  ldrFiltered();

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool gpioInit() {
    // Taster: GPIO0 gegen GND, Pull-up -> gedrueckt = LOW; Interrupt (FALLING = Druck): ISR setzt nur Flags
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButtonPressed, FALLING);

    // Buzzer (PIN_BUZZER/GPIO4) gehoert dem Audio-Modul (audioInit).
    // LDR an A0: Festbelegung des ESP8266 (10 Bit, 0-1,0 V) - kein pinMode
    // noetig; readLdrRaw()/readLdrScaled() lesen ueber den EMA-Filter.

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
            btnFsm        = BtnFsm::PRESSED;
            btnRampActive = false;  // Fix: alte Wert-Ramp darf frische Gesten
                                    // nicht ueberschreiben (DOUBLE ging als REPEAT raus)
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
        gesture         = ButtonGesture::LONG_PRESS;
        btnLongFired    = true;
        btnRampActive   = true;  // Repeat-Ramp erst ab jetzt erlaubt
        btnLastRepeatMs = now;   // erste Wiederholung eine Periode spaeter
    }

    // Weiter gehalten nach Long-Press: Wert-Ramp (LONG_PRESS_REPEAT alle
    // BUTTON_LONG_REPEAT_MS). Nur PARAM_EDIT wertet die Geste aus; alle
    // anderen Seiten ignorieren sie (LONG bedeutet dort einmalig "zurueck").
    if (btnFsm == BtnFsm::PRESSED && btnStable && btnRampActive &&
        (now - btnLastRepeatMs) >= BUTTON_LONG_REPEAT_MS) {
        gesture         = ButtonGesture::LONG_PRESS_REPEAT;
        btnLastRepeatMs = now;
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
    // LDR in ADC-Skala (0-1023), EMA-geglättet gegen ADC-Rauschen
    return ldrFiltered();
}

uint8_t readLdrScaled() {
    // Derselbe gefilterte Wert wie readLdrRaw, auf 8 Bit skaliert (0-255)
    return ldrFiltered() >> 2;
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

static int ldrFiltered() {
    if (!LDR_PRESENT) {
        // Bypass ohne Sensor (config.h): fest "hell" melden - Backlight-Duty
        // bleibt voll, der Standby greift nie per Dunkelheit
        return LDR_ADC_MAX;
    }
    const int raw = analogRead(PIN_LDR);
    if (!ldrEmaValid) {
        ldrEma      = raw;  // erster Wert: keine Einschwing-Rampe von 0
        ldrEmaValid = true;
    } else {
        ldrEma += (raw - ldrEma) / (1 << LDR_EMA_SHIFT); // EMA, alpha = 1/2^N
    }
    return ldrEma;
}