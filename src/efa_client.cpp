#include "efa_client.h"

// =====================================================================
// EFA-Client (Verbund-unabhaengig, Stationen aus config.h) - Stub-Stand
// =====================================================================

static std::vector<Departure> departures; // letzter Stand (leer bei Fehler)

bool efaInit() {
    // TODO: STATIONS/Filter aus config.h auf Plausibilitaet pruefen
    return true;
}

bool efaFetchDepartures() {
    // TODO: alle STATIONS abfragen (HTTPS -> writeToStream/StringSink,
    // FETCH_LIMIT klein halten), JSON parsen, nach Abfahrtszeit sortieren
    departures.clear();
    return false; // Stub: keine Daten
}

const std::vector<Departure>& efaDepartures() {
    return departures;
}

const char* efaLastError() {
    // TODO: letzter Fehlertext
    return "";
}
