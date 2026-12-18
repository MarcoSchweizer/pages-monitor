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

ErrorCode   error = NO_ERR;
SystemState state;
AppContext   ctx;

// Zaehler fuer sichtbare WLAN-Retrys im CONNECTING-State (0 = erster Versuch)
static uint8_t wifiRetryCount = 0;

// Start-Melodie nur einmal, beim ersten IDLE-Betreten: audioUpdate schaltet
// dort die Noten weiter - in den blockierenden Boot-States (OTA-Check, Fetch)
// wuerde die Melodie stocken
static bool startupJinglePlayed = false;

void setup() {
  Serial.begin(115200);

  timersInit();
  state = SystemState::INIT;
}

void loop() {
  // Audio-Service in JEDEM State (nicht-blockierend): der Boot-Beep endet so
  // nach 80 ms auch waehrend INIT/CHECK_OTA, und Tone stocken nirgends. In
  // blockierenden Calls (Fetch/OTA) laeuft es bewusst nicht - davor pausiert
  // audioPauseTone() den Ton. alarmUpdate beendet den Alarm, sobald die
  // Abfahrt erreicht ist - ebenfalls in jedem State.
  audioUpdate();
  alarmUpdate(ctx);

  switch (state) {
    case SystemState::INIT:
      error |= bootCheckRun();
      if (error & (GPIO_ERR | DISPLAY_ERR | SYS_ERR)) state = SystemState::SYS_ERROR;
      else if (error & (WIFI_ERR | TIME_ERR))         state = SystemState::CONNECTING;
      else                                            state = SystemState::CHECK_OTA;
      break;

    case SystemState::CHECK_OTA:
      if (otaCheckAvailable()) state = SystemState::PERFORM_UPDATE;
      else {
        // Pruefung gelaufen (egal ob Update vorhanden): ein aelteres
        // OTA_ERR aus einem fehlgeschlagenen Update ist entwertet
        error &= ~OTA_ERR;
        state = SystemState::FETCH_DISPLAY;
      }
      break;

    case SystemState::PERFORM_UPDATE:
      displayShowStatus("OTA", "Update wird heruntergeladen");
      otaPerformUpdate();
      error |= OTA_ERR;
      state = SystemState::IDLE;
      break;

    case SystemState::FETCH_DISPLAY:
      audioPauseTone();
      if (ctx.currentPage == UiPage::MAIN_BOARD) {
        displaySetFetching(true);
      }
      if (efaFetchDepartures()) {
        error &= ~EFA_ERR; // frischer Stand: alten Fetch-Fehler entwerten
        displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
        displayRenderActivePage(ctx);
        state = SystemState::IDLE;
      } else {
        displaySetFetching(false);
        error |= EFA_ERR;
        state = SystemState::IDLE;
      }
      break;

    case SystemState::IDLE:
      // 1. UI & Audio haben immer höchste Priorität (nicht-blockierend)
      if (!startupJinglePlayed) {
        startupJinglePlayed = true;
        audioPlaySound(SOUND_START); // Level 4: kleine Start-Melodie
      }
      {
        const ButtonGesture gesture = pollButtonGesture();
        if (handleUiInput(gesture, ctx)) renderActivePage(ctx); // nur bei Änderung
      }
      if (checkUiTimeout(ctx)) renderActivePage(ctx); // Auto-Rueckkehr sichtbar machen
      alarmCheck(ctx); // Countdown-Übergänge auch zwischen den Fetches
      displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);

      // 2. Hintergrund-Tasks (OTA, EFA, Sleep) nur starten, wenn UI frei ist
      if (!uiIsBusy(ctx)) {
        if (ctx.refreshRequested) {  // SHORT auf Board: manueller Daten-Refresh
          ctx.refreshRequested = false;
          state = wifiIsConnected() ? SystemState::FETCH_DISPLAY
                                    : SystemState::CONNECTING;
        }
        else if (!wifiIsConnected())             state = SystemState::CONNECTING;
        else if (takeOtaDueFlag())               state = SystemState::CHECK_OTA;
        else if (takeFetchDueFlag())             state = SystemState::FETCH_DISPLAY;
        else if (shouldEnterLightSleep(ctx))     state = SystemState::LIGHT_SLEEP;
      }
      break;

    case SystemState::LIGHT_SLEEP:
      // Sequenz (Display, Funk, Wake-Quellen) besitzt sleep_manager
      enterLightSleep();  // wacht bei Tasterdruck, 06:00 oder Raumlicht auf
      ctx.lastInteractionMs = millis(); // Weck-Taster zaehlt als Interaktion
      state = SystemState::FETCH_DISPLAY;
      break;

    case SystemState::CONNECTING: {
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
      break;
    }

    case SystemState::SYS_ERROR:
    default:
      // Fehlerbild bleibt stehen (displayShowError zeichnet nur bei
      // Aenderung neu); Kurzdruck startet das Kit neu
      displayShowError(error);
      if (readButtonGesture() == ButtonGesture::SHORT_PRESS) ESP.restart();
      break;
  }
}