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

ErrorCode   error = NO_ERR;
SystemState state = SystemState::INIT;
AppContext   ctx;

void setup() {
  Serial.begin(115200);

  if (!displayInit())  error |= DISPLAY_ERR;
  if (!gpioInit())     error |= GPIO_ERR;
  if (!audioInit())    error |= AUDIO_ERR;
  if (!settingsInit()) error |= SYS_ERR;

  timersInit();
  state = SystemState::INIT;
}

void loop() {
  switch (state) {
    case SystemState::INIT:
      if (error & (GPIO_ERR | DISPLAY_ERR)) state = SystemState::SYS_ERROR;
      else                                state = SystemState::CONNECTING; // Erstmalig WLAN + NTP holen
      break;

    case SystemState::CHECK_OTA:
      if (otaCheckAvailable()) state = SystemState::PERFORM_UPDATE;
      else                     state = SystemState::FETCH_DISPLAY;
      break;

    case SystemState::PERFORM_UPDATE:
      otaPerformUpdate();      // rebootet bei Erfolg
      error |= OTA_ERR;
      state = SystemState::IDLE;
      break;

    case SystemState::FETCH_DISPLAY:
      if (efaFetchDepartures()) {
        displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
        audioCheckAlarm(ctx);
        displayRenderActivePage(ctx);
        state = SystemState::IDLE;
      } else {
        error |= EFA_ERR;
        state = SystemState::IDLE;
      }
      break;

    case SystemState::IDLE:
      // 1. UI & Audio haben immer höchste Priorität (nicht-blockierend)
      handleUiInput(pollButtonGesture(), ctx);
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
      displaySetPower(false);
      enterLightSleep();  // wacht bei Button-Push oder um 06:00 Uhr auf
      displaySetPower(true);
      state = SystemState::FETCH_DISPLAY;
      break;

    case SystemState::CONNECTING:
      if (wifiConnect() && timeSync()) {
        error &= ~WIFI_ERR;
        state = SystemState::CHECK_OTA;
      }
      break;

    case SystemState::SYS_ERROR:
    default:
      displayShowError(error);
      break;
  }
}