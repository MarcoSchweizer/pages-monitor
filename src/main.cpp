#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "audio.h"
#include "alarm.h"
#include "display_manager.h"
#include "net_manager.h"
#include "ota_manager.h"
#include "efa_client.h"
#include "ui_controller.h"
#include "settings.h"
#include "sleep_manager.h"
#include "boot_check.h"

// =====================================================================
// System-Globale (einziger geteilter Zustand neben AppContext)
// =====================================================================

ErrorCode   error = NO_ERR;             // Fehler-Bitmaske (wird verODERt)
SystemState state = SystemState::INIT;
AppContext  ctx;                        // von audio/settings per extern gelesen

// Zaehler fuer sichtbare WLAN-Retrys im CONNECTING-State (0 = erster Versuch)
static uint8_t wifiRetryCount = 0;

// Start-Melodie nur einmal, beim ersten IDLE-Betreten (siehe runIdle)
static bool startupJinglePlayed = false;

// =====================================================================
// Forward Declarations for State Handlers (eine Funktion pro State)
// =====================================================================

static void runInit();
static void runCheckOta();
static void runPerformUpdate();
static void runFetchDisplay();
static void runIdle();
static void runLightSleep();
static void runConnecting();
static void runSysError();
static bool takeBackgroundState(SystemState& next);

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

void setup() {
  Serial.begin(115200);

  timersInit();
  state = SystemState::INIT;
}

void loop() {
  // Audio & Alarm in JEDEM State (nicht-blockierend): der Boot-Beep endet
  // so nach 80 ms auch waehrend INIT/CHECK_OTA, und Tone stocken nirgends.
  // In blockierenden Calls (Fetch/OTA) laeuft es bewusst nicht - davor
  // pausiert audioPauseTone() den Ton. alarmUpdate beendet den Alarm,
  // sobald die Abfahrt erreicht ist.
  audioUpdate();
  alarmUpdate(ctx);

  switch (state) {
    case SystemState::INIT:           runInit();           break;
    case SystemState::CHECK_OTA:      runCheckOta();       break;
    case SystemState::PERFORM_UPDATE: runPerformUpdate();  break;
    case SystemState::FETCH_DISPLAY:  runFetchDisplay();   break;
    case SystemState::IDLE:           runIdle();           break;
    case SystemState::LIGHT_SLEEP:    runLightSleep();     break;
    case SystemState::CONNECTING:     runConnecting();     break;
    case SystemState::SYS_ERROR:
    default:                          runSysError();       break;
  }
}

// =====================================================================
// State Handlers
// =====================================================================

static void runInit() {
  error |= bootCheckRun();
  if (error & (GPIO_ERR | DISPLAY_ERR | SYS_ERR)) state = SystemState::SYS_ERROR;
  else if (error & (WIFI_ERR | TIME_ERR))         state = SystemState::CONNECTING;
  else                                            state = SystemState::CHECK_OTA;
}

static void runCheckOta() {
  if (otaCheckAvailable()) {
    state = SystemState::PERFORM_UPDATE;
    return;
  }
  // Pruefung gelaufen (egal ob Update vorhanden): ein aelteres
  // OTA_ERR aus einem fehlgeschlagenen Update ist entwertet
  error &= ~OTA_ERR;
  state = SystemState::FETCH_DISPLAY;
}

static void runPerformUpdate() {
  displayShowStatus("OTA", "Update wird heruntergeladen");
  otaPerformUpdate();
  error |= OTA_ERR; // nur bei Fehler erreicht - Erfolg rebootet in ota_manager
  state = SystemState::IDLE;
}

static void runFetchDisplay() {
  audioPauseTone(); // blockierende Phase: Ton aus, Zustand bleibt erhalten
  if (ctx.currentPage == UiPage::MAIN_BOARD) {
    displaySetFetching(true);
  }

  if (efaFetchDepartures()) {
    error &= ~EFA_ERR; // frischer Stand: alten Fetch-Fehler entwerten
    displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
    displayRenderActivePage(ctx);
  } else {
    displaySetFetching(false);
    error |= EFA_ERR;
  }
  state = SystemState::IDLE;
}

