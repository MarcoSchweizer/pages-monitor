# AGENTS.md

Projekt-Konventionen und Lernpfad für **catch-it**, einen DIY-ÖPNV-Abfahrtsmonitor.

## Projektidee (kurz)

Catch-it ist ein eigenes **Lern- und Maker-Kit** (Geschenk): aus den beim
kommerziellen *catch it* inspirierten Bausteinen baut der Besitzer einen
Desktop-Abfahrtsmonitor für eine Haltestelle. Es läuft out-of-the-box, kann aber
Schritt für Schritt per eigener Logik, UI- und Audio-Features erweitert werden.

Trägerplatine ist ein **ESP8266 NodeMCU v1.0** (ESP-12E). Verbund und
Haltestelle sind **konfigurierbar** (`include/config.h`), so dass derselbe
Code mit jedem EFA-Verbund läuft. Der Prototyp läuft bereits auf dem
Kit-Ziel-Verbund **VVS** (Stuttgart-Fils), z. B. „Sielmingen, Kantstraße“.

## Arbeitsregeln für opencode-Agenten

- **Änderungen minimal halten.** Nicht benötigte Dateien nicht umschreiben.
- **Sauberer, wartbarer Code**: keine Kommentarflut, bestehende Stil-Konvention
  des Projekts beibehalten (siehe `src/`, `include/`).
- **Begründe Schritte.** Insbesondere wenn mehrere Optionen existieren, kurz
  erläutern, warum die gewählte Lösung gewählt wurde.
- **Niemals `include/secrets.h` oder `.env` committen.** Diese enthalten reale
  Zugangsdaten (WLAN, CI-/OTA-Zugangsdaten) und sind per `.gitignore` geschützt.
  Werte nur über die Vorlage `include/secrets.example.h` anlegen.
- **Ziel-Hardware ist der ESP8266 NodeMCU v1.0.** Nicht mit dem früher
  dokumentierten ESP32-C3/S3 vermischen; die Firmware ist ein reiner
  ESP8266-Port (siehe `platformio.ini`).
- **Verbund wird über Konfiguration abgebildet**, nicht über fest verdrahtete
  Haltestellen im Code. KVV-Referenz siehe `include/config.h` — hier sind die
  Haltestellen/Linien/Richtungen als Daten hinterlegt (nicht hart gecodet).
- **Tutorial/Kit läuft über GitHub.** Anleitung (`tutorial.md`, `docs/pages`)
  und Kit-Workflow gehen von GitHub aus: eigenes Repo, Pull Requests,
  GitHub Actions + GitHub Releases für OTA. Der laufende Prototyp ist noch auf
  dem KIT-GitLab beheimatet (`.gitlab-ci.yml`, `GITLAB_HOST`/`PROJECT_ID` im
  Code) - beim Kit-Release auf `.github/workflows/` + Releases portieren.

### Build / Flash / Monitor

PlatformIO CLI im DevContainer:

```bash
cp include/secrets.example.h include/secrets.h   # einmalig, Werte eintragen
pio run                                          # Standard (ESP8266)
pio run -t upload                                # über Micro-USB
pio device monitor --baud 115200
```

Wichtig am NodeMCU v1.0:
- Der Button hängt an `GPIO0` (bootet in den Flash-Modus, wenn er beim
  Einschalten gehalten wird). Zum Flashen ggf. den Taster loslassen bzw. den
  FLASH-Taster des Boards nutzen (der schaltet `GPIO0` parallel).
- Der piezoelektrische Buzzer hängt an `GPIO2`, das beim Boot HIGH sein muss.
  Ein passiver Piezo kann das nicht auf LOW ziehen, ist also unkritisch.

Hinweis zur Spannungsversorgung: Im normalen Betrieb (also im Gehäuse) läuft das
Kit über eine **externe USB-C-Buchse** an `VIN`/`GND` — siehe README „Hardware &
Pinout“. Der Micro-USB ist nur zum Flashen/Seriell gedacht und bleibt frei
zugänglich (beide Versorgungen stören sich dank der Schottky-Diode auf dem Board
nicht).

### Fehlerbilder, die schon gelöst wurden (nicht erneut einführen)

