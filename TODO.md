# TODO

## Code

- [ ] Werte erst beim Speciehrn in den NVM schreiben
- [x] BL falsch angesteuert (da kein LDR dran?) → Ursache bestätigt: A0 flottet
      ohne LDR und liest „dunkel" (< 200) → Backlight-Duty 0. Fix: `LDR_PRESENT =
      false` in `config.h` (Bypass meldet fest „hell"); nach dem Anschließen des
      LDR auf `true` stellen.
- [x] Doubleclick funktioniert nicht → Ursache gefunden (Diagnose-Build
      `gestureRecognition`): die Wert-Ramp überschrieb frische DOUBLE-Gesten —
      der DOUBLE-Zweig setzte `btnLongFired`, und die Repeat-Bedingung griff
      wegen veraltetem `btnLastRepeatMs` noch im selben FSM-Aufruf. Fix:
      `btnRampActive`-Flag (Ramp nur nach gefeuertem LONG_PRESS). Dazu
      Long-Schwelle 3000 → 600 ms und Enum `LONG_PRESS_3S` → `LONG_PRESS`.
      Verifiziert am Board (Tag `gestures-verified`), gemerged nach `dev`.
- [ ] Scrollen im Menü geht nicht → vermutlich reines Anzeigeproblem: das
      Display war durch den floatenden A0 komplett schwarz — die Menü-Bedienung
      war optisch gar nicht prüfbar. Nach dem dev-Flash erneut testen
      (SHORT scrollt nach den 500 ms Doppelklick-Fenster).
- [ ] Grafiken hässlich (s bahn, hase, schrift, ..)
- [ ] Audio (Feldbericht Runde 2): Boot-Beep dröhnte die ganze Init —
      Ursache: `audioUpdate()` lief nur im IDLE, der Beep endete erst am
      Fetch-Start. Fix: `audioUpdate()` läuft jetzt loop-weit (jeder State).
      "Zweiter Ton, stoppt nicht" = Alarm-Muster: (a) Snooze galt nur für DIE
      eine Abfahrt — stand die nächste schon im 4-min-Fenster, sprang der
      Alarm sofort um. Fix: `snoozeWindowActive` — nach Snooze Ruhe, bis
      keine Abfahrt mehr im Vorlauffenster steht. (b) Im Menü gibt's kein
      Snooze (SHORT scrollt nur; LONG zurück aufs Board, erst DANN stoppt
      SHORT den Ton). Erledigt: Alarm-Indikator auf dem Board — Buzzer-Icon
      im Header jetzt immer sichtbar (AN = weiss, AUS = grau + diagonal
      Strike; bisher wurde es bei AUS gar nicht gezeichnet). Offen (Vorschläge,
      warten auf Entscheidung): Snooze aus Menü-Seiten, Alarm-Klang
      entschärfen (2000/1200 Hz), Boot-Beep evtl. ganz streichen
      (Start-Jingle reicht).
- [x] Crash: Exception 29 StoreProhibited in `stopWaveform_weak`
      (epc3=0x401007ba = Spin-Loop, per ELF-Disassemblierung verifiziert),
      ctx:sys, excvaddr=0x0 — mitten im BH-Fetch (HTTP 200, 24.711 Byte,
      Heap=26320). Diagnose: `stopWaveform` lief im SYS-/NMI-Kontext, nicht im
      Loop (App-Ticker/ISR setzen nur Flags — verifiziert). Haupt-verdächtig
      war der Boot-Testton via `tone(..., duration)` in `audioInit()`: einzige
      Waveform mit Ablaufzeit, deren Autostop ISR-seitig läuft; epc1=0x4000df64
      (ROM) deutet zusätzlich auf einen Store durch NULL unter Heap-Druck.
      Fix: `tone()` entfernt (Boot-Beep über audioPlayBeep/audioUpdate),
      `toneActive`-Guard in startTone/stopTone (keine stopWaveform-Aufrufe auf
      inaktiven Pins). Beobachten: falls der Absturz mit gleicher Signatur
      wiederkommt, ist der nächste Lead epc1 im ROM (memcpy/NULL bei
      Heap-Erschöpfung) → Heap-Instrumentierung.
- [x] Ton wenn Tastengesture erkannt (short, double, long) → zentral in
      `handleUiInput()` (`ui_controller.cpp`): SHORT = `SOUND_CLICK`,
      DOUBLE/LONG_3S = `SOUND_LONG_ACK`. Die verstreuten Einzel-Töne in den
      Seiten-Handlern sind entfernt — alle Seiten klingen gleich.
      `LONG_REPEAT` bleibt bewusst still (das ist die Wert-Rampe).
- [x] Alarm default aus + zuverlässiges Deaktivieren → `alertEnabled`-Default
      auf `false` (`types.h` + Settings-Defaults), `SETTINGS_VERSION` 3→4.
      Achtung: Beim nächsten Flash werden die gespeicherten Settings einmalig
      auf Default zurückgesetzt (Version-Mismatch) — Helligkeit/Lautstärke/
      Offset/Standby waren eh auf Default, nur `alert=1` flips damit auf 0.
      Deaktivieren beendet jetzt auch den laufenden Klingelton sofort: DOUBLE
      ruft bei `buzzerRinging` zuerst `audioSnooze()` auf, dann Toggle + Save. 

## Tutorial (Inhalts-Refinement, schrittweise)

### Erledigt
- [x] `tutorial.md` als `tutorial.md` angelegt, Formatierung verbessert
      (Schritte als Gliederung, geordnete Listen, konsistente Schreibweise).
- [x] **Schritt 0 - HW-Setup:** Schritt-für-Schritt-Plan dokumentiert
      (Verdrahtung → Einkleben → Kürzen → Kabel durch den
      Mast → Komponenten verlöten → Einschalt-Test → Display einkleben → Gehäuse
      schrauben → Endkontrolle). Inhalt basiert auf dem beschriebenen Ablauf.
      Keine Pin-Leisten: Kabel werden direkt verlötet (Platz im Gehäuse).
- [x] **Schritt 0 - Lücken geschlossen:** Voraussetzungen ergänzt (Stückliste,
      Werkzeug), Sicherheits-Checkliste vor dem Einschalten (`3V3`/`GND`,
      `GPIO0`-Boot-Verhalten, 3,3 V Display, LDR-Teiler ≤ 1 V, USB-C 5,1 kΩ),
      konkrete Test-Kriterien (Display-Testbild, Buzzer, Taster, LDR) und
      Stromversorgungs-Hinweis (Micro-USB beim Test, USB-C an `VIN`/`GND` im
      Betrieb).
- [x] **Schritt 1 - Setup (t01):** Git-Lernziel ausgearbeitet: Fork/Template
      Empfehlung (statt leerem Repo), Klonen, Git-Identität, eigener Branch,
      README-Edit → Commit → Push, Merge-Request optional, Secrets-Hinweis,
      „geschafft“-Checkliste.
- [x] **Schritt 1 - offene Punkte geklärt:** Zugangsweg **HTTPS** festgelegt
      (kein SSH), **Zurückmergen** (Branch → README-Commit → Merge zurück in
      `main`) als fester Bestandteil ergänzt, **Git/GitLab-Install-Links**
      eingefügt, **GitHub-Hinweis** ergänzt (Befehle identisch; nur CI/OTA in
      Schritt 6 ist GitLab-spezifisch).
- [x] **Schritt 2 - PIO-Setup (t02):** Ordnerstruktur + Windows-CMD/PowerShell
      zum Anlegen dokumentiert (inkl. minimalem `.gitignore`, `lib/`/`test/`),
      `platformio.ini` erklärungsbasiert zum Kopieren, Hello-World-Beispiel,
      `config.h`-Übung (nur Namen → Pins selbst eintragen, Lösung verdeckt).
- [x] **Commit-&-Tag-Konvention `TXX_YY`:** als Git-Konvention oben bei
      „Steps“ dokumentiert und als feste Abschluss-Schritte in Schritt 1
      (`T01_01`), Schritt 2 (`T02_01`) und Schritt 3 (`T03_01`) ergänzt.
- [x] **Schritt 3 - HW-Test (t03):** `gpio.h`/`gpio.cpp` (get-Funktionen für
      Button/LDR + `gpioSetLed`) und `audio.h`/`audio.cpp` (tone-Wrapper +
      abstrakt benannte Ton-Sequenz) dokumentiert; LDR-Seriell-Ausgabe, Button
      per `attachInterrupt` mit Flag statt Seriell in der ISR, Ton bei
      Tastendruck über `main.cpp`; Hinweis zu kurzer ISR + Debouncing.
- [x] **Schritt 4 - Display (t04):** LovyanGFX in `platformio.ini`,
      Display-Abschnitt in `config.h` (Pins selbst eintragen + Lösung),
      `display_manager.h/.cpp` (init/fill/clear/drawString/rotation),
      Farbtest alle 5 s in `main.cpp`, `display_figures.h/.cpp` (Bus-/Bahn-
      Symbole auf `lgfx::LGFX_Base&`), statische Abfahrtsanzeige (Badge/Ziel/
      Minuten) in `main.cpp`, Hinweis auf Sprite-Rendering der Referenz (Step 7).
- [x] **Schritt 5 - EFA (t05):** `secrets.h` anlegen (Windows-`copy`),
      ArduinoJson in `platformio.ini`, **gemeinsames WLAN-Modul
      `net_manager.h/.cpp`** (statt `connectWifi()` in `main.cpp`) - wird auch
      von OTA (Schritt 6) genutzt, PowerShell-Befehl für
      `XML_STOPFINDER_REQUEST` (Funktion mit echter Antwort verifiziert:
      `stopId=5002033`, `id=de:08116:2033`), vereinfachter `efa_client.h/.cpp`
      mit chunked `readBytes()` statt `getString()` (TLS-Gotcha aus AGENTS.md),
      lokaler Linien-/Zielfilter, Seriell-Ausgabe in `main.cpp`, Commit+Tag `T05_01`.
- [x] **Schritt 6 - OTA (t06):** Deploy-Token (`read_package_registry`) +
      CI/CD-Variablen mit „Protected" (`DEPLOY_USER/TOKEN`, `WIFI_*`) inkl.
      Bild-Platzhalter, `.gitlab-ci.yml` (build + publish in die Package
      Registry, `version.txt` + `firmware.bin`, `Deduplicate: false`),
      Branch-Protection für `main` (kein Direkt-Push, nur MR), `ota_manager.h/
      .cpp` (Registry-URL, Semver-Vergleich, `ESP8266httpUpdate`), 5-min-Check-
      Intervall mit Wechsel auf 24 h in `config.h`, Update-Test mit
      Seriell-Versionsausgabe, Commit+Tag `T06_01`.
- [x] **Schritt 7 - Kombinieren (t07):** **Zustands-Diskussion** (State vs.
      Aktion: `init`/`connect_wifi`/`check_for_update`/`check_departures`/
      `idle` als States; `perform_update`/`render`/`dim_brightness` als
      Aktionen), nicht-blockierender Zustandsautomat in `main.cpp` (45-s-
      Abfahrt, 24-h-OTA, optional täglicher Neustart), NTP-Sync + Departure→
      Board-Rendering, LDR-Dimming als Level-3-Konzept (GPIO16-PWM-Hinweis),
      Button/Einstellungen als Level-4-**Ausblick** (Snooze, Doppeltipp,
      Hold → Settings, Alarmzeit; später per AI), Commit+Tag `T07_01`.
- [x] **Bewertung „Vollständigkeits-Check“ (Review) abgearbeitet - Teil 1
      (bestätigt, nichts zu ändern):** Buzzer-Pin ist bereits korrekt
      `D2`/`GPIO4` (nicht `D6`), OTA-Klassen haben korrekt den `ESP8266`-
      Präfix, `NetManager` statt `NetworkManager` verwendet, TLS/RAM-
      Workaround (kein `getString()`) vorhanden; T00-Spannungs-/Boot-Pin-
      Hinweise standen schon.
- [x] **Review - Teil 2 (Ergänzungen in `tutorial.md`):** USB-Treiber & Ports
      (2.0: CP2102/CH340, Geräte-Manager `COMx`, Linux `/dev/ttyUSB0` +
      `dialout`), Secrets-Vorlagen-Hinweis (2.1/.gitignore), Abfahr-Endpunkt
      `XML_DM_REQUEST` + Parameter/Fair Use + NTP-`configTime` (5.4b/5.4c),
      StringSink-Hinweis (5.5), OTA-Intervall-Trio
      `OTA_INITIAL_DELAY_MS`/`OTA_CHECK_INTERVAL_MS`/`OTA_RETRY_MS` (6.6/7.4),
      `FIRMWARE_VERSION`-Bump erklärt (6.7), LDR-Hysterese (7.5),
      nicht-blockierendes Debounce per `millis()` (7.6). **Reihenfolge
      T05-T07 bewusst beibehalten** (Review-Punkt 3 nicht befolgt, wie
      gewünscht).
- [x] **USB-Treiber-Frage (t02):** beide Varianten dokumentiert - Original =
      **CP2102** (Silabs-VCP-Treiber-Link), Clone = **CH340** (WCH-Link; Linux
      Kernel-Treiber vorhanden); Port-Erkennung (Windows Geräte-Manager,
      Linux `/dev/ttyUSB0`). Offen bleibt nur der Hardware-Abgleich am eigenen
      Board (Aufschrift „CP2102"/„CH340“).
- [x] **Erstschritte-Links verifiziert:** `git-scm.com/downloads`,
      `git-scm.com/book/de/v2`, `platformio.org/install` ok; der GitLab-Link
      `about.gitlab.com/getting-started/` war **404** → ersetzt durch
      <https://docs.gitlab.com/ee/tutorials/>. Silabs-Seite existiert
      (bot-gesperrt, 403), WCH-Treiber-Seite ok.

### Noch offen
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
- [ ] **Level 3 - LDR-Dimming (Nachtmodus):** Konzept inkl. Hysterese &
      Schwellen in `config.h` steht (Tutorial 7.5) - offen bleibt die
      **konkrete Umsetzung** am `GPIO16`/BL (kein natives PWM → Software-PWM
      oder digital Ein/Aus) inkl. Mapping auf Helligkeitsstufen.
- [ ] **Level 4 - Button/Einstellungen:** nicht-blockierendes Debounce-Konzept
      steht in 7.6; die eigentlichen Features (Snooze, Doppeltipp Ton Ein/Aus,
      Hold → Settings, Alarmzeit vor Abfahrt) werden später mit
      KI-Unterstützung umgesetzt (nicht vor Abschluss der Inhalts-Phase).
- [ ] **Falls Umzug zu GitHub:** GitHub-Doku in Schritt 1 ergänzen und CI/OTA
      (Schritt 6) auf GitHub Actions umstellen (aktuell GitLab-spezifisch).
- [ ] **Bilder / IPT-Datei für Schritt 0:** Fotos oder das 3D-Modell (IPT)
      nachreichen und an den markierten Stellen (`_(Bild folgt)_`) in
      `tutorial.md` einbauen. (Fotos kommen vom Nutzer - kein Agent-Auftrag.)
- [ ] **Bilder für Schritt 1 (t01):** Screenshots der GitLab-UI (Fork-Button,
      Clone-URL) an den markierten Stellen einbauen.
- [ ] **Webseite erst nach finalem Inhalt anpassen:** `docs/pages/t00-t07.html`,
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

### Noch offen - manuell in der GitLab-UI
- [x] **CI/CD-Variablen wieder auf „Protected“ stellen** (Settings → CI/CD →
      Variables: `DEPLOY_TOKEN`, `DEPLOY_USER`, `WIFI_PASSWORD`, `WIFI_SSID`).
      Grund: Geschützte Variablen laufen nur auf geschützten Branches
      (dann nur noch `main`/`dev`).
- [x] **Alten Deploy-Token `esp32-ota` (gitlab+deploy-token-3812) revoke'n**
      (Settings → Repository → Deploy tokens), da ersetzt durch
      `esp8266-ota` (3895).
- [x] `dev` (und ggf. `main`) als geschützte Branches markieren, damit die
      „Protected“-Variablen dort verfügbar sind.
