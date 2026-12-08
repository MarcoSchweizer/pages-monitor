#include <Arduino.h>
#include <algorithm>
#include <time.h>
#include <vector>

#include "config.h"
#include "display_manager.h"
#include "efa_client.h"
#include "net_manager.h"

#if defined(COMPONENT_HW) && COMPONENT_HW
#include "button.h"
#include "buzzer.h"
#endif

DisplayManager display;
NetManager network;
EfaClient efa;
std::vector<Departure> departures;

#if defined(COMPONENT_HW) && COMPONENT_HW
Button button;
Buzzer buzzer;
#endif

unsigned long lastFetchTime = 0;
unsigned long lastRenderTime = 0;
bool lastFetchOk = true;
bool lastFetchPartialError = false;
bool firstRender = true;

// Zeigt Statusmeldungen an, sofern die Display-Komponente aktiv ist.
void showStatus(const char* title, const char* subtitle) {
#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY
  display.showStatus(String(title), String(subtitle));
#else
  (void)title;
  (void)subtitle;
#endif
}

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println();
  Serial.println("catch-it Abfahrtsmonitor startet...");

#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY
  display.init();
#endif
#if defined(COMPONENT_HW) && COMPONENT_HW
  button.init();
  buzzer.init();
#endif

  network.begin(showStatus);

#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY
  if (network.isTimeSynced()) {
    showStatus("catch-it", "Lade Abfahrten...");
  }
#endif
}

void loop() {
  network.loop(showStatus);

  // ---- Komponente: Button & Buzzer (Level-1-Logik) ----
#if defined(COMPONENT_HW) && COMPONENT_HW
  if (button.pressed()) {
    Serial.println("Taster gedrückt");
    buzzer.some();
  }
#endif

  // ---- Komponente: Abfahrts-API ----
#if defined(COMPONENT_API) && COMPONENT_API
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
    if (efa.fetchDepartures(freshDepartures)) {
      departures.swap(freshDepartures);
      lastFetchOk = true;
      lastFetchPartialError = efa.lastError().length() > 0;
      if (lastFetchPartialError) {
        Serial.printf("Teilweise fehlgeschlagen: %s\n", efa.lastError().c_str());
      }
    } else {
      lastFetchOk = false;
      lastFetchPartialError = true;
      Serial.printf("Abfrage fehlgeschlagen: %s\n", efa.lastError().c_str());
    }
  }

#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY
  if (firstRender || fetched || ((now - lastRenderTime) >= RENDER_INTERVAL_MS)) {
    lastRenderTime = now;
    firstRender = false;

    // Bereits abgefahrene Einträge entfernen.
    time_t currentTime = 0;
    time(&currentTime);
    departures.erase(
        std::remove_if(departures.begin(), departures.end(),
                       [currentTime](const Departure& d) {
                         return d.departureEpoch < (currentTime - 30);
                       }),
        departures.end());

    const bool stale =
        !network.isConnected() || (lastFetchTime == 0) || !lastFetchOk ||
        lastFetchPartialError ||
        ((millis() - lastFetchTime) > (FETCH_INTERVAL_MS * 2));

    display.renderDepartures(departures, network.isConnected(), stale);
  }
#endif // COMPONENT_DISPLAY

#else
  // (API inaktiv) – nichts weiter
  delay(50);
#endif // COMPONENT_API

  delay(10);
}
