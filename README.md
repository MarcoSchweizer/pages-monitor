# catch-it – DIY-ÖPNV-Abfahrtsmonitor (ESP8266 NodeMCU v1.0)

Kompakter Desktop-Abfahrtsmonitor, der Echtzeit-Abfahrten einer Haltestelle
direkt vom ÖPNV-Verbund auf einem **1,9" ST7789 SPI-Display** (170×320 px,
Querformat) anzeigt – inspiriert vom kommerziellen *catch it*.

Catch-it ist zugleich ein **persönliches Lern- und Maker-Kit** (z. B. als
Geschenk): Es läuft out-of-the-box, kann aber Schritt für Schritt per eigener
Logik, UI- und Audio-Features erweitert werden. Verbund und Haltestelle sind
**konfigurierbar** – im Prototyp läuft es mit dem **KVV** (Karlsruhe,
Durlach), als Kit-Ziel ist der **VVS** (z. B. „Sielmingen, Kantstraße“)
vorgesehen.

> Die verwendete EFA-Schnittstelle ist eine inoffizielle, öffentlich erreichbare
> Schnittstelle. Sie kann sich ohne Ankündigung ändern. Für den privaten
> Gebrauch gedacht; bitte keine unnötig hohen Abfragefrequenzen erzeugen.

## Bausatz & Lernpfad (kurz)

Der Einstieg erfolgt in drei Phasen: **Out-of-the-Box** (zusammenstecken,
einschalten – Startbildschirm + Live-Abfahrten), **Spielwiese**
(`starter`-Branch mit gestuften Quests) und **Referenz** (`solution`-Branch
als vollständige Lösung). Vom ersten Taster-Pieps bis zum „Catch-It“-Alarm,
eigenem UI und smarten Extras ist alles in klar abgegrenzten Leveln
aufgearbeitet.

> Komponenten, Level-Details und Download-/Flash-Konventionen stehen in
> **[AGENTS.md](AGENTS.md)**.

## Features

- **Live-Abfahrten (EFA API):** Abfrage mehrerer Haltestellen inklusive
  Echtzeit-Schätzung (`useRealtime=1`); Verbund via Konfiguration (aktuell KVV).
- **Richtungsfilter:** Die EFA-Schnittstelle ignoriert `direction_dm`.
  Deshalb filtert die Firmware lokal nach Linie, Ziel und optional Gleis.
- **Kompaktes Layout:** Linien-Badge, Ziel, Haltestellen-Kürzel, Echtzeit-Punkt
  und Countdown in Minuten.
- **Robuste Zeitanzeige:** UTC-Parsing ohne `mktime`-Zeitzonenfallen,
  NTP-Synchronisierung mit Retry.
- **Offline-freundlich:** Bei einem fehlgeschlagenen Abruf bleiben die letzten
  Daten sichtbar; der Status wird in der Kopfzeile angezeigt.
- **OTA:** Automatischer Firmware-Build über GitLab CI und täglicher
  Update-Check über die GitLab Generic Package Registry.
- **DevContainer:** PlatformIO CLI und OpenCode sind vorkonfiguriert.

## Hardware & Pinout

Ziel-Hardware ist der **ESP8266 NodeMCU v1.0** (ESP-12E). Er nutzt festes
HW-SPI (SCK=GPIO14, MOSI=GPIO13); CS/DC sind frei belegbar, der Display-Reset
liegt auf der Board-Reset-Leitung (`PIN_RST = -1`). Weil das ST7789 kein MISO
braucht, liegt GPIO12 (D6) real frei und wird nach `tft.init()` wieder als
GPIO freigegeben (`PIN_GPIO12_FREE`).

