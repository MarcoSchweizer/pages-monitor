# catch-it – DIY-ÖPNV-Abfahrtsmonitor (ESP32-C3 / -S3)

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

| 1,9" ST7789 Pin | Bedeutung | ESP32-C3 SuperMini | Hinweis |
| :--- | :--- | :--- | :--- |
| `GND` | Masse | `GND` | – |
| `VCC` | Stromversorgung | `3V3` | **Nur 3,3 V verwenden** |
| `SCL` / `SCK` | SPI Clock | `GPIO 4` | – |
| `SDA` / `MOSI` | SPI Daten | `GPIO 6` | – |
| `RES` / `RST` | Reset | `GPIO 10` | – |
| `DC` / `RS` | Data / Command | `GPIO 3` | – |
| `CS` | Chip Select | `GPIO 7` | – |
| `BLK` / `BL` | Hintergrundbeleuchtung | `GPIO 5` | PWM-gedimmt (~70 %) |

> **Wichtig:** Das Display und die Logikpegel des ST7789 werden mit 3,3 V
> betrieben. Nicht an 5 V anschließen. Die Hintergrundbeleuchtung kann je nach
> Modul 20–40 mA ziehen; der 3,3-V-LDO des SuperMini ist dafür ausreichend.
> Falls `BLK` direkt über GPIO 5 deutlich mehr als ~20 mA zieht, besser einen
> kleinen N-Kanal-MOSFET oder Transistor als Treiber verwenden.

Die Pins lassen sich in `include/config.h` ändern. `GPIO 8` (Onboard-LED) und
`GPIO 9` (BOOT) werden bewusst nicht verwendet.

### Bausatz-Komponenten (Ausblick)

Diese Teile gehören zum Kit, sind im Code aber **noch nicht** umgesetzt – sie
kommen mit **Level 1** (siehe AGENTS.md) ins Projekt.

| Komponente | Signal | ESP32-C3 SuperMini | Hinweis |
| :--- | :--- | :--- | :--- |
| **Taster** | `SIG` | `GPIO 0` | gegen `GND`, `INPUT_PULLUP` |
| **Piezo-Buzzer** | `PWM` | `GPIO 2` | passiv, Frequenz via `tone()` |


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
   `version.txt` in das GitLab-Paket `esp32-firmware/latest`.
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
include/kvv_client.h       EFA-API-Client
include/display_manager.h  ST7789-Rendering
include/net_manager.h      WLAN, NTP, OTA
src/main.cpp               Ablaufsteuerung
```

## Troubleshooting

| Problem | Ursache / Lösung |
| :--- | :--- |
| Display bleibt schwarz | `TFT_BRIGHTNESS`, `PIN_BLK`, 3,3-V-Versorgung prüfen. Bei 170×320-Modulen ist `TFT_OFFSET_X = 35` üblich. |
| Modul ohne CS-Pin | `PIN_CS = -1` in `include/config.h` setzen (CS ist dann fest verdrahtet). |
| Bildfehler / Flackern | `TFT_SPI_FREQ_WRITE` in `include/config.h` reduzieren (z. B. 27 MHz) und Leitungen kurz halten. |
| Farben invertiert | `TFT_INVERT` in `include/config.h` umstellen. |
| Backlight dunkel bei hoher Helligkeit | `TFT_BL_INVERT` in `include/config.h` umstellen. |
| Rot/Blau vertauscht | `TFT_RGB_ORDER` in `include/config.h` umstellen. |
| Keine Abfahrten | `stopId` prüfen; Filter (`lineFilter`, `destinationContains`) lockern. |
| „Zeit nicht synchron“ | WLAN/DNS prüfen; NTP-Server in `net_manager.cpp`. |
| OTA lädt nicht | Deploy-Token, `GITLAB_HOST`, `PROJECT_ID` und Paketpfad prüfen. |
| WLAN instabil | `WiFi.setTxPower(...)` testweise erhöhen; Antenne frei halten. |

## Sicherheit

- `.env` und `include/secrets.h` sind per `.gitignore` ausgeschlossen.
- Die TLS-Verbindungen nutzen `setInsecure()`, um kein CA-Zertifikat mitspeichern
  zu müssen. Für einen produktiven Einsatz sollte man CA-Pinning ergänzen.
- Der Deploy-Token hat nur Lesezugriff auf die Paket-Registry und sollte
  regelmäßig rotiert werden.
