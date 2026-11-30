#include <Arduino.h>
#include <algorithm>
#include <time.h>
#include <vector>

#include "config.h"
#include "display_manager.h"
#include "kvv_client.h"
#include "net_manager.h"

DisplayManager display;
NetManager network;
KvvClient kvv;

std::vector<Departure> departures;

unsigned long lastFetchTime = 0;
unsigned long lastRenderTime = 0;
bool lastFetchOk = true;
bool lastFetchPartialError = false;
bool firstRender = true;

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("catch-it KVV Display startet...");

  display.init();
  display.showStatus("catch-it", "Starte...");

  network.begin(display);

  if (network.isTimeSynced()) {
    display.showStatus("catch-it", "Lade Abfahrten...");
  }
}

void loop() {
  network.loop(display);

  if (!network.isTimeSynced()) {
    delay(100);
    return;
  }

  const unsigned long now = millis();
  const unsigned long fetchInterval =
      lastFetchOk ? FETCH_INTERVAL_MS : FETCH_RETRY_MS;
  const bool fetchDue =
      (lastFetchTime == 0) || ((now - lastFetchTime) >= fetchInterval);

  bool fetched = false;
  if (network.isConnected() && fetchDue) {
    lastFetchTime = now;
    fetched = true;

    std::vector<Departure> freshDepartures;
    if (kvv.fetchDepartures(freshDepartures)) {
      departures.swap(freshDepartures);
      lastFetchOk = true;
      lastFetchPartialError = kvv.lastError().length() > 0;
      if (lastFetchPartialError) {
        Serial.printf("Teilweise fehlgeschlagen: %s\n", kvv.lastError().c_str());
      }
    } else {
      lastFetchOk = false;
      lastFetchPartialError = true;
      Serial.printf("Abfrage fehlgeschlagen: %s\n", kvv.lastError().c_str());
    }
  }

  if (firstRender || fetched || ((now - lastRenderTime) >= RENDER_INTERVAL_MS)) {
    lastRenderTime = now;
    firstRender = false;

    // Bereits abgefahrene Einträge entfernen, damit die Liste nicht
    // minutenlang "jetzt" anzeigt.
    time_t currentTime = 0;
    time(&currentTime);
    departures.erase(
        std::remove_if(departures.begin(), departures.end(),
                       [currentTime](const Departure& departure) {
                         return departure.departureEpoch < (currentTime - 30);
                       }),
        departures.end());

    const bool stale =
        !network.isConnected() || (lastFetchTime == 0) || !lastFetchOk ||
        lastFetchPartialError ||
        ((millis() - lastFetchTime) > (FETCH_INTERVAL_MS * 2));

    display.renderDepartures(departures, network.isConnected(), stale);
  }

  delay(50);
}
