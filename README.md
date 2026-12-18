# catch-it - DIY-ÖPNV-Abfahrtsmonitor (ESP8266 NodeMCU v1.0)

DIY-Projekt für einen kompakten Desktop-Abfahrtsmonitor mit einem
**1,9" ST7789 SPI-Display** (170×320 px, Querformat), inspiriert vom
kommerziellen *catch it*. Der aktuelle Standard-Build zeigt Demo-Abfahrten;
Live-Abfragen sind in der kombinierten Test-Firmware enthalten.

Catch-it ist zugleich ein **persönliches Lern- und Maker-Kit** (z. B. als
Geschenk): Es läuft out-of-the-box, kann aber Schritt für Schritt per eigener
Logik, UI- und Audio-Features erweitert werden. Verbund und Haltestelle sind
**konfigurierbar**. Die aktuelle Beispielkonfiguration in `include/config.h`
verwendet den **VVS** mit den Haltestellen Sielmingen, Kantstraße und
Bernhausen Bahnhof.

> Die verwendete EFA-Schnittstelle ist eine inoffizielle, öffentlich erreichbare
> Schnittstelle. Sie kann sich ohne Ankündigung ändern. Für den privaten
> Gebrauch gedacht; bitte keine unnötig hohen Abfragefrequenzen erzeugen.

> **Plattform:** Das Kit und die Anleitung (`tutorial.md`, `docs/`) nutzen
> **GitHub** - eigenes Repo, Pull Requests, CI via GitHub Actions, OTA-Firmware
> über GitHub Releases. Der laufende Prototyp ist derzeit noch auf dem
> KIT-GitLab beheimatet (`.gitlab-ci.yml`, GitLab-Package-Registry,
> `GITLAB_HOST`/`PROJECT_ID` im Code); der Port erfolgt mit dem Kit-Release.

## Bausatz & Lernpfad (kurz)

Der geplante Einstieg erfolgt in drei Phasen: **Out-of-the-Box**
(zusammenstecken, einschalten), **Spielwiese**
(`starter`-Branch mit gestuften Quests) und **Referenz** (`solution`-Branch
als vollständige Lösung). Vom ersten Taster-Pieps bis zum „Catch-It“-Alarm,
eigenem UI und smarten Extras ist alles in klar abgegrenzten Leveln
aufgearbeitet.

> Komponenten, Level-Details und Download-/Flash-Konventionen stehen in
> **[AGENTS.md](AGENTS.md)**.

## Features

- **Display:** ST7789-Rendering mit Linien-Badge, Ziel und Countdown.
- **EFA-Client:** Die zusätzlichen `mixed_test`- und `efa_api_test`-Firmware
  enthalten den Client für VVS-Abfragen mit Echtzeit-Schätzung
  (`useRealtime=1`); `mixed_test` synchronisiert dafür die Systemzeit per NTP.
- **Richtungsfilter:** Die EFA-Schnittstelle ignoriert `direction_dm`.
  Deshalb filtert die Firmware lokal nach Linie, Ziel und optional Gleis.
- **OTA-Test:** `mixed_test` und `ota_test` enthalten den OTA-Client für
  GitHub Releases.
- **DevContainer:** PlatformIO CLI und OpenCode sind vorkonfiguriert.

> **Build-Status:** Das Standard-Environment `esp8266` baut derzeit nur
> `main.cpp` und `display_manager.cpp`: Es zeigt statische Demo-Abfahrten und
> enthält weder EFA-Abfrage noch OTA. `mixed_test` baut Display, EFA, Taster,
> Buzzer und OTA zusammen. Die CI baut auf `main` das Standard-Environment
> `esp8266`; deshalb ist dessen veröffentlichtes `firmware.bin` keine
> kombinierte Live-Abfahrts-Firmware.

## Hardware & Pinout

Ziel-Hardware ist der **ESP8266 NodeMCU v1.0** (ESP-12E). Er nutzt festes
HW-SPI (SCK=GPIO14, MOSI=GPIO13); CS liegt auf D8/GPIO15, DC auf D0/GPIO16,
BL auf D1/GPIO5, der Display-Reset liegt auf der Board-Reset-Leitung
(`PIN_RST = -1`). Weil das ST7789 kein MISO braucht, kann GPIO12 (D6)
anderweitig verwendet werden. Aktuell konfiguriert die Firmware ihn nach
`tft.init()` als OUTPUT; vor einer anderen Nutzung muss der Pin passend
umkonfiguriert werden (`PIN_GPIO12_FREE`).

