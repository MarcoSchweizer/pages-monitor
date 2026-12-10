// =====================================================================
// Test-Programm: VVS-Abfahrten zyklisch einlesen (EFA-Client) + Serial
// ---------------------------------------------------------------------
//   pio run -e efa_api_test
//   pio run -e efa_api_test -t upload
//   pio device monitor --baud 115200
//
// Verbindet WLAN (secrets.h) und fragt die konfigurierten Haltestellen
// wiederkehrend ab (Zyklus = FETCH_INTERVAL_MS, Standard 45 s). Abfahrts-
// daten ändern sich nicht im Sekunden-Takt; 5-s-Abfragen sind zu aggressiv
// für die EFA-API und können Sperren/Rate-Limits auslösen.
// =====================================================================

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <vector>

#include "secrets.h"
#include "config.h"
#include "efa_client.h"

void fetchAndPrint() {
  static EfaClient client;
  std::vector<Departure> deps;
  if (client.fetchDepartures(deps)) {
    Serial.printf("== %d Abfahrten ==\n", (int)deps.size());
    for (const Departure& d : deps) {
      Serial.printf("  Linie %s -> %s (%s)\n",
                    d.line.c_str(), d.destination.c_str(),
                    d.isRealtime ? "realtime" : "fahrplan");
    }
  } else {
    Serial.printf("Fehler: %s\n", client.lastError().c_str());
  }
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("[EFA-Test] VVS-Abfahrten (zyklisch)");
  Serial.printf("Intervall: %lums\n", FETCH_INTERVAL_MS);
  Serial.printf("WLAN: %s\n", WIFI_SSID);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  int tries = 0;
  while (WiFi.status() != WL_CONNECTED && tries < 40) {
    delay(500);
    ++tries;
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WLAN-TIMEOUT");
    return;
  }
  Serial.println("WLAN verbunden. IP: " + WiFi.localIP().toString());

  fetchAndPrint();
}

void loop() {
  delay(FETCH_INTERVAL_MS);
  fetchAndPrint();
}