- `IncompleteInput` / „Leere Antwort“ bei großen HTTP-Antworten:
  `WiFiClientSecure` + `getString()`/`getStream()` brechen auf dem ESP8266 ab
  (kein chunked body über TLS). Lösung: `writeToStream()` über einen eigenen
  `StringSink`-Stream (siehe `efa_client.cpp`) und `FETCH_LIMIT` klein halten —
  das ESP8266 hat nur ~40 KB nutzbaren SRAM, Antworten unter ~30 KB halten.
- `LoadProhibited`-Panic bei `Serial.printf`: `int64_t` nie mit `%ld` ausgeben
  (ABI-Inkompatibilität). `%lld` mit `(long long)` cast verwenden.
- Namenskonflikt `NetworkManager` mit der Arduino-Core-Library des ESP8266-Cores
  → die eigene Klasse heißt `NetManager`. Diese Konvention beibehalten.
- Festes HW-SPI: SCK=GPIO14, MOSI=GPIO13. Es gibt **kein** `Ligh_PWM` und kein
  `spi_host` wie beim ESP32 — die Backlight-Steuerung läuft über einen eigenen
  GPIO (`PIN_BL`).
- **GPIO12 (D6) ist frei:** Das ST7789 braucht kein MISO. GPIO12 wird nach
  `tft.init()` wieder freigegeben (`PIN_GPIO12_FREE`) und bleibt als normaler
  GPIO nutzbar. **Nicht** DC darauf legen (DC liegt auf D0/GPIO16).

## Lernpfad (Quests) - Roadmap für das Kit

Der Bausatz ist in drei Phasen gegliedert. Ziel: Komplexität schrittweise,
ohne Protokoll-/Hardware-Hürden.

1. **Out-of-the-Box:** Zusammenstecken, einschalten - Startbildschirm + Live-
   Abfahrten erscheinen. Kein Programmier-Zwang.
2. **Spielwiese (`starter`-Branch):** Eine übersichtlich gehaltene `main.cpp`
   mit klaren Schnittstellen (`*Client`/Netz, Display) und gestuften Quests.
3. **Referenz (`solution`-Branch):** Vollständig ausprogrammierte Version zum
   Vergleich oder als Endprodukt.

### Quests (Level 1-4)

- **Level 1 - Hello Hardware:** Taster per `digitalRead` auslesen; beim Drücken
  einen Bestätigungston auf dem Buzzer ausgeben.
- **Level 2 - „Catch-It“-Alarm:** Eine Abfahrt per Tastendruck auswählen. Wenn
  die verbleibende Zeit (inkl. Echtzeit-Verspätung) unter die persönliche
  Laufzeit fällt (z. B. ≤ 4 min), akustisch alarmieren.
- **Level 3 - Eigenes UI:** Verspätungs-Hervorhebung (+3 min orange/rot),
  Fortschrittsbalken für den Countdown, automatisches Dimmen (Nachtmodus).
- **Level 4 - Smarte Extras:** Richtungsfilter (Doppelklick), kleine Start-
  melodie auf dem Buzzer, Energiesparmodus per Tastendruck.

**Stand im Referenz-Code (`dev`):** Level 1 und 3 umgesetzt (LDR-Dimming,
Verspätungsfarbe orange/rot ab +3/+5 min), Level 2 halb (Alarm mit
Vorlauffenster + Snooze läuft automatisch, keine Abfahrt-Auswahl per Taster),
Level 4 teilweise (Start-Melodie ja, Richtungsfilter/Spar-Trigger nein).
Darüber hinaus: UI mit fünf Seiten, persistierte Einstellungen (Helligkeit,
Lautstärke, Alarmvorlauf, Standby), Firmware-Info, Light-Sleep-Standby —
Details in `docs/architecture/architecture-current.md`.

## Hardware (Bausatz-Komponenten)

- **MCU:** ESP8266 NodeMCU v1.0 (ESP-12E); Versorgung über externe USB-C-Buchse
  an `VIN`/`GND` (gehäusegebohrt), Micro-USB nur zum Flashen.
- **Display:** 1,9" IPS-TFT (ST7789, 170×320, SPI); RES am HW-RST
  (`PIN_RST = -1`), BL auf GPIO5 (`PIN_BL`, PWM-fähig).
- **Interaktion:** taktiler Taster (`GPIO0`, gegen `GND`, `INPUT_PULLUP`)
- **Feedback:** passiver Piezo-Buzzer (`GPIO4`, PWM via `startWaveform`, Duty =
  Lautstärke) — auf GPIO4 statt GPIO2, damit die Onboard-LED an GPIO2 nicht
  mitblinkt.