| 1,9" ST7789 Pin | Bedeutung | NodeMCU | GPIO | Hinweis |
| :--- | :--- | :--- | :--- | :--- |
| `GND` | Masse | `GND` | - | - |
| `VCC` | Stromversorgung | `3V3` | - | **Nur 3,3 V verwenden** |
| `SCL` / `SCK` | SPI Clock | `D5` | `14` | HW-SPI, fest |
| `SDA` / `MOSI` | SPI Daten | `D7` | `13` | HW-SPI, fest |
| `CS` | Chip Select | `D8` | `15` | - |
| `DC` / `RS` | Data / Command | `D0` | `16` | digital genügt - GPIO16 kann kein PWM |
| `RES` / `RST` | Reset | `RST` | - | `PIN_RST = -1` (Board-Reset, s.u.) |
| `BLK` / `BL` | Hintergrundbeleuchtung | `D1` | `5` | PWM-fähig (`analogWrite`) → Software-Dimming/Aus |

> **Display-Reset (RES):** Liegt am **Hardware-`RST`**-Pin, nicht an einem
> GPIO (`PIN_RST = -1`). Der Reset passiert ohnehin einmal beim Boot - ein
> eigener GPIO hätte keinen Spielwert.
>
> **Backlight (BL):** liegt auf **GPIO5 (D1)** - PWM-fähig, `analogWrite`
> dimmt stufenlos (Level 3 Nachtmodus, Level 4 Energiesparen). BL nicht
> an 3V3 legen, sonst entfallen beide Levels. **DC** liegt dafür auf
> **GPIO16 (D0)** - dort genügt digitales Schalten (GPIO16 kann ohnehin
> kein PWM). Layout: Display-Pins D0 (DC) + D1 (BL) nebeneinander.

> **Wichtig:** Das Display und die Logikpegel des ST7789 werden mit 3,3 V
> betrieben, nicht mit 5 V. Die Hintergrundbeleuchtung kann je nach Modul
> 20-40 mA ziehen — falls `BLK` direkt mehr als ~12 mA braucht (etwa bei Modulen
> ohne Transistor), einen kleinen N-Kanal-MOSFET/Transistor als Treiber verwenden.

Die Pins lassen sich in `include/config.h` ändern. `GPIO0` ist für den Taster
vorgesehen und boot-kritisch; `GPIO15` wird als Display-CS verwendet.

### Bausatz-Komponenten (Ausblick)

Diese Teile gehören zum Kit, sind im Code aber **noch nicht** umgesetzt - sie
kommen sukzessive mit den Lernpfad-Levels (siehe AGENTS.md) ins Projekt.

| Komponente | Signal | NodeMCU | GPIO | Level | Hinweis |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **Taster** | `SIG` | `D3` | `0` | 1 | gegen `GND`, `INPUT_PULLUP`, interruptfähig |
| **Piezo-Buzzer** | `PWM` | `D2` | `4` | 1 | passiv, PWM via `startWaveform` (Duty = Lautstärke); unkritisch |
| **LDR** (Lichtsensor) | analog | `A0` | `A0` | 3 | nur 0-1,0 V messbar → Teiler auf ~1 V Peak |

> **A0 - LDR-Hinweis:** A0 ist der **einzige analoge Input** des ESP8266 und
> misst nur **0-1,0 V** (nicht 3,3 V). Der LDR-Spannungsteiler muss den Peak
> auf **~1 V** begrenzen, sonst ist ab ~1 V nur noch „voll" messbar.

### Freie GPIOs für zukünftige Erweiterungen

Nach Display + Taster/Buzzer bleiben folgende Pins frei & nutzbar:

| Pin | GPIO | Geeignet für | Hinweis |
| :--- | :--- | :--- | :--- |
| `A0` | `A0` | **LDR** (analog) | einziger Analog-Input, 0-1 V |
| `D6` | `12` | **digitaler Eingang** | Display braucht kein MISO; vor Nutzung als Eingang `pinMode` passend setzen |
| `D4` | `2` | **digitaler Output** 2 (LED) | Onboard-LED; nicht für Buzzer (blinkt mit) |
| `D9`/`D10` | `1`/`3` | nur Notfall | seriell TX/RX, nicht belegen |

> Jeder GPIO des ESP8266 (außer `GPIO16`) ist interruptfähig via
> `attachInterrupt()` - es gibt keine separaten Interrupt-Pins.
> `GPIO0` (Taster), `GPIO4` (Buzzer) und `GPIO5` (Display-BL) bleiben fest
> belegt; DC liegt auf `GPIO16/D0` (dort genügt digitales Schalten).
> Der Buzzer liegt auf `GPIO4/D2` statt `GPIO2`, damit die Onboard-LED
> an `GPIO2` nicht mitblinkt.

