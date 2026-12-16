#pragma once
#include <Arduino.h>

// =====================================================================
// BITMASKEN FÜR SYSTEMFEHLER (mehrere Fehler gleichzeitig kombinierbar)
// =====================================================================
using ErrorCode = uint16_t;

enum ErrorFlag : ErrorCode {
  NO_ERR      = 0,
  GPIO_ERR    = (1 << 0),
  DISPLAY_ERR = (1 << 1),
  WIFI_ERR    = (1 << 2),
  TIME_ERR    = (1 << 3),
  OTA_ERR     = (1 << 4),
  EFA_ERR     = (1 << 5),
  AUDIO_ERR   = (1 << 6),
  SYS_ERR     = (1 << 7)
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
  CONNECTING,
  SYS_ERROR
};

// =====================================================================
// EFA-DATENTYP (geteilt zwischen efa_client & display_manager)
// =====================================================================
struct Departure {
  String line;
  String destination;
  String stationCode;
  String platform;
  time_t departureEpoch;
  bool   isRealtime;
};

// =====================================================================
// AUDIO-TYPEN
// =====================================================================
enum SoundId { 
  SOUND_NONE, 
  SOUND_CLICK, 
  SOUND_LONG_ACK, 
  SOUND_ALARM 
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

// Laufzeit-Kontext für die Button-Entscheidungstabelle & Einstellungen
struct AppContext {
  UiPage   currentPage       = UiPage::MAIN_BOARD;
  MenuItem selectedMenuItem  = MenuItem::EXIT;

  bool     displayOn         = true;
  bool     alertEnabled      = true;   // DOUBLE auf Main schaltet Alert ON/OFF
  bool     buzzerRinging     = false;  // Aktiver Catch-It-Alarm
  bool     buzzerSnoozed     = false;

  float    brightnessFactor  = 1.00f;  // 0.00 .. 1.00 (Step +0.10 mit Overflow)
  uint8_t  alertOffsetMin    = 4;      // 0 .. 60 min (Step +1 oder +5 mit Overflow)
  uint32_t lastInteractionMs = 0;      // für SLEEP_INACTIVITY_MS-Check vor Sleep
};

// =====================================================================
// BOOT-CHECKLISTE (Anzeige-Zustand einer Pruefzeile)
// =====================================================================
enum class CheckState : uint8_t {
  PENDING,  // offener Kreis
  RUNNING,  // gestrichelter Kreis (aktueller Schritt)
  PASS,     // gruenes Haken-Symbol
  FAIL      // rotes X-Symbol
};

struct CheckItem {
  const char* label;
  CheckState  state;
};
