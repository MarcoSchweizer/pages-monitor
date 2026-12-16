#include "ota_manager.h"
#include "config.h"

// =====================================================================
// OTA Manager (Package-Registry) - Stub-Stand
// =====================================================================

bool otaInit() {
    // TODO: OTA-Client initialisieren (OTA_PACKAGE, FIRMWARE_VERSION)
    return true;
}

bool otaCheckAvailable() {
    // TODO: Registry nach neuerer Version abfragen (OTA_CHECK_INTERVAL_MS)
    return false; // Stub: kein Update verfuegbar
}

void otaPerformUpdate() {
    // TODO: Firmware flashen & rebooten; bei Fehler zurueckkehren
}

const char* otaLastError() {
    // TODO: letzter Fehlertext
    return "";
}
