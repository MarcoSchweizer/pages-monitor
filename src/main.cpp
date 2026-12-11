// =====================================================================
// catch-it – Produktiv-Firmware (Display + EFA (VVS) + Taster/Buzzer + OTA)
// ---------------------------------------------------------------------
//   pio run -e firmware                    (main-Kanal)
//   pio run -e firmware_dev                (dev-Kanal)
//   pio run -t upload
//   pio device monitor --baud 115200
//
// Alle Komponenten in einem Programm:
//  - ST7789-Display: Live-Abfahrten aus der EFA-API (config.h, VVS)
//  - Taster (GPIO0): kurzer Druck -> Pieps + sofortige Abfrage;
//    halten (>1 s) -> aufsteigende Tonfolge
//  - Buzzer (GPIO4): Start-Pieps + Tastenfeedback
//  - OTA (GitLab Registry): erster Check nach OTA_INITIAL_DELAY_MS,
//    danach alle OTA_RETRY_MS; Update-Reboot läuft ins selbe Programm.
//
// EFA- und OTA-Verkehr laufen bewusst nie gleichzeitig (beide nutzen
// TLS-Puffer; der ESP8266 hat nur ~40 KB Heap). Die Loop ist im
// Übrigen nicht-blockierend; nur Abfrage/Update blockieren kurz.
// =====================================================================

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <time.h>
#include <vector>

#include "secrets.h"
#include "config.h"
#include "display_manager.h"
#include "efa_client.h"
#include "ota_manager.h"

DisplayManager display;
EfaClient      efa;
OtaManager     ota;

namespace {

constexpr int DEBOUNCE_MS = 40;
constexpr int HOLD_MS     = 1000;

// lastDeps bleibt stehen, damit die const char*-Zeiger in items
// gültig bleiben (DepartureItem besitzt keine Strings).
std::vector<Departure> lastDeps;
DepartureItem          items[MAX_DEPARTURES];
uint8_t                itemCount = 0;

unsigned long lastFetch    = 0;
unsigned long lastOtaCheck = 0;
bool          otaPending   = true; // erster Check noch offen

// Taster-Zustand (Entprellung + kurzer Druck / Halten)
bool     lastState = HIGH;
bool     pressed   = false;
bool     longHold  = false;
uint32_t pressTime = 0;

void beep(int freq, int ms) {
  tone(PIN_BUZZER, freq);
  delay(ms);
  noTone(PIN_BUZZER);
}

void renderStatus(const char* title, const char* sub) {
  display.clear();
  display.drawString("catch-it", 8, 100, 3, COL_CYAN);
  display.drawString(title, 8, 150, 2, COL_WHITE);
  display.drawString(sub, 8, 180, 2, COL_YELLOW);
}

bool isSbahn(const String& line) {
  return line.length() > 0 && (line[0] == 'S' || line[0] == 's');
}

void fetchAndRender() {
  renderStatus("Abfahrten ...", "EFA-Abfrage");
  Serial.printf("[MIXED] EFA-Abfrage (Heap=%u)\n", ESP.getFreeHeap());

  if (!efa.fetchDepartures(lastDeps)) {
    renderStatus("Keine Abfahrten", efa.lastError().c_str());
    Serial.printf("[MIXED] EFA-Fehler: %s\n", efa.lastError().c_str());
    return;
  }

  time_t now = 0;
  time(&now);

  itemCount = 0;
  for (size_t i = 0;
       i < lastDeps.size() && itemCount < MAX_DEPARTURES; ++i) {
    const Departure& d = lastDeps[i];
    items[itemCount] = DepartureItem{
        d.line.c_str(),
        d.destination.c_str(),
        static_cast<int>((d.departureEpoch - now) / 60),
        d.isRealtime,
        isSbahn(d.line)};
    ++itemCount;
  }

  display.renderBoard(items, itemCount);
  Serial.printf("[MIXED] %d Abfahrten angezeigt\n", itemCount);
}

void pollButton() {
  bool raw = digitalRead(PIN_BUTTON);

  if (raw != lastState) {
    delay(DEBOUNCE_MS);
    raw = digitalRead(PIN_BUTTON);
    if (raw != lastState) {
      lastState = raw;
      if (raw == LOW && !pressed) {
        pressed   = true;
        pressTime = millis();
        longHold  = false;
        beep(880, 120);
        Serial.println(F("[Tap] Pieps + sofortige Abfrage"));
      }
    }
  }

  if (pressed && raw == HIGH) {
    pressed = false;
    beep(longHold ? 330 : 440, longHold ? 300 : 120);
    if (!longHold) fetchAndRender(); // Tap = manuelle Aktualisierung
  }

  if (pressed && !longHold && (millis() - pressTime) > HOLD_MS) {
    longHold = true;
    beep(440, 80);
    beep(880, 80);
    beep(1320, 120);
    Serial.println(F("[Hold] aufsteigende Tonfolge"));
  }
}

void maybeOtaCheck() {
  const unsigned long now = millis();

  if (otaPending) {
    if (now < OTA_INITIAL_DELAY_MS) return;
    otaPending   = false;
    lastOtaCheck = now;
  } else if (now - lastOtaCheck < OTA_RETRY_MS) {
    return;
  } else {
    lastOtaCheck = now;
  }

  Serial.printf("[MIXED] OTA-Check (Heap=%u)\n", ESP.getFreeHeap());
  ota.checkAndApply(); // bei Erfolg rebootet das Board
}

} // namespace

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println();
  Serial.printf("[MIXED] catch-it %s (alle Komponenten)\n", FIRMWARE_VERSION);

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  display.init();
  renderStatus("Start ...", FIRMWARE_VERSION);
  beep(600, 200); // Start-Pieps

  if (!ota.connectWifi()) {
    renderStatus("Kein WLAN", ota.lastError().c_str());
    Serial.printf("[MIXED] %s\n", ota.lastError().c_str());
    return;
  }

  // NTP: die EFA-Client-Logik braucht eine gültige Systemzeit (Epoch).
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  renderStatus("Zeit sync ...", "NTP");
  const unsigned long start = millis();
  while (time(nullptr) < 1700000000 && (millis() - start) < 10000) {
    delay(250);
  }
  Serial.println(time(nullptr) > 1700000000 ? "[MIXED] Zeit synchron"
                                            : "[MIXED] NTP-Timeout (Retry im Loop)");

  fetchAndRender();
  lastFetch = millis();
}

void loop() {
  const unsigned long now = millis();

  pollButton();

  if (now - lastFetch >= FETCH_INTERVAL_MS) {
    lastFetch = now;
    fetchAndRender();
  }

  maybeOtaCheck();
}