- **Sensor (Level 3):** LDR an `A0` — einziger Analog-Input, misst nur
  0-1,0 V (Spannungsteiler auf ~1 V Peak auslegen).
- **Gehäuse:** 3D-Druck mit Aussparungen für Display, Taster, Schall und USB-C

Taster, Buzzer, LDR, Display und Netz sind im Referenz-Code vollständig
umgesetzt (Gesten-FSM, Alarmkette, 5-seitige UI, persistierte Einstellungen,
Standby) — siehe `docs/gui.md` und
`docs/architecture/architecture-current.md`.

### Pin-Entscheidungen (HW-Plan, Stand)

- **Display-RES am HW-RST** (`PIN_RST = -1`): Reset passiert nur beim Boot,
  ein GPIO böte keinen Spielwert.
- **Layout:** Display-Pins `D0`(DC)+`D1`(BL) nebeneinander, Peripherie-Pins
  `D2`(Buzzer)+`D3`(Taster) nebeneinander — keine Kreuzung.
- **BL auf GPIO5/D1** (PWM-fähig → echtes Dimmen per `analogWrite`, Level 3/4);
  **nicht** an 3V3. DC liegt dafür auf GPIO16/D0 — dort genügt digitales
  Schalten (GPIO16 kann ohnehin kein PWM).
- Alle GPIOs außer GPIO16 sind interruptfähig (`attachInterrupt`) — es gibt keine
  separaten Interrupt-Pins.
- Freie Pins für Erweiterungen: `A0` (LDR), `GPIO12/D6` und `GPIO2/D4` (digital).
  `TX(1)`/`RX(3)` nur als Notfall, seriell belegt. Fest belegt: `GPIO0` (Taster),
  `GPIO4` (Buzzer), `GPIO5` (Display-BL); DC liegt auf `GPIO16/D0`.

## Code-Konventionen

Gilt für die Firmware und alle Tutorial-Code-Blöcke (die Kit-Lösung soll
wörtlich dem Tutorial folgen):

- **Dateien:** snake_case; ein Modul = `include/<modul>.h` +
  `src/<modul>.cpp` (z. B. `gpio`, `audio`, `net_manager`). Eigene Header
  mit `#include "gpio.h"` einbinden, System-Header mit spitzen Klammern.
- **Freie Funktionen (frühe Module):** `<modul><Verb>[Objekt]()` in
  camelCase - `gpioInit()`, `gpioReadButton()`, `audioPlayTone()`. Das Verb
  sagt, was passiert (Init/Read/Set/Play).
- **Klassen:** PascalCase mit Rollen-Suffix (`DisplayManager`,
  `NetManager`, `EfaClient`, `OtaManager`); Methoden camelCase
  (`checkAndApply()`); Member mit führendem Unterstrich (`_lastError`).
- **Konstanten:** SCREAMING_SNAKE als `constexpr` (kein `#define`); Pins als
  `PIN_<FUNKTION>` mit GPIO-Nummer (`-1` = nicht beschaltet); Einheit als
  Suffix (`OTA_CHECK_INTERVAL_MS`); Display-Panel `TFT_*`. Keine Magic
  Numbers - Hardware-Bezug gehört in `include/config.h`.
- **ISR:** `on<Ereignis>()`, so kurz wie möglich (nur `volatile`-Flag
  setzen), Attribut `IRAM_ATTR` (nicht das veraltete `ICACHE_RAM_ATTR`).
- **Sprache:** Bezeichner englisch, Kommentare deutsch.

## Architektur-Hinweis

Der EFA-API-Client heißt aktuell `efa_client.*` (verallgemeinert, nicht an einen
Verbund gebunden). Für die universelle Nutzung (VVS + KVV) bleiben
Haltestellen/Linien/Filter über `config.h` (Template-Daten) konfigurierbar.

Ein Modul = `include/<modul>.h` + `src/<modul>.cpp`: boot_check,
display_manager/display_figures, gpio, audio, settings, net_manager,
efa_client, ota_manager, ui_controller, sleep_manager; `main.cpp` enthält nur
den Zustandsautomaten. Aktueller Schnitt:
`docs/architecture/architecture-current.md` (Architektur & Entscheidungen)
und `docs/gui.md` (Bediensprache/Gesten).
