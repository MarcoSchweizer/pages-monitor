#include "efa_client.h"
#include "config.h"
#include "net_manager.h" // isTimeSynced, TIME_VALID_THRESHOLD
#include "ui_controller.h"

#include <ArduinoJson.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <algorithm>
#include <ctype.h>
#include <stdio.h>
#include <time.h>

// =====================================================================
// EFA-Client (Verbund-unabhaengig, Stationen aus config.h)
// Port der Referenz aus main (EfaClient-Klasse -> freie Funktionen).
// =====================================================================

static std::vector<Departure> departures; // letzter Stand (leer bei Fehler)
static String lastError;

namespace {

int64_t daysFromCivil(int y, unsigned m, unsigned d) {
  y -= (m <= 2);
  const int era = (y >= 0 ? y : y - 399) / 400;
  const unsigned yoe = static_cast<unsigned>(y - era * 400);
  const unsigned doy = (153u * (m + (m > 2 ? -3u : 9u)) + 2u) / 5u + d - 1u;
  const unsigned doe = yoe * 365u + yoe / 4u - yoe / 100u + doy;
  return static_cast<int64_t>(era) * 146097 + static_cast<int64_t>(doe) - 719468;
}

bool parseIsoUtc(const char* iso, time_t& out) {
  if (!iso) return false;

  int year = 0, month = 0, day = 0, hour = 0, minute = 0, second = 0;
  if (sscanf(iso, "%4d-%2d-%2dT%2d:%2d:%2d",
             &year, &month, &day, &hour, &minute, &second) != 6) {
    return false;
  }
  if (month < 1 || month > 12 || day < 1 || day > 31 ||
      hour < 0 || hour > 23 || minute < 0 || minute > 59 ||
      second < 0 || second > 60) {
    return false;
  }

  int64_t epoch = daysFromCivil(year, static_cast<unsigned>(month),
                                static_cast<unsigned>(day)) *
                      86400LL +
                  hour * 3600LL + minute * 60LL + second;

  const char* p = iso + 19;
  if (*p == '+' || *p == '-') {
    int offHour = 0, offMinute = 0;
    if (sscanf(p + 1, "%2d:%2d", &offHour, &offMinute) != 2 &&
        sscanf(p + 1, "%2d%2d", &offHour, &offMinute) != 2) {
      offHour = offMinute = 0;
    }
    const int64_t offset = offHour * 3600LL + offMinute * 60LL;
    epoch += (*p == '+') ? -offset : offset;
  }

  out = static_cast<time_t>(epoch);
  return true;
}

bool containsIgnoreCase(const String& haystack, const char* needle) {
  if (!needle || !*needle) return true;
  String h = haystack;
  String n(needle);
  h.toLowerCase();
  n.toLowerCase();
  return h.indexOf(n) >= 0;
}

bool destinationAnyMatches(const String& destination,
                           const char* const* destinationAny) {
  if (!destinationAny || !destinationAny[0]) return true;
  for (const char* const* p = destinationAny; *p; ++p) {
    if (containsIgnoreCase(destination, *p)) return true;
  }
  return false;
}

bool lineMatches(const String& line, const char* filter) {
  if (!filter || !*filter) return true;
  String f(filter);
  if (line.equalsIgnoreCase(f)) return true;

  if (f.length() == 1 && isalpha(static_cast<unsigned char>(f[0]))) {
    return line.startsWith(f);
  }
  if (f.endsWith("*")) {
    f.remove(f.length() - 1);
    return line.startsWith(f);
  }
  return false;
}

// Request-URL fuer eine Station (Verbund-unabhaengige EFA-Parameter)
String buildRequestUrl(const StationConfig& station) {
  String url = String(EFA_BASE_URL);
  url += "?outputFormat=rapidJSON";
  url += "&type_dm=stop";
  url += "&mode=direct";
  url += "&useRealtime=1";
  url += "&limit=";
  url += String(FETCH_LIMIT);
  url += "&name_dm=";
  url += station.stopId;

  // Wenn eine konkrete Linie ohne Wildcard konfiguriert ist (z.B. "74" oder "S2"),
  // hilft line_dm der EFA-API, weniger fremde Linien mitzuschicken.
  if (station.lineFilter && *station.lineFilter &&
      strchr(station.lineFilter, '*') == nullptr &&
      strlen(station.lineFilter) > 1) {
    url += "&line_dm=";
    url += station.lineFilter;
  }
  return url;
}

// Holt die EFA-Antwort (TLS + HTTP + Streaming-JSON) in doc; setzt lastError
// und liefert false bei Transport-/Parse-Fehlern
bool fetchJson(const StationConfig& station, const String& url, JsonDocument& doc) {
  WiFiClientSecure client;
  client.setInsecure();
  // Kleine TLS-Puffer (2048/512, spart ~14 KB Heap) nur setzen, wenn der
  // Server MFLN (RFC 6066) unterstuetzt - sonst bricht der Handshake ab
  // (gleiches Muster wie ota_manager configureTls)
  if (client.probeMaxFragmentLength(EFA_HOST, 443, 2048)) {
    client.setBufferSizes(2048, 512);
  }

  HTTPClient http;
  http.setTimeout(9000);
  http.setReuse(false);
  http.setUserAgent("catch-it-esp8266/1.2");

  if (!http.begin(client, url)) {
    lastError = "HTTP begin fehlgeschlagen";
    return false;
  }

  const int httpCode = http.GET();
  Serial.printf("[EFA] %s: HTTP %d, ContentLength=%d, Heap=%u\n",
                station.shortCode, httpCode, http.getSize(), ESP.getFreeHeap());
  if (httpCode != HTTP_CODE_OK) {
    lastError = "HTTP " + String(httpCode);
    http.end();
    return false;
  }

  // Nur benoetigte JSON-Pfade parsen (Heap sparen)
  JsonDocument filter;
  filter["stopEvents"][0]["departureTimePlanned"] = true;
  filter["stopEvents"][0]["departureTimeEstimated"] = true;
  filter["stopEvents"][0]["isRealtimeControlled"] = true;
  filter["stopEvents"][0]["transportation"]["number"] = true;
  filter["stopEvents"][0]["transportation"]["destination"]["name"] = true;
  filter["stopEvents"][0]["location"]["properties"]["platformName"] = true;

  WiFiClient* stream = http.getStreamPtr();
  stream->setTimeout(3000);

  const DeserializationError err =
      deserializeJson(doc, *stream, DeserializationOption::Filter(filter));

  http.end();

  if (err) {
    lastError = String("JSON: ") + err.c_str();
    return false;
  }
  return true;
}

// Uebernimmt die gefilterten Abfahrten einer Station in out (max. 2 pro
// Station, damit z.B. SI und BH jeweils sicher vertreten sind);
// liefert die Anzahl
int collectDepartures(const StationConfig& station, time_t now,
                      const JsonDocument& doc, std::vector<Departure>& out) {
  int added = 0;
  JsonArrayConst events = doc["stopEvents"].as<JsonArrayConst>();
  for (JsonObjectConst event : events) {
    if (added >= 2) break;

    const char* estimated = event["departureTimeEstimated"];
    const char* planned = event["departureTimePlanned"];
    const char* iso = (estimated && *estimated) ? estimated : planned;

    time_t departure = 0;
    if (!parseIsoUtc(iso, departure)) continue;

    const long diffSeconds = static_cast<long>(departure - now);
    if (diffSeconds < -30 || diffSeconds > MAX_MINUTES_AHEAD * 60L) continue;

    String line = event["transportation"]["number"] | "?";
    String destination =
        event["transportation"]["destination"]["name"] | "Unbekannt";
    String platform = event["location"]["properties"]["platformName"] | "";
    line.trim();
    destination.trim();
    platform.trim();

    if (!lineMatches(line, station.lineFilter)) continue;
    if (!destinationAnyMatches(destination, station.destinationAny)) continue;
    if (station.platformFilter && *station.platformFilter &&
        !platform.equalsIgnoreCase(station.platformFilter)) {
      continue;
    }

    Departure departureEntry;
    departureEntry.line = line;
    departureEntry.destination = destination;
    departureEntry.stationCode = station.shortCode;
    departureEntry.platform = platform;
    departureEntry.departureEpoch = departure;
    departureEntry.isRealtime = (estimated && *estimated);

    // Verspaetung = Echtzeit minus Fahrplan; ohne parsebare Planzeit 0
    int16_t delayMin = 0;
    if (departureEntry.isRealtime && planned && *planned) {
      time_t plannedEpoch = departure; // Fallback bei Parsefehler: 0 min
      if (parseIsoUtc(planned, plannedEpoch)) {
        delayMin = static_cast<int16_t>((departure - plannedEpoch) / 60);
      }
    }
    departureEntry.delayMin = delayMin;
    out.push_back(departureEntry);
    ++added;

    Serial.printf("  [EFA] %-2s %s -> %-16s %lldmin (%+dmin) %s\n",
                  station.shortCode, line.c_str(), destination.c_str(),
                  (long long)(departure - now) / 60, delayMin,
                  platform.length() > 0 ? platform.c_str() : "");
  }

  Serial.printf("[EFA] %s: %d Abfahrten uebernommen\n", station.shortCode,
                added);
  return added;
}

bool fetchStation(const StationConfig& station, time_t now,
                  std::vector<Departure>& outDepartures) {
  const String url = buildRequestUrl(station);

  JsonDocument doc;
  if (!fetchJson(station, url, doc)) return false;

  collectDepartures(station, now, doc, outDepartures);
  return true;
}

} // namespace

