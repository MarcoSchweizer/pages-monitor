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
  int16_t delayMin = 0;   // Echtzeit-Verspaetung in min (negativ = frueher)
};

// =====================================================================
// AUDIO-TYPEN
// =====================================================================
enum SoundId { 
  SOUND_NONE, 
  SOUND_CLICK, 
  SOUND_LONG_ACK, 
  SOUND_ALARM,
  SOUND_START  // Start-Melodie beim ersten IDLE-Betreten (Level 4)
};

// Buzzer-Lautstaerke in % Duty: ueber ~50 % klingt der Piezo nicht lauter,
// deshalb deckelt die UI dort (statt Werte anzubieten, die keinen Effekt
// haben - audio startTone clamp't zusaetzlich)
constexpr uint8_t AUDIO_VOLUME_MAX = 50;

// =====================================================================
// UI-SEITEN & BUTTON-GESTEN (Anwendungs-Ebene im IDLE-State)
// =====================================================================
enum class UiPage {
  MAIN_BOARD,      // Abfahrtsmonitor
  SETTINGS_MENU,   // Menü-Liste (Zurueck, Helligkeit, Alarmvorlauf, Standby, Firmware)
  PARAM_EDIT,      // Inline-Bearbeitung des gewählten Parameters
  FIRMWARE_INFO,   // Version/IP + Auswahl "Software"
  SOFTWARE_INFO    // Easter-Egg-Seite (drawFirmwareIcon)
};

enum class MenuItem : uint8_t {
  EXIT = 0,
  BRIGHTNESS_FACTOR,
  ALERT_OFFSET,
  VOLUME,
  STANDBY_TIMEOUT,
  FIRMWARE_INFO,
  COUNT
};

enum class ButtonGesture {
  NONE,
  SHORT_PRESS,
  DOUBLE_PRESS,
  LONG_PRESS,
  LONG_PRESS_REPEAT  // feuert im Halten alle 200 ms; nur PARAM_EDIT wertet ihn aus
};

// Laufzeit-Kontext für die Button-Entscheidungstabelle & Einstellungen
struct AppContext {
  UiPage   currentPage       = UiPage::MAIN_BOARD;
  MenuItem selectedMenuItem  = MenuItem::EXIT;  // Cursor im SETTINGS_MENU
  uint8_t  firmwareCursor    = 0;      // FIRMWARE_INFO: 0=Zurueck, 1=Software

  bool     alertEnabled      = false;  // Default AUS; DOUBLE auf Main schaltet ON/OFF
  bool     buzzerRinging     = false;  // Aktiver Catch-It-Alarm
  bool     buzzerSnoozed     = false;
  bool     refreshRequested  = false;  // SHORT auf Board -> main: FETCH_DISPLAY

  float    brightnessFactor  = 1.00f;  // 0.00 .. 1.00 (Schritt +0.10, Wrap)
  uint8_t  volume            = 50;     // 0 .. AUDIO_VOLUME_MAX Buzzer-Lautstaerke (Schritt +5)
  uint8_t  alertOffsetMin    = 4;      // 0 .. 60 min (Schritt +1, Wrap)
  uint8_t  standbyTimeoutMin = 5;      // 1 .. 60 min Inaktivitaet bis LIGHT_SLEEP
  uint32_t lastInteractionMs = 0;      // fuer UI-/Sleep-Timeouts (nur echte Gesten)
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
