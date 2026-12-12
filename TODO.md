# TODO

## Tutorial (Inhalts-Refinement, schrittweise)

### Erledigt
- [x] `tutorial.md` als `tutorial.md` angelegt, Formatierung verbessert
      (Schritte als Gliederung, geordnete Listen, konsistente Schreibweise).
- [x] **Schritt 0 – HW-Setup:** Schritt-für-Schritt-Plan dokumentiert
      (Pin-Leisten löten → Verdrahtung → Einkleben → Kürzen → Kabel durch den
      Mast → Komponenten verlöten → Einschalt-Test → Display einkleben → Gehäuse
      schrauben → Endkontrolle). Inhalt basiert auf dem beschriebenen Ablauf.
- [x] **Schritt 0 – Lücken geschlossen:** Voraussetzungen ergänzt (Stückliste,
      Werkzeug), Sicherheits-Checkliste vor dem Einschalten (`3V3`/`GND`,
      `GPIO0`-Boot-Verhalten, 3,3 V Display, LDR-Teiler ≤ 1 V, USB-C 5,1 kΩ),
      konkrete Test-Kriterien (Display-Testbild, Buzzer, Taster, LDR) und
      Stromversorgungs-Hinweis (Micro-USB beim Test, USB-C an `VIN`/`GND` im
      Betrieb).
- [x] **Schritt 1 – Setup (t01):** Git-Lernziel ausgearbeitet: Fork/Template
      Empfehlung (statt leerem Repo), Klonen, Git-Identität, eigener Branch,
      README-Edit → Commit → Push, Merge-Request optional, Secrets-Hinweis,
      „geschafft“-Checkliste.
- [x] **Schritt 1 – offene Punkte geklärt:** Zugangsweg **HTTPS** festgelegt
      (kein SSH), **Zurückmergen** (Branch → README-Commit → Merge zurück in
      `main`) als fester Bestandteil ergänzt, **Git/GitLab-Install-Links**
      eingefügt, **GitHub-Hinweis** ergänzt (Befehle identisch; nur CI/OTA in
      Schritt 6 ist GitLab-spezifisch).
- [x] **Schritt 2 – PIO-Setup (t02):** Ordnerstruktur + Windows-CMD/PowerShell
      zum Anlegen dokumentiert (inkl. minimalem `.gitignore`, `lib/`/`test/`),
      `platformio.ini` erklärungsbasiert zum Kopieren, Hello-World-Beispiel,
      `config.h`-Übung (nur Namen → Pins selbst eintragen, Lösung verdeckt).
- [x] **Commit-&-Tag-Konvention `TXX_YY`:** als Git-Konvention oben bei
      „Steps“ dokumentiert und als feste Abschluss-Schritte in Schritt 1
      (`T01_01`), Schritt 2 (`T02_01`) und Schritt 3 (`T03_01`) ergänzt.
- [x] **Schritt 3 – HW-Test (t03):** `gpio.h`/`gpio.cpp` (get-Funktionen für
      Button/LDR + `gpioSetLed`) und `audio.h`/`audio.cpp` (tone-Wrapper +
      abstrakt benannte Ton-Sequenz) dokumentiert; LDR-Seriell-Ausgabe, Button
      per `attachInterrupt` mit Flag statt Seriell in der ISR, Ton bei
      Tastendruck über `main.cpp`; Hinweis zu kurzer ISR + Debouncing.
- [x] **Schritt 4 – Display (t04):** LovyanGFX in `platformio.ini`,
      Display-Abschnitt in `config.h` (Pins selbst eintragen + Lösung),
      `display_manager.h/.cpp` (init/fill/clear/drawString/rotation),
      Farbtest alle 5 s in `main.cpp`, `display_figures.h/.cpp` (Bus-/Bahn-
      Symbole auf `lgfx::LGFX_Base&`), statische Abfahrtsanzeige (Badge/Ziel/
      Minuten) in `main.cpp`, Hinweis auf Sprite-Rendering der Referenz (Step 7).
- [x] **Schritt 5 – EFA (t05):** `secrets.h` anlegen (Windows-`copy`),
      ArduinoJson in `platformio.ini`, **gemeinsames WLAN-Modul
      `net_manager.h/.cpp`** (statt `connectWifi()` in `main.cpp`) – wird auch
      von OTA (Schritt 6) genutzt, PowerShell-Befehl für
      `XML_STOPFINDER_REQUEST` (Funktion mit echter Antwort verifiziert:
      `stopId=5002033`, `id=de:08116:2033`), vereinfachter `efa_client.h/.cpp`
      mit chunked `readBytes()` statt `getString()` (TLS-Gotcha aus AGENTS.md),
      lokaler Linien-/Zielfilter, Seriell-Ausgabe in `main.cpp`, Commit+Tag `T05_01`.
- [x] **Schritt 6 – OTA (t06):** Deploy-Token (`read_package_registry`) +
      CI/CD-Variablen mit „Protected" (`DEPLOY_USER/TOKEN`, `WIFI_*`) inkl.
      Bild-Platzhalter, `.gitlab-ci.yml` (build + publish in die Package
      Registry, `version.txt` + `firmware.bin`, `Deduplicate: false`),
      Branch-Protection für `main` (kein Direkt-Push, nur MR), `ota_manager.h/
      .cpp` (Registry-URL, Semver-Vergleich, `ESP8266httpUpdate`), 5-min-Check-
      Intervall mit Wechsel auf 24 h in `config.h`, Update-Test mit
      Seriell-Versionsausgabe, Commit+Tag `T06_01`.
