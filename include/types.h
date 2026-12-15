#pragma once
#include <Arduino.h>

// =====================================================================
// BITMASKEN FÜR SYSTEMFEHLER (mehrere Fehler gleichzeitig kombinierbar)
// =====================================================================
using error_code = uint16_t;

enum ErrorFlag : ErrorCode {
  NO_ERR      = 0,
  GPIO_ERR    = (1 << 0),
  DISPLAY_ERR = (1 << 1),
  WIFI_ERR    = (1 << 2),
  TIME_ERR    = (1 << 3),
  OTA_ERR     = (1 << 4),
  EFA_ERR     = (1 << 5)
};

// =====================================================================
// HAUPT-ZUSTANDSAUTOMAT (System-Ebene)
// =====================================================================
enum class SystemState {
  INIT,
  CHECK_OTA,
  PERFORM_UPDATE,
  FETCH_DISPLAY,
  IDLE,
  LIGHT_SLEEP,
  CONN_ERROR,
  SYS_ERROR
};

// =====================================================================
// UI-SEITEN & BUTTON-GESTEN (Anwendungs-Ebene im IDLE-State)
// =====================================================================
enum class UiPage {
  MAIN_BOARD,      // Abfahrtsmonitor
  SETTINGS_MENU,   // Menü-Liste (EXIT, BRIGHTNESS, ALERT, FIRMWARE)
  PARAM_EDIT       // Inline-Bearbeitung des gewählten Parameters
};

enum class MenuItem : uint8_t {
  EXIT = 0,
  BRIGHTNESS_FACTOR,
  ALERT_OFFSET,
  FIRMWARE_INFO,
  COUNT
};

enum class ButtonGesture {
  NONE,
  SHORT_PRESS,
  DOUBLE_PRESS,
  LONG_PRESS_3S
};

// Laufzeit-Kontext für deine Button-Entscheidungstabelle & Einstellungen
struct AppContext {
  UiPage   currentPage       = UiPage::MAIN_BOARD;
  MenuItem selectedMenuItem  = MenuItem::EXIT;

  bool     displayOn         = true;
  bool     alertEnabled      = true;   // DOUBLE auf Main schaltet Alert ON/OFF
  bool     buzzerRinging     = false;  // Aktiver Catch-It-Alarm
  bool     buzzerSnoozed     = false;

  float    brightnessFactor  = 1.00f;  // 0.00 .. 1.00 (Step +0.10 mit Overflow)
  uint8_t  alertOffsetMin    = 4;      // 0 .. 60 min (Step +1 oder +5 mit Overflow)
  uint32_t lastInteractionMs = 0;      // Für 5-Min-Inaktivitäts-Check vor Sleep
};