static void runIdle() {
  // Start-Melodie nur einmal, beim ersten IDLE-Betreten: audioUpdate
  // schaltet dort die Noten weiter - in den blockierenden Boot-States
  // (OTA-Check, Fetch) wuerde die Melodie stocken
  if (!startupJinglePlayed) {
    startupJinglePlayed = true;
    audioPlaySound(SOUND_START); // Level 4: kleine Start-Melodie
  }

  // 1. UI & Alarm haben immer höchste Priorität (nicht-blockierend)
  const ButtonGesture gesture = pollButtonGesture();
  if (handleUiInput(gesture, ctx)) renderActivePage(ctx); // nur bei Änderung
  if (checkUiTimeout(ctx))         renderActivePage(ctx); // Auto-Rueckkehr sichtbar machen
  alarmCheck(ctx); // Countdown-Übergänge auch zwischen den Fetches
  displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);

  // 2. Hintergrund-Tasks (OTA, EFA, Sleep) nur starten, wenn UI frei ist
  if (!uiIsBusy(ctx)) {
    SystemState next;
    if (takeBackgroundState(next)) state = next;
  }
}

static void runLightSleep() {
  // Sequenz (Display, Funk, Wake-Quellen) besitzt sleep_manager
  enterLightSleep();  // wacht bei Tasterdruck, 06:00 oder Raumlicht auf
  ctx.lastInteractionMs = millis(); // Weck-Taster zaehlt als Interaktion
  state = SystemState::FETCH_DISPLAY;
}

static void runConnecting() {
  IPAddress ip;
  displayShowStatus("WLAN", "verbinde...");
  if (wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip) && timeSync()) {
    error &= ~WIFI_ERR;
    wifiRetryCount = 0;
    const String ipStr = ip.toString();
    displayShowStatus("WLAN", ipStr.c_str());
    state = SystemState::CHECK_OTA;
  } else {
    // Fehlversuch sichtbar halten (mit Versuchsnummer), dann erneut
    error |= WIFI_ERR;
    ++wifiRetryCount;
    const String msg = "fehlgeschlagen (" + String(wifiRetryCount) + ")";
    displayShowStatus("WLAN", msg.c_str());
    delay(2000); // bewusst blockierend: Fehlerbild soll lesbar bleiben
  }
}

static void runSysError() {
  // Fehlerbild bleibt stehen (displayShowError zeichnet nur bei
  // Aenderung neu); Kurzdruck startet das Kit neu
  displayShowError(error);
  if (readButtonGesture() == ButtonGesture::SHORT_PRESS) ESP.restart();
}

// =====================================================================
// Private Helper Functions
// =====================================================================

// Waehlt den naechsten Hintergrund-State oder bleibt in IDLE
static bool takeBackgroundState(SystemState& next) {
  // Reihenfolge: manueller Refresh vor periodischen Takten vor Schlaf
  if (ctx.refreshRequested) {         // SHORT auf Board: manueller Daten-Refresh
    ctx.refreshRequested = false;
    next = wifiIsConnected() ? SystemState::FETCH_DISPLAY
                             : SystemState::CONNECTING;
    return true;
  }
  if (!wifiIsConnected()) {           // WLAN verloren -> neu verbinden
    next = SystemState::CONNECTING;
    return true;
  }
  if (takeOtaDueFlag()) {             // 24h-Takt: OTA-Check
    next = SystemState::CHECK_OTA;
    return true;
  }
  if (takeFetchDueFlag()) {           // 40s-Takt: EFA-Abruf
    next = SystemState::FETCH_DISPLAY;
    return true;
  }
  if (shouldEnterLightSleep(ctx)) {   // Nacht + dunkel + inaktiv + netz-idle
    next = SystemState::LIGHT_SLEEP;
    return true;
  }
  return false; // nichts faellig -> in IDLE bleiben
}
