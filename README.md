# catch-it – KVV Mini-Abfahrtsanzeige (ESP32-C3)

Kompakte Desktop-Haltestellenanzeige für Echtzeit-Abfahrten des Karlsruher Verkehrsverbunds (KVV) auf Basis eines **ESP32-C3 SuperMini** und eines **1,9" ST7789 SPI-Displays** (170×320 px), inspiriert von *catch it*.

## Features
- **Live-Abfahrten (KVV EFA API):** Abfrage mehrerer Haltestellen (Durlach Friedrichschule & Gritznerstraße) gefiltert auf eine Fahrtrichtung (Richtung Untermühlstraße).
- **Kompakter Footprint:** Rücken-an-Rücken-Aufbau ohne Stiftleisten, direkt über USB-C (3,3 V LDO des ESP32-C3) versorgt.
- **GitLab CI/CD & OTA:** Automatischer Firmware-Build bei Push auf `main` und täglicher Update-Check über die GitLab Generic Package Registry.
- **DevContainer & OpenCode:** Vollständig vorkonfigurierte Entwicklungsumgebung mit PlatformIO CLI und OpenCode (angebunden an die KIT KI-Toolbox API).

## Hardware & Pinout

| 1,9" ST7789 Pin | Bedeutung | ESP32-C3 SuperMini Pin | Hinweis |
| :--- | :--- | :--- | :--- |
| `GND` | Masse | `GND` | – |
| `VCC` | Stromversorgung | `3V3` | **Nur 3,3 V verwenden** |
| `SCL` / `SCK` | SPI Clock | `GPIO 4` | – |
| `SDA` / `MOSI` | SPI Daten | `GPIO 6` | – |
| `RES` / `RST` | Reset | `GPIO 10` | – |
| `DC` / `RS` | Data / Command | `GPIO 3` | – |
| `CS` | Chip Select | `GPIO 7` | – |
| `BLK` / `BL` | Hintergrundbeleuchtung | `GPIO 5` | Per PWM gedimmt (~70 %) |

## Setup & Entwicklung (DevContainer + OpenCode)

1. **Umgebungsvariablen anlegen:**
   ```bash
   cp .env.example .env