| 1,9" ST7789 Pin | Bedeutung | NodeMCU | GPIO | Hinweis |
| :--- | :--- | :--- | :--- | :--- |
| `GND` | Masse | `GND` | – | – |
| `VCC` | Stromversorgung | `3V3` | – | **Nur 3,3 V verwenden** |
| `SCL` / `SCK` | SPI Clock | `D5` | `14` | HW-SPI, fest |
| `SDA` / `MOSI` | SPI Daten | `D7` | `13` | HW-SPI, fest |
| `CS` | Chip Select | `D8` | `15` | – |
| `DC` / `RS` | Data / Command | `D1` | `5` | Display-Pin: nebeneinander zu D0/BL |
| `RES` / `RST` | Reset | `RST` | – | `PIN_RST = -1` (Board-Reset, s.u.) |
| `BLK` / `BL` | Hintergrundbeleuchtung | `D0` | `16` | Software-Dimming/Aus möglich |

> **Display-Reset (RES):** Liegt am **Hardware-`RST`**-Pin, nicht an einem
> GPIO (`PIN_RST = -1`). Der Reset passiert ohnehin einmal beim Boot – ein
> eigener GPIO hätte keinen Spielwert.
>
> **Backlight (BL):** bleibt auf **GPIO16 (D0)**. Nur so sind Software-Dimmen
> und Ausschalten möglich (Level 3 Nachtmodus, Level 4 Energiesparen). BL nicht
> an 3V3 legen, sonst entfallen beide Levels. GPIO16 unterstützt keine
> Interrupts – für die Backlight unerheblich.

> **Wichtig:** Das Display und die Logikpegel des ST7789 werden mit 3,3 V
> betrieben, nicht mit 5 V. Die Hintergrundbeleuchtung kann je nach Modul
> 20–40 mA ziehen — falls `BLK` direkt mehr als ~12 mA braucht (etwa bei Modulen
> ohne Transistor), einen kleinen N-Kanal-MOSFET/Transistor als Treiber verwenden.

Die Pins lassen sich in `include/config.h` ändern. Boot-kritische Pins werden
nicht verwendet (`GPIO0`, `GPIO2`, `GPIO15` sind für Taster/Buzzer/CS reserviert
bzw. speziell).

### Bausatz-Komponenten (Ausblick)

Diese Teile gehören zum Kit, sind im Code aber **noch nicht** umgesetzt – sie
kommen sukzessive mit den Lernpfad-Levels (siehe AGENTS.md) ins Projekt.

| Komponente | Signal | NodeMCU | GPIO | Level | Hinweis |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Taster** | `SIG` | `D3` | `0` | 1 | gegen `GND`, `INPUT_PULLUP`, interruptfähig |
| **Piezo-Buzzer** | `PWM` | `D2` | `4` | 1 | passiv, Frequenz via `tone()`; unkritisch |
| **LDR** (Lichtsensor) | analog | `A0` | `A0` | 3 | nur 0–1,0 V messbar → Teiler auf ~1 V Peak |

> **A0 – LDR-Hinweis:** A0 ist der **einzige analoge Input** des ESP8266 und
> misst nur **0–1,0 V** (nicht 3,3 V). Der LDR-Spannungsteiler muss den Peak
> auf **~1 V** begrenzen, sonst ist ab ~1 V nur noch „voll" messbar.

### Freie GPIOs für zukünftige Erweiterungen

Nach Display + Taster/Buzzer bleiben folgende Pins frei & nutzbar:

| Pin | GPIO | Geeignet für | Hinweis |
| :--- | :--- | :--- | :--- |
| `A0` | `A0` | **LDR** (analog) | einziger Analog-Input, 0–1 V |
| `D6` | `12` | **digitaler Sensor** 2. Eingang | HW-MISO; wird nach `tft.init()` freigegeben |
| `D4` | `2` | **digitaler Output** 2 (LED) | Onboard-LED; nicht für Buzzer (blinkt mit) |
| `D9`/`D10` | `1`/`3` | nur Notfall | seriell TX/RX, nicht belegen |

> Jeder GPIO des ESP8266 (außer `GPIO16`) ist interruptfähig via
> `attachInterrupt()` – es gibt keine separaten Interrupt-Pins.
> `GPIO0` (Taster), `GPIO4` (Buzzer) und `GPIO5` (Display-DC) bleiben fest
> belegt. Der Buzzer liegt auf `GPIO4/D2` statt `GPIO2`, damit die Onboard-LED
> an `GPIO2` nicht mitblinkt.

