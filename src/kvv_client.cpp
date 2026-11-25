#include "kvv_client.h"
#include "config.h"
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <algorithm>
#include <time.h>

time_t KvvClient::parseIsoTime(const char* isoStr) {
  if (!isoStr || strlen(isoStr) < 19) return 0;
  struct tm tm = {0};
  sscanf(isoStr, "%4d-%2d-%2dT%2d:%2d:%2d",
         &tm.tm_year, &tm.tm_mon, &tm.tm_mday,
         &tm.tm_hour, &tm.tm_min, &tm.tm_sec);
  tm.tm_year -= 1900;
  tm.tm_mon  -= 1;
  return mktime(&tm);
}

void KvvClient::fetchDepartures(std::vector<Departure>& outDepartures) {
  outDepartures.clear();

  time_t now;
  time(&now);
  if (now < 1700000000) return; // Warten bis NTP-Zeit synchronisiert ist

  WiFiClientSecure client;
  client.setInsecure();

  // JSON-Filter verwirft nicht benötigte Felder direkt beim Streamen
  JsonDocument filter;
  filter["stopEvents"][0]["departureTimePlanned"]   = true;
  filter["stopEvents"][0]["departureTimeEstimated"] = true;
  filter["stopEvents"][0]["transportation"]["number"] = true;
  filter["stopEvents"][0]["transportation"]["destination"]["name"] = true;

  for (int i = 0; i < NUM_STATIONS; i++) {
    String url = "https://projekte.kvv-efa.de/sl3-alone/XML_DM_REQUEST?outputFormat=rapidJSON&type_dm=any&mode=direct&limit=4&name_dm=" + String(STATIONS[i].stopId);
    if (strlen(STATIONS[i].directionId) > 0) {
      url += "&direction_dm=" + String(STATIONS[i].directionId);
    }

    HTTPClient http;
    if (http.begin(client, url)) {
      if (http.GET() == HTTP_CODE_OK) {
        JsonDocument doc;
        DeserializationError err = deserializeJson(doc, http.getStream(), DeserializationOption::Filter(filter));

        if (!err) {
          JsonArray events = doc["stopEvents"].as<JsonArray>();
          for (JsonObject ev : events) {
            const char* estTime  = ev["departureTimeEstimated"];
            const char* planTime = ev["departureTimePlanned"];
            bool realtime = (estTime != nullptr);
            time_t depTime = parseIsoTime(realtime ? estTime : planTime);

            int diffMin = (depTime - now) / 60;
            if (diffMin >= 0 && diffMin <= 90) {
              Departure d;
              d.line         = ev["transportation"]["number"] | "?";
              d.destination  = ev["transportation"]["destination"]["name"] | "Unbekannt";
              d.stationCode  = STATIONS[i].shortCode;
              d.minutesUntil = diffMin;
              d.isRealtime   = realtime;

              d.destination.replace("Karlsruhe ", "");
              d.destination.replace("Karlsruhe, ", "");
              outDepartures.push_back(d);
            }
          }
        }
      }
      http.end();
    }
  }

  std::sort(outDepartures.begin(), outDepartures.end(), [](const Departure& a, const Departure& b) {
    return a.minutesUntil < b.minutesUntil;
  });
}