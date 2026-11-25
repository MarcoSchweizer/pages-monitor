#include <Arduino.h>
#include <vector>
#include "config.h"
#include "display_manager.h"
#include "network_manager.h"
#include "kvv_client.h"

DisplayManager display;
NetworkManager network;
KvvClient kvv;

std::vector<Departure> departures;
unsigned long lastFetchTime = 0;
unsigned long lastOtaCheck  = 0;

void setup() {
  Serial.begin(115200);

  display.init();
  network.ensureConnected(display);
  network.checkForOtaUpdate(display);
}

void loop() {
  network.ensureConnected(display);

  unsigned long now = millis();

  if (now - lastOtaCheck >= OTA_INTERVAL_MS) {
    lastOtaCheck = now;
    network.checkForOtaUpdate(display);
  }

  if (lastFetchTime == 0 || now - lastFetchTime >= FETCH_INTERVAL_MS) {
    lastFetchTime = now;
    kvv.fetchDepartures(departures);
    display.renderDepartures(departures);
  }

  delay(100);
}