### Spannungsversorgung

Im normalen Betrieb (im Gehäuse) läuft das Kit über eine **externe USB-C-Buchse**
(gehäusegebohrt) an `VIN`/`GND`. Die NodeMCU v1.0 hat eine Schottky-Diode
zwischen Micro-USB-VBUS und `VIN` — dadurch können externe Buchse und Micro-USB
parallel genutzt werden, ohne sich gegenseitig zu stören.

| Gehäuse-Komponente | Anschluss | Hinweis |
| :--- | :--- | :--- |
| USB-C-Buchse `VBUS` (5 V) | NodeMCU `VIN` | – |
| USB-C-Buchse `GND` | NodeMCU `GND` | – |
| Micro-USB | NodeMCU `USB` | nur Flashen/Seriell, frei zugänglich |

> **USB-C-Breakout-Tipp:** Für zuverlässige Stromversorgung per **USB-C auf
> USB-C** braucht das Breakout **5,1-kΩ-Widerstände auf CC1/CC2** (Downstream-
> Erkennung). Ohne diese liefern viele USB-C-Ladegeräte keinen Strom. Ein
> Breakout **mit** diesen Widerständen liefert dann auch Daten (leider nicht
> für Seriell, da der PC die eigene CDC-Schnittstelle des ESP8266 nicht kennt —
> dafür bleibt der Micro-USB). Alternativ eignet sich eine **USB-C-auf-Micro-USB
> Verlängerung** im Gehäuse: sie liefert Strom **und** Seriell/Flashen über
> dieselbe Buchse.

### Verdrahtung

```
 USB-C-Breakout (5,1 kΩ auf CC1/CC2)
 ┌──────────┐
 │ VBUS 5V  ├─────► NodeMCU VIN
 │ GND      ├─────► NodeMCU GND
 └──────────┘

 NodeMCU v1.0                     ST7789 1,9" 170×320
 ┌───────────┐                    ┌──────────┐
 │ 3V3       ├───────────────────►│ VCC      │
 │ GND       ├───────────────────►│ GND      │
 │ D5 GPIO14 ├───────────────────►│ SCL/SCK  │
 │ D7 GPIO13 ├───────────────────►│ SDA/MOSI │
 │ D8 GPIO15 ├───────────────────►│ CS       │
 │ D1 GPIO5  ├───────────────────►│ DC       │   <- Display: D0+D1 nebenan
 │ RST       ├───────────────────►│ RES      │
 │ D0 GPIO16 ├───────────────────►│ BLK      │
 │           │                    └──────────┘
 │ D2 GPIO4  ├──[100Ω]──┤+ Piezo -├┐  Buzzer
 │ D3 GPIO0  ├────────o/ o────────┤  Taster  <- Peripherie: D2+D3 nebenan
 │ GND       ├────────────────────┘
 └───────────┘
```

> **Boot-Verhalten:** `GPIO0` und `GPIO15` sind boot-kritisch. Der Taster
> (`GPIO0`) muss beim Einschalten HIGH sein (Pull-up); beim Flashen nicht den
> Taster gedrückt halten, sonst startet das Board im Flash-Modus. `GPIO15` hat
> einen Pull-down — beim Boot ist CS idle HIGH über den 3,3-V-Pull-up des
> Displays. Der Buzzer liegt auf dem unkritischen `GPIO4` (D2); `GPIO2` (D4)
> bleibt frei und steuert nur noch die Onboard-LED.

### SPI-Leitungslänge

SPI ist für kurze Leiterbahnen gedacht, nicht für Kabel. Mit ungeschirmten
Jumper-Leitungen gilt:

| Länge | Empfohlener Takt | Hinweis |
| :--- | :--- | :--- |
| **≤ 10 cm** | `TFT_SPI_FREQ_WRITE` (20 MHz) | **empfohlen** (im Gehäuse) |
| 10–20 cm | ~20 MHz | meist ok |
| 20–30 cm | ~10 MHz | Takt im `config.h` senken |
| > 30 cm | – | unzuverlässig |

