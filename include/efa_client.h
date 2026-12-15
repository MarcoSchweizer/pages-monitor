// efa_client.h
#pragma once
#include <vector>

#include "types.h"

bool efaInit();                                 // Stationen/Filter aus config.h prüfen
bool efaFetchDepartures();                      // alle STATIONS abfragen & sortieren
const std::vector<Departure>& efaDepartures();  // letzter Stand (leer bei Fehler)
const char* efaLastError();
