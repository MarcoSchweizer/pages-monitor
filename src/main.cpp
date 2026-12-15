#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "audio.h"
#include "display_manager.h"
#include "net_manager.h"
#include "ota_manager.h"
#include "efa_client.h"
#include "ui_controller.h"
#include "sleep_manager.h"

ErrorCode   error = NO_ERR;
SystemState state = INIT;
AppContext   ctx;

void setup() {
  Serial.begin(115200);

  if (!displayInit())  error |= DISPLAY_ERR; // SPI + ST7789 + Startscreen
  if (!gpioInit())     error |= GPIO_ERR;    // Button-ISR, LDR, PIN_GPIO12_FREE
  if (!audioInit())    error |= GPIO_ERR;    // Piezo + Start-Pieps
  if (!settingsInit()) error |= SYS_ERR;     // Gespeicherte Helligkeit & Alert-Offset laden

  timersInit();                            // 40s- & 24h-Ticker scharf schalten
  state = INIT;
}

void loop() {
  switch (state) {
    case INIT:
      if (error & (GPIO_ERR | DISPLAY_ERR)) state = SYS_ERROR;
      else                                state = CONN_ERROR; // Erstmalig WLAN + NTP holen
      break;

    case CHECK_OTA:
      if (otaCheckAvailable()) state = PERFORM_UPDATE;
      else                     state = FETCH_DISPLAY;
      break;

    case PERFORM_UPDATE:
      otaPerformUpdate();      // rebootet bei Erfolg
      error |= OTA_ERR;
      state = IDLE;
      break;

    case FETCH_DISPLAY:
      if (efaFetchDepartures()) {
        displayApplyBrightness(readLdrRaw(), ctx.brightFactor);
        audioCheckAlarm(ctx);
        displayRenderActivePage(ctx);
        state = IDLE;
      } else {
        error |= EFA_ERR;
        state = IDLE;
      }
      break;

    case IDLE:
      // 1. UI & Audio haben immer höchste Priorität (nicht-blockierend)
      handleUiInput(pollButtonGesture(), ctx);
      audioUpdate();
      displayApplyBrightness(readLdrRaw(), ctx.brightFactor);

      // 2. Hintergrund-Tasks (OTA, EFA, Sleep) nur starten, wenn UI frei ist
      if (!uiIsBusy(ctx)) {
        if (!wifiIsConnected())         state = CONN_ERROR;
        else if (takeOtaDueFlag())      state = CHECK_OTA;
        else if (takeFetchDueFlag())    state = FETCH_DISPLAY;
        else if (sleepShouldEnter(ctx)) state = LIGHT_SLEEP;
      }
      break;

    case LIGHT_SLEEP:
      displaySetPower(false);
      sleepEnterLightSleep();  // wacht bei Button-Push oder um 06:00 Uhr auf
      displaySetPower(true);
      state = FETCH_DISPLAY;
      break;

    case CONN_ERROR:
      if (wifiConnect() && timeSync()) {
        error &= ~WIFI_ERR;
        state = CHECK_OTA;
      }
      break;

    case SYS_ERROR:
    default:
      displayShowError(error);
      break;
  }
}