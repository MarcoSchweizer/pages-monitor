#include "efa_client.h"
#include "config.h"

#include <ArduinoJson.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>
#include <algorithm>
#include <ctype.h>
#include <stdio.h>
#include <time.h>

namespace {

// ---------------------------------------------------------------------
// UTC-Zeit ohne Abhängigkeit von der lokalen Zeitzone parsen.
// Die EFA-API liefert z. B. "2026-11-25T13:22:00Z".
// ---------------------------------------------------------------------
int64_t daysFromCivil(int y, unsigned m, unsigned d) {
  // Howard Hinnants civil_from_days, days since 1970-01-01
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

  // Optionalen Offset ("+02:00", "-0500") berücksichtigen. Ein "Z" oder
  // fehlender Suffix bedeutet UTC.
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

// Prüft, ob das Ziel zu mindestens einem Eintrag von destinationAny passt.
// Eine leere bzw. ausschließlich nullptr-terminierte Liste filtert nicht.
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

  // "S" matcht S1..S9, "1" dagegen nur exakt Linie 1 (nicht 10).
  if (f.length() == 1 && isalpha(static_cast<unsigned char>(f[0]))) {
    return line.startsWith(f);
  }
  if (f.endsWith("*")) {
    f.remove(f.length() - 1);
    return line.startsWith(f);
  }
  return false;
}

} // namespace

bool EfaClient::fetchStation(const StationConfig& station, time_t now,
                             std::vector<Departure>& outDepartures) {
  String url = String(EFA_BASE_URL);
  url += "?outputFormat=rapidJSON";
  url += "&type_dm=stop";
  url += "&mode=direct";
  url += "&useRealtime=1";
  url += "&limit=";
  url += String(FETCH_LIMIT);
  url += "&name_dm=";
  url += station.stopId;

  WiFiClientSecure client;
  client.setInsecure(); // Hobby-Projekt; für Produktion CA-Pinning ergänzen.

  HTTPClient http;
  http.setTimeout(9000); // ESP8266-HTTPClient kennt kein separates Verbindungs-Timeout
  http.setReuse(false);
  http.setUserAgent("catch-it-esp8266/1.2");

  if (!http.begin(client, url)) {
    _lastError = "HTTP begin fehlgeschlagen";
    return false;
  }

  const int httpCode = http.GET();
  Serial.printf("[EFA] %s: HTTP %d, ContentLength=%d\n", station.shortCode,
                httpCode, http.getSize());
  if (httpCode != HTTP_CODE_OK) {
    _lastError = "HTTP " + String(httpCode);
    http.end();
    return false;
  }

  // Nur die tatsächlich benötigten Felder deserialisieren.
  JsonDocument filter;
  filter["stopEvents"][0]["departureTimePlanned"] = true;
  filter["stopEvents"][0]["departureTimeEstimated"] = true;
  filter["stopEvents"][0]["isRealtimeControlled"] = true;
  filter["stopEvents"][0]["transportation"]["number"] = true;
  filter["stopEvents"][0]["transportation"]["destination"]["name"] = true;
  filter["stopEvents"][0]["location"]["properties"]["platformName"] = true;

  // Body manuell über den TLS-Stream lesen (getStream()) und dabei die
  // gelesenen Bytes zählen. getString()/writeToStream lieferten trotz korrektem
  // ContentLength leeren Body - Diagnose, ob überhaupt TLS-Bytes ankommen.
  String body;
  body.reserve(http.getSize() > 0 ? http.getSize() : 2048);
  {
    Stream& stream = http.getStream();
    const uint32_t deadline = millis() + 15000UL;
    const int want = (int)http.getSize();
    while (millis() < deadline) {
      while (stream.available()) {
        body += (char)stream.read();
      }
      if (want > 0 && (int)body.length() >= want) break;
      yield();
    }
    // BearSSL puffert auch nach connected=0 evtl. noch Bytes. Falls vor want
    // abgebrochen, einmal kurz nachziehen.
    if (want > 0 && (int)body.length() < want) {
      const uint32_t extra = millis() + 2000UL;
      while (millis() < extra && (int)body.length() < want) {
        while (stream.available()) body += (char)stream.read();
        yield();
      }
    }
    Serial.printf("  [EFA-DBG] read=%d want=%d connected=%d\n",
                  (int)body.length(), want, (int)client.connected());
  }
  http.end();
  if (body.length() == 0) {
    _lastError = "Leere Antwort";
    return false;
  }

  JsonDocument doc;
  const DeserializationError err =
      deserializeJson(doc, body, DeserializationOption::Filter(filter));

  if (err) {
    _lastError = String("JSON: ") + err.c_str();
    return false;
  }

  JsonArray events = doc["stopEvents"].as<JsonArray>();
  for (JsonObject event : events) {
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
    outDepartures.push_back(departureEntry);

    Serial.printf("  [EFA] %-2s %s -> %-16s %lldmin %s\n",
                  station.shortCode, line.c_str(), destination.c_str(),
                  (long long)(departure - now) / 60,
                  platform.length() > 0 ? platform.c_str() : "");
  }

  Serial.printf("[EFA] %s: %d Abfahrten\n", station.shortCode,
                static_cast<int>(outDepartures.size()));

  return true;
}

bool EfaClient::fetchDepartures(std::vector<Departure>& outDepartures) {
  outDepartures.clear();
  _lastError = "";

  time_t now = 0;
  time(&now);
  if (now < 1700000000) {
    _lastError = "Systemzeit noch nicht synchron";
    return false;
  }

  std::vector<Departure> all;
  all.reserve(NUM_STATIONS * FETCH_LIMIT);

  bool anyStationOk = false;
  for (size_t i = 0; i < NUM_STATIONS; ++i) {
    if (fetchStation(STATIONS[i], now, all)) {
      anyStationOk = true;
    } else {
      Serial.printf("EFA %s: %s\n", STATIONS[i].shortCode, _lastError.c_str());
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

  outDepartures.swap(all);

  Serial.println("[EFA] Abfahrten gesamt:");
  for (const Departure& d : outDepartures) {
    const long min = (d.departureEpoch - now) / 60;
    Serial.printf("  %-2s Linie %s -> %s in %ldmin (%s)\n",
                  d.stationCode.c_str(), d.line.c_str(),
                  d.destination.c_str(), min,
                  d.isRealtime ? "realtime" : "fahrplan");
  }

  return true;
}