### Spannungsversorgung

Im normalen Betrieb (im Gehäuse) läuft das Kit über eine **externe USB-C-Buchse**
(gehäusegebohrt) an `VIN`/`GND`. Die NodeMCU v1.0 hat eine Schottky-Diode
zwischen Micro-USB-VBUS und `VIN` — dadurch können externe Buchse und Micro-USB
parallel genutzt werden, ohne sich gegenseitig zu stören.

| Gehäuse-Komponente | Anschluss | Hinweis |
| :--- | :--- | :--- |
| USB-C-Buchse `VBUS` (5 V) | NodeMCU `VIN` | - |
| USB-C-Buchse `GND` | NodeMCU `GND` | - |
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
 │ D0 GPIO16 ├───────────────────►│ DC       │   <- Display: D0+D1 nebenan
 │ RST       ├───────────────────►│ RES      │
 │ D1 GPIO5  ├───────────────────►│ BLK      │
 │           │                    └──────────┘
 │ D2 GPIO4  ├──[100Ω]─┤+ Piezo -├┐  Buzzer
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
| 10-20 cm | ~20 MHz | meist ok |
| 20-30 cm | ~10 MHz | Takt im `config.h` senken |
| > 30 cm | - | unzuverlässig |

Falls Pixel-Müll oder Flackern auftritt: SCK/MOSI-Serienwiderstand (33-100 Ω)
am ESP-Ende einfügen, `GND` parallel neben SCK führen, Leitungen von der
WiFi-Antenne (ESP-12E) fernhalten, `TFT_SPI_FREQ_WRITE` stufenweise senken.


## Konfiguration

Alle wesentlichen Einstellungen stehen in `include/config.h`.

```cpp
const char* const DIR_DEGERLOCH[] = { "Bernhausen", "Degerloch", nullptr };

const StationConfig STATIONS[] = {
  // stopId     Kurz  Linie  Ziel(e)                      Plattform
  { "5002033", "SI", "74", DIR_DEGERLOCH, "" }, // Sielmingen, Kantstraße
};
```

| Feld | Bedeutung |
| :--- | :--- |
| `stopId` | EFA-Haltestellen-ID, z. B. `5002033` (Sielmingen, Kantstraße) |
| `shortCode` | Kürzel auf dem Display, z. B. `SI` |
| `lineFilter` | optional: `"74"`, `"S5"`, `"S*"` oder `""` für alle |
| `destinationAny` | `nullptr`-terminierte Liste von Ziel-Teilstrings: eine Abfahrt wird gezeigt, wenn ihr **Ziel einen der Einträge enthält**. `{ nullptr }` = alle Richtungen. |
| `platformFilter` | optional: `"Gleis 1"` oder `""` für alle |

> Ab hier: **VVS** (Stuttgart-Fils). Die Haltestellen-/Richtungs-Entscheidung
> ist in [ADR001](docs/adr/adr001_vvs-anbindung.md) dokumentiert. Da die
> EFA-Schnittstelle `direction_dm` ignoriert, filtert die Firmware lokal nach
> Linie und Ziel(en).

### Haltestellen-ID ermitteln

Der VVS-EFA-Stopfinder liefert die ID:

```bash
curl -s 'https://www3.vvs.de/mngvvs/XML_STOPFINDER_REQUEST?outputFormat=rapidJSON&type_sf=any&name_sf=Kantstra%C3%9Fe%20Sielmingen' \
  | python3 -m json.tool | grep -E '"id"|"name"|stopId'
```

| Haltestelle | EFA-ID (DHID) | `stopId` |
| :--- | :--- | :--- |
| Sielmingen, Kantstraße | `de:08116:2033` | `5002033` |

### Richtung ermitteln

Die EFA-Schnittstelle ignoriert den Parameter `direction_dm`. Die Firmware
filtert die Abfahrten deshalb **lokal nach Linie und Ziel** (`destinationAny`).
An „Sielmingen, Kantstraße" fährt nur Linie **74**; die Ziele in der
Wunschrichtung sind **Bernhausen** und **Degerloch ZOB** (gleiche Fahrt),
die Gegenrichtung ist **Nürtingen ZOB** (ausgeblendet). Siehe
[ADR001](docs/adr/adr001_vvs-anbindung.md).

### Anzeige