- [x] **Schritt 7 – Kombinieren (t07):** **Zustands-Diskussion** (State vs.
      Aktion: `init`/`connect_wifi`/`check_for_update`/`check_departures`/
      `idle` als States; `perform_update`/`render`/`dim_brightness` als
      Aktionen), nicht-blockierender Zustandsautomat in `main.cpp` (45-s-
      Abfahrt, 24-h-OTA, optional täglicher Neustart), NTP-Sync + Departure→
      Board-Rendering, LDR-Dimming als Level-3-Konzept (GPIO16-PWM-Hinweis),
      Button/Einstellungen als Level-4-**Ausblick** (Snooze, Doppeltipp,
      Hold → Settings, Alarmzeit; später per AI), Commit+Tag `T07_01`.

### Noch offen
- [ ] **USB-Treiber-Frage (t02):** konkretes Board prüfen – CP2102 (Original)
      vs. CH340 (Clone) – und Treiber-Link ergänzen.
- [ ] **Bilder für Schritt 2 (t02):** Screenshots PlatformIO-Install/UI,
      Ordnerstruktur, Upload/Monitor-Button an den markierten Stellen.
- [ ] **Bilder für Schritt 3 (t03):** Seriell-Monitor mit LDR-Werten und
      „Button gedrückt!“ als Beispiel-Screenshot.
- [ ] **Bilder für Schritt 4 (t04):** Fotos Farbtest (rot/blau), Text +
      Symbole, statische Abfahrtsanzeige auf dem Display.
- [ ] **Bilder für Schritt 5 (t05):** Seriell-Monitor „Geladen: n Abfahrten",
      ggf. PowerShell-Ausgabe der Haltestellen-IDs.
- [ ] **Bilder für Schritt 6 (t06):** Screenshots Deploy-Token-Erstellung,
      CI/CD-Variablen, Branch-Protection, Pipeline-Lauf (grün), Seriell-
      Monitor mit „[OTA] Update …".
- [ ] **Bilder für Schritt 7 (t07):** State-Diagramm (Zustände/Übergänge),
      Foto/Nacht-Demo mit gedimmter Helligkeit, Screenshot „[OTA] Update …".
- [ ] **Level 3 – LDR-Dimming (Nachtmodus):** konkrete Umsetzung prüfen
      (`GPIO16`/BL kein natives PWM → Software-PWM oder digital Ein/Aus),
      Schwellwert & Helligkeitsstufen in `config.h`.
- [ ] **Level 4 – Button/Einstellungen:** später mit KI-Unterstützung umsetzen
      (Snooze, Doppeltipp Ton Ein/Aus, Hold → Settings, Alarmzeit vor
      Abfahrt). Nicht vor Abschluss der Inhalts-Phase.
- [ ] **Install-/Erstschritte-Links verifizieren:** aktuell gesetzte Links
      (git-scm.com Download/Buch, GitLab Getting Started) auf korrekte
      URLs prüfen; bei einem GitHub-Umzug GitHub-Doku ergänzen und CI/OTA
      (Schritt 6) anpassen.
- [ ] **Bilder / IPT-Datei für Schritt 0:** Fotos oder das 3D-Modell (IPT)
      nachreichen und an den markierten Stellen (`_(Bild folgt)_`) in
      `tutorial.md` einbauen.
- [ ] **Bilder für Schritt 1 (t01):** Screenshots der GitLab-UI (Fork-Button,
      Clone-URL) an den markierten Stellen einbauen.
- [ ] **Webseite erst nach finalem Inhalt anpassen:** `docs/pages/t00–t07.html`,
      `style.css` und `app.js` an den überarbeiteten Tutorial-Inhalt angleichen
      (nicht vor Abschluss der Inhalts-Phase).

## Nach dem Merge von feature/ota-test nach main (Stand: dev)

### Erledigt (im Repository)
- [x] CI: `main` baut nicht mehr die Display-Demo, sondern die volle Firmware.
      `dev` und `main` bauen + veröffentlichen jeweils ihren Kanal:
      main = `esp8266-firmware`, dev = `esp8266-firmware-dev`.
- [x] Manuelle `publish_ota`-Regel für `feature/ota-test` entfernt,
      `feature/ota-test` nicht mehr in der CI.
- [x] `platformio.ini` aufgeräumt: PoC-Envs entfernt, gemeinsame Basis
      `[env]` ergänzt, nur noch `firmware` und `firmware_dev`.
- [x] PoC-Testprogramme aus `src/` entfernt (Blieben nur als Beweis der
      Machbarkeit; die Firmware enthält alle Komponenten).

### Noch offen – manuell in der GitLab-UI
- [x] **CI/CD-Variablen wieder auf „Protected“ stellen** (Settings → CI/CD →
      Variables: `DEPLOY_TOKEN`, `DEPLOY_USER`, `WIFI_PASSWORD`, `WIFI_SSID`).
      Grund: Geschützte Variablen laufen nur auf geschützten Branches
      (dann nur noch `main`/`dev`).
- [x] **Alten Deploy-Token `esp32-ota` (gitlab+deploy-token-3812) revoke'n**
      (Settings → Repository → Deploy tokens), da ersetzt durch
      `esp8266-ota` (3895).
- [x] `dev` (und ggf. `main`) als geschützte Branches markieren, damit die
      „Protected“-Variablen dort verfügbar sind.