bool efaInit() {
  // Plausibilitaet der Stations-Konfiguration (config.h)
  if (NUM_STATIONS == 0) return false;
  for (size_t i = 0; i < NUM_STATIONS; ++i) {
    const StationConfig& s = STATIONS[i];
    if (!s.stopId || !*s.stopId) return false;
    if (!s.shortCode || !*s.shortCode) return false;
  }
  return true;
}

bool efaFetchDepartures() {
  departures.clear();
  lastError = "";

  if (!isTimeSynced() || time(nullptr) < TIME_VALID_THRESHOLD) {
    lastError = "Systemzeit noch nicht synchron";
    return false;
  }
  time_t now = 0;
  time(&now);

  std::vector<Departure> all;
  all.reserve(NUM_STATIONS * 2);

  bool anyStationOk = false;
  for (size_t i = 0; i < NUM_STATIONS; ++i) {
    if (fetchStation(STATIONS[i], now, all)) {
      anyStationOk = true;
    } else {
      Serial.printf("EFA %s: %s\n", STATIONS[i].shortCode, lastError.c_str());
    }
  }

  if (!anyStationOk) {
    return false;
  }

  std::sort(all.begin(), all.end(), [](const Departure& a, const Departure& b) {
    return a.departureEpoch < b.departureEpoch;
  });

  if (all.size() > static_cast<size_t>(MAX_DEPARTURES)) {
    all.resize(MAX_DEPARTURES);
  }

  departures.swap(all);

  Serial.println("[EFA] Abfahrten gesamt:");
  for (const Departure& d : departures) {
    const long min = (d.departureEpoch - now) / 60;
    Serial.printf("  %-2s Linie %s -> %s in %ldmin (%s)\n",
                  d.stationCode.c_str(), d.line.c_str(),
                  d.destination.c_str(), min,
                  d.isRealtime ? "realtime" : "fahrplan");
  }

  return true;
}

const std::vector<Departure>& efaDepartures() {
  return departures;
}

