#include "boot_check.h"
#include "display_manager.h"
#include "gpio.h"
#include "audio.h"
#include "settings.h"
#include "net_manager.h"
#include "efa_client.h"

namespace {

// =====================================================================
// Boot-Checkliste: die Tabelle steuert Ablauf UND Anzeige
// =====================================================================
struct BootStep {
  const char* label;
  bool      (*run)();   // true = Schritt bestanden
  ErrorCode   errFlag;  // Flag, das dieser Beitrag zur Rueckgabe beitraegt
};

bool stepWifi() {
  IPAddress ip;  // IP-Anzeige uebernimmt spaeter der CONNECTING-State
  return wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip);
}

const BootStep BOOT_STEPS[] = {
  // label                      run            errFlag
  { "Check Display",          displayInit,   DISPLAY_ERR },
  { "Initialize GPIO",        gpioInit,      GPIO_ERR    },
  { "Initialize Audio",       audioInit,     AUDIO_ERR   },
  { "Initialize Filesystem",  settingsInit,  SYS_ERR     },
  { "Check EFA Config",       efaInit,       EFA_ERR     },
  { "Connect Wifi",           stepWifi,      WIFI_ERR    },
  { "Connect Time",           timeSync,      TIME_ERR    },
};
constexpr uint8_t BOOT_STEP_COUNT = sizeof(BOOT_STEPS) / sizeof(BOOT_STEPS[0]);

CheckItem checkItems[BOOT_STEP_COUNT];

} // namespace

ErrorCode bootCheckRun() {
  for (uint8_t i = 0; i < BOOT_STEP_COUNT; ++i) {
    checkItems[i] = { BOOT_STEPS[i].label, CheckState::PENDING };
  }

  ErrorCode failed = NO_ERR;
  for (uint8_t i = 0; i < BOOT_STEP_COUNT; ++i) {
    // Vor displayInit() (i == 0) ist das Display noch gar nicht initialisiert!
    if (i > 0) {
      checkItems[i].state = CheckState::RUNNING;
      displayRenderChecklist("Initialization Checks ...", checkItems, BOOT_STEP_COUNT, i);
    }

    const bool ok = BOOT_STEPS[i].run();
    checkItems[i].state = ok ? CheckState::PASS : CheckState::FAIL;
    if (!ok) failed |= BOOT_STEPS[i].errFlag;

    // Direkt nach displayInit() (i == 0) wird hier das ERSTE Mal gezeichnet:
    // Header-Balken + alle 7 Eintraege (Schritt 0 = PASS, Rest = PENDING)
    displayRenderChecklist("Initialization Checks ...", checkItems, BOOT_STEP_COUNT, i);
  }
  return failed;
}