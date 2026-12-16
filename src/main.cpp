#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "audio.h"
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

void setup() {
  Serial.begin(115200);

  timersInit();
  state = SystemState::INIT;
}

void loop() {
  switch (state) {
    case SystemState::INIT:
      error |= bootCheckRun();
      if (error & (GPIO_ERR | DISPLAY_ERR | SYS_ERR)) state = SystemState::SYS_ERROR;
      else if (error & (WIFI_ERR | TIME_ERR))         state = SystemState::CONNECTING;
      else                                            state = SystemState::CHECK_OTA;
      break;

    case SystemState::CHECK_OTA:
      if (otaCheckAvailable()) state = SystemState::PERFORM_UPDATE;
      else                     state = SystemState::FETCH_DISPLAY;
      break;

    case SystemState::PERFORM_UPDATE:
      displayShowStatus("OTA", "Update wird heruntergeladen");
      otaPerformUpdate();
      error |= OTA_ERR;
      state = SystemState::IDLE;
      break;

    case SystemState::FETCH_DISPLAY:
      if (efaFetchDepartures()) {
        displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
        displayRenderActivePage(ctx);
        state = SystemState::IDLE;
      } else {
        error |= EFA_ERR;
        state = SystemState::IDLE;
      }
      break;

    case SystemState::IDLE:
      // 1. UI & Audio haben immer höchste Priorität (nicht-blockierend)
      {
        const ButtonGesture gesture = pollButtonGesture();
        handleUiInput(gesture, ctx);
        if (gesture != ButtonGesture::NONE) renderActivePage(ctx); // Sofort-Feedback
      }
      audioCheckAlarm(ctx); // Countdown-Übergänge auch zwischen den Fetches
      audioUpdate();
      displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);

      // 2. Hintergrund-Tasks (OTA, EFA, Sleep) nur starten, wenn UI frei ist
      if (!uiIsBusy(ctx)) {
        if (!wifiIsConnected())                  state = SystemState::CONNECTING;
        else if (takeOtaDueFlag())               state = SystemState::CHECK_OTA;
        else if (takeFetchDueFlag())             state = SystemState::FETCH_DISPLAY;
        else if (shouldEnterLightSleep(ctx))     state = SystemState::LIGHT_SLEEP;
      }
      break;

    case SystemState::LIGHT_SLEEP:
      // Sequenz (Display, Funk, Wake-Quellen) besitzt sleep_manager
      enterLightSleep();  // wacht bei Tasterdruck, 06:00 oder Raumlicht auf
      state = SystemState::FETCH_DISPLAY;
      break;

    case SystemState::CONNECTING: {
      IPAddress ip;
      displayShowStatus("WLAN", "verbinde...");
      if (wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip) && timeSync()) {
        error &= ~WIFI_ERR;
        const String ipStr = ip.toString();
        displayShowStatus("WLAN", ipStr.c_str());
        state = SystemState::CHECK_OTA;
      } else {
        error |= WIFI_ERR;
        displayShowStatus("WLAN", "fehlgeschlagen");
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