- `MAX_DEPARTURES`: maximale Zahl übernommener Abfahrten (Standard 4; das Display rendert bis zu 3 Zeilen)
- `FETCH_LIMIT`: angefragte Abfahrten pro Haltestelle (Standard 6)
- `MAX_MINUTES_AHEAD`: Ausblenden nach 90 Minuten
- `FETCH_INTERVAL_MS`: normales Aktualisierungsintervall (45 s)
- `FETCH_RETRY_MS`: definierter Retry-Wert (30 s)
- `OTA_INITIAL_DELAY_MS`: erster OTA-Check nach 60 s
- `OTA_CHECK_INTERVAL_MS`: vorgesehenes tägliches Intervall (24 h)
- `OTA_RETRY_MS`: Retry-Wert nach 5 min; die aktuellen OTA-Test-Loops verwenden diesen Wert für Folgechecks

## Build & Flash

### PlatformIO CLI

```bash
# Das Standard-Environment baut das Display-Demo und benötigt keine secrets.h.
pio run
pio run -t upload

# EFA-/OTA-Umgebungen benötigen include/secrets.h:
cp include/secrets.example.h include/secrets.h
$EDITOR include/secrets.h

# Kombinierte Firmware (Display + EFA + Taster/Buzzer + OTA):
pio run -e mixed_test
pio run -e mixed_test -t upload

# Serieller Monitor:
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

Diese Datei ist **nicht** im Repository und nur für Umgebungen mit WLAN/EFA
oder OTA erforderlich. Sie ist per `.gitignore` ausgeschlossen. Der
Standard-Build `pio run` benötigt sie nicht:

```cpp
#pragma once

#define WIFI_SSID     "dein-wlan"
#define WIFI_PASSWORD "dein-passwort"
```

In der CI (GitHub Actions) wird `include/secrets.h` aus den Repository-Secrets
`WIFI_SSID` und `WIFI_PASSWORD` erzeugt. Der OTA-Download läuft über
öffentliche GitHub Releases - dafür sind keine weiteren Zugangsdaten nötig.

## OTA-Update

1. `FIRMWARE_VERSION` in `include/config.h` erhöhen.
2. Die CI (GitHub Actions) baut und veröffentlicht `firmware.bin` und
   `version.txt` als GitHub Release (Tag `v<version>`).
3. Ein Gerät mit OTA-Code prüft nach dem Boot auf eine neuere Version.

> **Wichtig:** Derzeit baut die CI auf `main` das `esp8266`-Environment, das
> nur das statische Display-Demo enthält. OTA ist in der `mixed_test`- und
> `ota_test`-Firmware vorhanden; der CI-Build auf `main` erzeugt daher aktuell
> kein passendes Live-/OTA-Image. Außerdem prüfen die aktuellen OTA-Test-Loops
> nach dem ersten Check alle 5 Minuten, nicht täglich.

Die Version wird als Semver verglichen; ein Downgrade findet nicht statt.
Der ESP lädt die Assets über die stabile URL
`releases/latest/download/<datei>` - GitHub leitet dabei automatisch auf
das aktuelle Release weiter.

> Die Partitionstabelle (`min_spiffs.csv`) wird per OTA **nicht** geändert.
> Nach dem Wechsel von `default.csv` auf `min_spiffs.csv` das Gerät einmalig
> per USB flashen.

## Projektstruktur

```
include/config.h           Pins, Haltestellen, Intervalle, Version
include/efa_client.h       EFA-API-Client
include/ota_manager.h      WLAN-Verbindung und OTA-Client
include/display_manager.h  ST7789-Rendering
src/main.cpp               statisches Display-Demo
src/main_mixed_test.cpp    kombinierter EFA-/Display-/OTA-Test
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
| Keine Abfahrten | `stopId` prüfen; Filter (`lineFilter`, `destinationAny`) lockern. |
| „Zeit nicht synchron“ | WLAN/DNS und NTP-Synchronisierung prüfen. |
| OTA lädt nicht | Release-Assets (`firmware.bin`, `version.txt`) und URL (`releases/latest/download/...`) prüfen. |
| WLAN instabil | `WiFi.setTxPower(...)` testweise erhöhen; Antenne frei halten. |

## Sicherheit

- `.env` und `include/secrets.h` sind per `.gitignore` ausgeschlossen.
- Die TLS-Verbindungen nutzen `setInsecure()`, um kein CA-Zertifikat mitspeichern
  zu müssen. Für einen produktiven Einsatz sollte man CA-Pinning ergänzen.
- Die WLAN-Zugangsdaten liegen als Actions-Secrets nur in der CI vor und werden
  nie eingecheckt.
- Die veröffentlichte `firmware.bin` enthält die WLAN-Zugangsdaten im Binary -
  Releases daher nur mit Bedacht veröffentlichen (z. B. separates Gast-/IoT-WLAN
  verwenden).
