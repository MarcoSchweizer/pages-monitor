#pragma once
#include <Arduino.h>
#include <vector>
#include "config.h"

struct Departure {
  String line;
  String destination;
  String stationCode;
  String platform;
  time_t departureEpoch; // UTC
  bool isRealtime;
};

// Generischer EFA-Client (Verbund-unabhängig).
// Liefert Live-Abfahrten mehrerer Haltestellen, optional gefiltert nach
// Linie, Ziel(en) und Gleis. Die Richtungslogik läuft lokal, da EFA die
// direction_dm-Semantik nicht zuverlässig abbildet.
class EfaClient {
public:
  // Liefert true, wenn mindestens eine Haltestelle erfolgreich abgefragt wurde.
  // outDepartures wird nur bei Erfolg gefüllt/sortiert.
  bool fetchDepartures(std::vector<Departure>& outDepartures);

  const String& lastError() const { return _lastError; }

private:
  bool fetchStation(const StationConfig& station, time_t now,
                    std::vector<Departure>& outDepartures);
  String _lastError;
};