Falls Pixel-Müll oder Flackern auftritt: SCK/MOSI-Serienwiderstand (33–100 Ω)
am ESP-Ende einfügen, `GND` parallel neben SCK führen, Leitungen von der
WiFi-Antenne (ESP-12E) fernhalten, `TFT_SPI_FREQ_WRITE` stufenweise senken.


## Konfiguration

Alle wesentlichen Einstellungen stehen in `include/config.h`.

```cpp
const StationConfig STATIONS[] = {
  { "7000016", "FS", "1", "Heide",     "" }, // Durlach Friedrichschule
  { "7004499", "GS", "2", "Knielingen", "" }, // Durlach Gritznerstraße
};
```

| Feld | Bedeutung |
| :--- | :--- |
| `stopId` | KVV-Haltestellen-ID, z. B. `7000016` |
| `shortCode` | Kürzel auf dem Display, z. B. `FS` |
| `lineFilter` | optional: `"1"`, `"S5"`, `"S*"` oder `""` für alle |
| `destinationContains` | optional: Teilstring des Ziels, z. B. `"Heide"` |
| `platformFilter` | optional: `"Gleis 1"` oder `""` für alle |

### Haltestellen-ID ermitteln

Die KVV-EFA-API liefert die IDs über den Stopfinder:

```bash
curl -s 'https://projekte.kvv-efa.de/sl3-alone/XML_STOPFINDER_REQUEST?outputFormat=rapidJSON&type_sf=any&name_sf=Durlach%20Friedrichschule' \
  | python3 -m json.tool | grep -E '"id"|"name"|stopId'
```

Für die Beispielkonfiguration:

| Haltestelle | EFA-ID | KVV-ID (`stopId`) |
| :--- | :--- | :--- |
| Durlach Friedrichschule | `de:08212:16` | `7000016` |
| Durlach Gritznerstraße | `de:08212:4499` | `7004499` |
| Durlach Untermühlstraße | `de:08212:10` | `7000010` |

### Richtung ermitteln

Die EFA-Schnittstelle ignoriert den Parameter `direction_dm`. Um die richtige
Richtung zu finden, kann man eine Verbindung zwischen Quell- und Zielhaltestelle
abfragen:

```bash
DATE=$(date +%Y%m%d)
TIME=$(date +%H%M)
curl -s "https://projekte.kvv-efa.de/efa/XML_TRIP_REQUEST2?outputFormat=rapidJSON&type_origin=stop&name_origin=7000016&type_destination=stop&name_destination=7000010&itdDate=$DATE&itdTime=$TIME&calcNumberOfTrips=2" \
  | python3 -m json.tool | grep -E '"number"|"name"'
```

Für die Beispielkonfiguration ergibt sich:

- Friedrichschule → Untermühlstraße: **Linie 1 Richtung Heide**
- Gritznerstraße → Untermühlstraße: **Linie 2 Richtung Knielingen**

Deshalb stehen in der Konfiguration `lineFilter = "1"` / `"2"` und
`destinationContains = "Heide"` / `"Knielingen"`.

### Anzeige

- `MAX_DEPARTURES`: sichtbare Zeilen (Standard 5)
- `FETCH_LIMIT`: abgefragte Abfahrten pro Haltestelle (Standard 40)
- `MAX_MINUTES_AHEAD`: Ausblenden nach 90 Minuten
- `TFT_BRIGHTNESS`: Helligkeit 0–255 (Standard 180)
- `FETCH_INTERVAL_MS`: normales Aktualisierungsintervall (45 s)
- `FETCH_RETRY_MS`: Retry nach Fehler (30 s)

## Build & Flash

### PlatformIO CLI

```bash
# Einmalig: secrets.h anlegen (siehe unten)
cp include/secrets.example.h include/secrets.h
$EDITOR include/secrets.h

pio run
pio run -t upload
pio device monitor
```

### VS Code / DevContainer

Der DevContainer installiert PlatformIO und OpenCode. Nach dem Öffnen:

