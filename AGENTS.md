# AGENTS.md

Projekt-Konventionen und Lernpfad für **catch-it**, einen DIY-ÖPNV-Abfahrtsmonitor.

## Projektidee (kurz)

Catch-it ist ein eigenes **Lern- und Maker-Kit** (Geschenk): aus den beim
kommerziellen *catch it* inspirierten Bausteinen baut der Besitzer einen
Desktop-Abfahrtsmonitor für eine Haltestelle. Es läuft out-of-the-box, kann aber
Schritt für Schritt per eigener Logik, UI- und Audio-Features erweitert werden.

Der Verbund und die Haltestelle sind **konfigurierbar**, so dass derselbe
Code für verschiedene Nutzer umgesetzt wird. Im Prototyp läuft es mit dem
KVV (Karlsruhe); das Kit-Ziel ist der VVS (Stuttgart-Fils), z. B.
„Sielmingen, Kantstraße“.

## Arbeitsregeln für opencode-Agenten

- **Änderungen minimal halten.** Nicht benötigte Dateien nicht umschreiben.
- **Sauberer, wartbarer Code**: keine Kommentarflut, bestehende Stil-Konvention
  des Projekts beibehalten (siehe `src/`, `include/`).
- **Begründe Schritte.** Insbesondere wenn mehrere Optionen existieren, kurz
  erläutern, warum die gewählte Lösung gewählt wurde.
- **Niemals `include/secrets.h` oder `.env` committen.** Diese enthalten reale
  Zugangsdaten (WLAN, GitLab-Deploy-Token) und sind per `.gitignore` geschützt.
  Werte nur duch die Vorlage `include/secrets.example.h` anlegen.
- **Beide Environments beachten:** `[env:esp32c3]` (Ziel/Produktion) und
  `[env:esp32s3]` (aktueller Test bis der C3 da ist). Anpassungen müssen auf
  beiden bauen.
- **Verbund wird über Konfiguration abgebildet**, nicht über fest verdrahtete
  Haltestellen im Code. KVV-Referenz siehe `include/config.h` — hier sind die
  Haltestellen/Linien/Richtungen als Daten hinterlegt (nicht hart gecoded).

### Build / Flash / Monitor

PlatformIO CLI im DevContainer:
```bash
cp include/secrets.example.h include/secrets.h   # einmalig, Werte eintragen
pio run                                          # Standard (C3)
pio run -e esp32s3 -t upload --upload-port /dev/ttyUSB0   # S3-Test
pio device monitor -e esp32s3 --port /dev/ttyUSB0
```

Wichtig am S3-DevKitC-1: `ARDUINO_USB_CDC_ON_BOOT=0` (Serial läuft über UART /
`ttyUSB0`, nicht über nativen USB-CDC). Falls der Upload scheitert: laufenden
Monitor schließen, der Port darf nicht belegt sein.

### Fehlerbilder, die schon gelöst wurden (nicht erneut einführen)

- `IncompleteInput` / „Leere Antwort“ bei großen HTTP-Antworten:
  `WiFiClientSecure` + `getString()`/`getStream()` brechen ab. Lösung:
  `writeToStream()` über einen eigenen `StringSink-Stream` (siehe
  `kvv_client.cpp`) und `FETCH_LIMIT` klein halten (S3-N8 hat kein PSRAM;
  ~122-KB-Antworten überlaufen den SRAM → `limit` so wählen, dass die Antwort
  deutlich unter ~64 KB bleibt).
- `LoadProhibited`-Panic bei `Serial.printf`: `int64_t` nie mit `%ld` ausgeben
  (ABI-Inkompatibilität). `%lld` mit `(long long)` cast verwenden.
- Namenskonflikt `NetworkManager` mit der Arduino-Core-Library im C3/Core-3+
  → im Code wurde die eigene Klasse in `NetManager` umbenannt. Diese Konvention
  beibehalten.

## Lernpfad (Quests) – Roadmap für das Kit

Der Bausatz ist in drei Phasen gegliedert. Ziel: Komplexität schrittweise,
ohne Protokoll-/Hardware-Hürden.

1. **Out-of-the-Box:** Zusammenstecken, einschalten – Startbildschirm + Live-
   Abfahrten erscheinen. Kein Programmier-Zwang.
2. **Spielwiese (`starter`-Branch):** Eine übersichtlich gehaltene `main.cpp`
   mit klaren Schnittstellen (`*Client`/Netz, Display) und gestuften Quests.
3. **Referenz (`solution`-Branch):** Vollständig ausprogrammierte Version zum
   Vergleich oder als Endprodukt.

### Quests (Level 1–4)

- **Level 1 – Hello Hardware:** Taster per `digitalRead` auslesen; beim Drücken
  einen Bestätigungston auf dem Buzzer ausgeben.
- **Level 2 – „Catch-It“-Alarm:** Eine Abfahrt per Tastendruck auswählen. Wenn
  die verbleibende Zeit (inkl. Echtzeit-Verspätung) unter die persönliche
  Laufzeit fällt (z. B. ≤ 4 min), akustisch alarmieren.
- **Level 3 – Eigenes UI:** Verspätungs-Hervorhebung (+3 min orange/rot),
  Fortschrittsbalken für den Countdown, automatisches Dimmen (Nachtmodus).
- **Level 4 – Smarte Extras:** Richtungsfilter (Doppelklick), kleine Start-
  melodie auf dem Buzzer, Energiesparmodus per Tastendruck.

## Hardware (Bausatz-Komponenten)

- **MCU:** ESP32-C3 SuperMini *(aktuell getestet: ESP32-S3-DevKitC-1)*
- **Display:** 1,9" IPS-TFT (ST7789, 170×320, SPI)
- **Interaktion:** taktiler Taster (GG gegen `GND`, `INPUT_PULLUP`)
- **Feedback:** passiver Piezo-Buzzer (PWM/`tone()`)
- **Gehäuse:** 3D-Druck mit Aussparungen für Display, Taster, Schall und USB-C

Soll das Kit gebaut/geflasht werden, sind Taster (Button) und Buzzer noch nicht
im Code angelegt – Lebenszeichen von Level 1, sobald mehr Module dazukommen.

## Architektur-Hinweis

Der EFA-API-Client heißt aktuell `kvv_client.*`; für die universelle Nutzung
(VVS + KVV) ist ein verallgemeinerter Name (z. B. `efa_client`) konsistenter.
Beim Hinzufügen des VVS-Bausteins `kvv_client.*` nach `efa_client.*`
umbenennen und Haltestellen/Linien über `config.h` (Template-Daten) halten.