```bash
cp .env.example .env                          # für OpenCode / KIT KI-Toolbox
cp include/secrets.example.h include/secrets.h # für WLAN / OTA
$EDITOR include/secrets.h
pio run -t upload
```

### `include/secrets.h`

Diese Datei ist **nicht** im Repository und wird für den Build benötigt:

```cpp
#pragma once

#define WIFI_SSID     "dein-wlan"
#define WIFI_PASSWORD "dein-passwort"

#define GITLAB_HOST   "gitlab.kit.edu"
#define PROJECT_ID    "203879"
#define DEPLOY_USER   "gitlab+deploy-token-XXXX"
#define DEPLOY_TOKEN  "gldt-..."
```

In der GitLab CI wird `include/secrets.h` aus den CI/CD-Variablen
`WIFI_SSID`, `WIFI_PASSWORD`, `DEPLOY_USER` und `DEPLOY_TOKEN` erzeugt.

## OTA-Update

1. `FIRMWARE_VERSION` in `include/config.h` erhöhen (z. B. `1.1.0` → `1.1.1`).
2. Auf `main` pushen. Die CI baut `firmware.bin` und lädt sie zusammen mit
   `version.txt` in das GitLab-Paket `esp8266-firmware/latest`.
3. Das Gerät prüft 60 Sekunden nach dem Boot und danach alle 24 Stunden, ob
   eine neuere Version vorliegt.

Die Version wird als Semver verglichen; ein Downgrade findet nicht statt.
Für das Überschreiben des `latest`-Pakets setzt die CI den Header
`Deduplicate: false`.

> Die Partitionstabelle (`min_spiffs.csv`) wird per OTA **nicht** geändert.
> Nach dem Wechsel von `default.csv` auf `min_spiffs.csv` das Gerät einmalig
> per USB flashen.

## Projektstruktur

```
include/config.h           Pins, Haltestellen, Intervalle, Version
include/efa_client.h       EFA-API-Client
include/display_manager.h  ST7789-Rendering
include/net_manager.h      WLAN, NTP, OTA
src/main.cpp               Ablaufsteuerung
```

## Troubleshooting

| Problem | Ursache / Lösung |
| :--- | :--- |
| Display bleibt schwarz | `PIN_BL`, 3,3-V-Versorgung, Boot-Verhalten prüfen. Bei 170×320-Modulen ist `TFT_OFFSET_X = 35` üblich. |
| Modul ohne CS-Pin | `PIN_CS = -1` in `include/config.h` setzen (CS ist dann fest verdrahtet). |
| Bildfehler / Flackern | `TFT_SPI_FREQ_WRITE` in `include/config.h` reduzieren (z. B. 10 MHz) und Leitungen kurz halten (siehe Leitungslänge). |
| Farben invertiert | `TFT_INVERT` in `include/config.h` umstellen. |
| Backlight dunkel bei hoher Helligkeit | `TFT_BL_INVERT` in `include/config.h` umstellen. |
| Rot/Blau vertauscht | `TFT_RGB_ORDER` in `include/config.h` umstellen. |
| Keine Abfahrten | `stopId` prüfen; Filter (`lineFilter`, `destinationContains`) lockern. |
| „Zeit nicht synchron“ | WLAN/DNS prüfen; NTP-Server in `net_manager.cpp`. |
| OTA lädt nicht | Deploy-Token, `GITLAB_HOST`, `PROJECT_ID` und Paketpfad (`esp8266-firmware`) prüfen. |
| WLAN instabil | `WiFi.setTxPower(...)` testweise erhöhen; Antenne frei halten. |

## Sicherheit

- `.env` und `include/secrets.h` sind per `.gitignore` ausgeschlossen.
- Die TLS-Verbindungen nutzen `setInsecure()`, um kein CA-Zertifikat mitspeichern
  zu müssen. Für einen produktiven Einsatz sollte man CA-Pinning ergänzen.
- Der Deploy-Token hat nur Lesezugriff auf die Paket-Registry und sollte
  regelmäßig rotiert werden.
