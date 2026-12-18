# Architektur - Aktueller Stand (Catch-it Firmware)

Dokumentiert den tatsächlichen Code-Stand nach Abschluss der Modul-Imple­
mentierung (display, figures, gpio, audio, settings, net, efa, ota, boot_check,
ui, sleep). Gegenüber dem Planungsstand in
[`state-machine-refactor-notes.md`](state-machine-refactor-notes.md) haben sich
mehrere Details verschoben - Abschnitt "Unterschiede zum Refactor-Notes" unten.

UI-Bediensprache (Gesten, Seiten, Menübaum): siehe [`../gui.md`](../gui.md).

## Modulkarte

| Modul | Header | Source | Verantwortung (aktuell) |
|---|---|---|---|
| **types** | `include/types.h` | - | ErrorCode-Bitmaske, SystemState, Departure, UiPage/MenuItem/ButtonGesture, AppContext |
| **config** | `include/config.h` | - | Pins, Panel-Geometrie, EFA-Stationen/Filter, NTP/TZ, FIRMWARE_VERSION |
| **boot_check** | `include/boot_check.h` | `src/boot_check.cpp` | 7-schrittige Boot-Checkliste (tabellengesteuert), liefert Fehler-Bitmaske |
| **display_manager** | `include/display_manager.h` | `src/display_manager.cpp` | Fassade: ST7789 via LovyanGFX, Backlight-PWM (PIN_BL), Boot-Checkliste, Status-/Fehlerbild, Seiten-Weiche |
| **display_pages** (intern) | `src/display_pages.h` | `src/display_page_board.cpp`, `display_page_menu.cpp`, `display_page_info.cpp` | Seiten-Renderer (Board, Menü+Param-Editor, Firmware-/Software-Info); Redraw-Marker definiert display_manager |
| **display_figures** | `include/display_figures.h` | `src/display_figures.cpp` | 8 prozedurale Icons (Bus, Zug, Settings, WLAN, Buzzer, Firmware/Oster-Figur, Zurück-Pfeil, Untermenü-Pfeil) |
| **gpio** | `include/gpio.h` | `src/gpio.cpp` | Taster-ISR + Gesten-FSM (SHORT/DOUBLE/LONG/LONG_REPEAT), Timer-Flags (40 s/24 h), LDR mit EMA-Filter |
| **audio** | `include/audio.h` | `src/audio.cpp` | Reine Ton-Engine über `startWaveform` (pro-Pin, Duty = Lautstärke): Beeps, Melodien (einmalig/Loop), SoundId-Vokabular (`audioPlaySound`), `audioStop` |
| **alarm** | `include/alarm.h` | `src/alarm.cpp` | Alarm-Policy: nächste Abfahrt im Vorlauffenster wählen, Snooze-Ruhefenster, Auto-Stop bei Abfahrt; Ton startet es per `audioPlaySound(SOUND_ALARM)` |
| **menu_item** | `include/menu_item.h` | `src/menu_item.cpp` | MenuItem-Metadaten-Tabelle (Label, Werttext, Schritt, Bereiche) - eine Wahrheitsquelle für Menü/Param-Editor/Eingabe/Settings |
| **settings** | `include/settings.h` | `src/settings.cpp` | Persistenz der Einstellungen in LittleFS (magic+version+checksum, atomar via tmp-Datei) |
| **net_manager** | `include/net_manager.h` | `src/net_manager.cpp` | WiFi-Verbindung/Status/IP, NTP-Zeit (POSIX-TZ), Funk-Modi (MODEM_SLEEP/NONE_SLEEP) |
| **efa_client** | `include/efa_client.h` | `src/efa_client.cpp` | EFA-Abfragen für alle STATIONS, Streaming-Empfang (StringSink), Linien-/Gleis-Filter |
| **ota_manager** | `include/ota_manager.h` | `src/ota_manager.cpp` | Version-Check + Firmware-Download aus GitLab-Registry (rebootet bei Erfolg) |
| **ui_controller** | `include/ui_controller.h` | `src/ui_controller.cpp` | Reiner Dispatcher: Gesten → Seiten-Handler; State lebt im AppContext |
| **sleep_manager** | `include/sleep_manager.h` | `src/sleep_manager.cpp` | Sleep-Policy (Nacht+dunkel+inaktiv+netz-idle) + blockierender Schlaf-Loop mit 3 Weckbedingungen |
| **main** | - | `src/main.cpp` | Nur `setup()`/`loop()`: Zustandsautomat + Globale `error`/`state`/`ctx` |

## Zustandsautomat (main.cpp)

```
INIT ──bootCheckRun()──► SYS_ERROR  (fatal: GPIO|DISPLAY|SYS)
  │            └────────► CONNECTING (WIFI|TIME)
  │            └────────► CHECK_OTA  (alles ok)
  ▼
CHECK_OTA ──Update da──► PERFORM_UPDATE ──► IDLE (Download+Flash rebootet bei Erfolg)
  │ kein Update
  ▼
FETCH_DISPLAY ──► IDLE ◄──────────────┐
                    │ 40s-Flag        │
                    ├─► FETCH_DISPLAY │
                    ├─► CHECK_OTA (24h-Flag)
                    ├─► CONNECTING (WLAN weg)
                    ├─► LIGHT_SLEEP (Nacht+dunkel+inaktiv+idle)
                    │      └► FETCH_DISPLAY nach Wake (Taster/06:00/Licht)
                    └─► FETCH_DISPLAY (ctx.refreshRequested, SHORT auf Board)
```

- **IDLE-Priorität:** UI-Geste → Timeout-Check → Alarm (`alarmCheck`) → Helligkeit →
  erst dann Hintergrund-Tasks (`uiIsBusy()`-Gate); `audioUpdate()`/`alarmUpdate()`
  laufen in JEDEM State am Loop-Anfang.
- **SYS_ERROR:** Fehlerbild persistiert, nur SHORT startet neu.
- **BLOCKIERENDE Stellen:** WiFi-Connect (Timeout), NTP-Wait (≤5 s),
  EFA-Fetch (Streaming, Fetch-Limit), OTA-Download, Schlaf-Loop (per Design).
  Alles andere läuft non-blocking.

## Zentrale Datenstrukturen (types.h)

- **`ErrorCode`** (uint16-Bitmaske): GPIO, DISPLAY, WIFI, TIME, OTA, EFA, AUDIO, SYS.
- **`SystemState`**: INIT, CHECK_OTA, PERFORM_UPDATE, FETCH_DISPLAY, IDLE,
  LIGHT_SLEEP, CONNECTING, SYS_ERROR.
- **`AppContext`** (einziger geteilter Zustand, in main.cpp definiert):
  `currentPage`, `selectedMenuItem` (Menü-Cursor), `firmwareCursor`,
  `alertEnabled`, `buzzerRinging`, `buzzerSnoozed`, `refreshRequested`,
  `brightnessFactor`, `volume`, `alertOffsetMin`, `standbyTimeoutMin`,
  `lastInteractionMs`.
- **`Departure`**: line/destination/stationCode/platform/departureEpoch/
  isRealtime/**delayMin** (Echtzeit minus Planzeit, min).

## Modulgrenzen (Besitz-Regeln, eingehalten)

- **Backlight:** nur `display_manager` (`displaySetPower`/`displayApplyBrightness`).
- **Taster/ISR/Timer-Flags/LDR:** nur `gpio`.
- **Buzzer-Pin:** nur `audio` (`startWaveform` pro Pin - kein `analogWriteFreq`,
  das global das Backlight-PWM verstellen würde).
- **Funk-Modi:** nur `net_manager`; `sleep_manager` orchestriert sie.
- **WiFi-Lib:** nur in `net_manager` (`wifiIsConnected()` als Gates für
  ota/efa/sleep/main).
- **Einstellungen:** nur `settings` schreibt LittleFS; ui_controller ruft
  `settingsSave` bei Wertänderung (Alert-Toggle, Param-Edit-Ende,
  Timeout-Rückkehr).

## Unterschiede zum Refactor-Notes (Dezember-Planung)

| Thema | Refactor-Notes (Plan) | Aktueller Stand |
|---|---|---|
| Netz-Modul | "Network: WiFi, NTP, connectivity, **OTA updates**" | OTA eigenständig in `ota_manager`; net_manager nur WiFi/NTP/IP/Funk-Modi |
| OTA-Auslöser | "CHECK_OTA ... OTA timer" | Ticker-Flag (24 h) wie geplant, **aber**: erster Check direkt im Boot (CHECK_OTA nach INIT) |
| AppContext | enthält `displayOn` | Feld entfernt (toter Spiegel; Display-Power gehört display_manager) |
| Sleep | "Deep Sleep (planned)", "wake on button press or RTC timeout" | Deep-Sleep-Stub entfernt (USB-betriebenes Kit); Light-Sleep = blockierender Loop mit Weckbedingungen Taster/06:00/LDR statt RTC-Wake |
| UI-Seiten | "Three-page navigation" | **fünf** Seiten: + FIRMWARE_INFO, SOFTWARE_INFO |
| Menüeinträge | "exit, brightness, alert, firmware" | Zurueck, Helligkeit, Alarmvorlauf, **Lautstaerke**, Standby, Firmware |
| UI-State | (implizit Modul-intern) | komplett im AppContext; kein privates uiState-Objekt |
| Audio | "Volume control with persistence" | **umgesetzt**: `ctx.volume` (0–100 %) als Menü-Parameter, persistent in LittleFS; Duty = `periodUs * volume / 100` |
| GPIO | "Buzzer output, Display power control" im Modul | Buzzer/Display-Power bewusst **ausgelagert** (audio/display); gpio besitzt nur Taster, Timer-Flags, LDR |
| Serial-Diagnostik | "[STATE]/[WIFI]"-Ausgaben skizziert | nur vereinzelt (settings/ota); Display ist die Haupt-Feedbackfläche |
| Fehler-Recovery | "EFA failure → retry once" | EFA-Fehler setzt `EFA_ERR`, nächster 40-s-Zyklus retryt; kein separater Retry-Zähler |

## Bekannte Lücken & Entscheidungen (Stand dieses Reviews)

**Behoben im Review (Dezember):**
- ~~`checkUiTimeout` doppelt in main-IDLE~~ → entfernt.
- ~~`settingsSave` ohne Aufrufer; `standbyTimeoutMin`/`volume` nicht persistiert~~
  → Settings-Struktur v3; gespeichert wird bei Alert-Toggle, Param-Edit-Ende
  und Timeout-Rückkehr; alte v1/v2-Files ressedieren über den Größen-Check.
- ~~Tote Konstanten~~ (`FETCH_INTERVAL_MS`, `FETCH_RETRY_MS`,
  `OTA_INITIAL_DELAY_MS`, `OTA_RETRY_MS`, `TFT_SPI_MODE`, 5 Panel-Flags)
  → aus config.h entfernt; Fetch-Takt lebt allein in gpio.h
  (`FETCH_PERIOD_MS`), OTA-Takt in gpio.h (`OTA_CHECK_PERIOD_MS`).
- ~~`SoundId` nie referenziert~~ → als Vokabular belebt: `audioPlaySound()`
  mappt `SOUND_CLICK`/`SOUND_LONG_ACK`/`SOUND_ALARM`; ui_controller und der
  Alarm-Start nutzen es.
- ~~`audioSetVolume`/`audioGetVolume` ohne Aufrufer~~ → gelöscht; Lautstärke
  ist jetzt Menü-Parameter im ctx (Duty-Skalierung in `startTone`).
- ~~`otaLastError`/`efaLastError` ohne Aufrufer~~ → gelöscht (Fehler bleiben
  als Serial-Log/Bitmaske).
- ~~`drawSettingsIcon` ohne Aufrufer~~ → Menü-Kopf; neu `drawBackArrowIcon`
  an allen `Zurueck`-Einträgen.
- ~~CONNECTING endlos ohne Feedback~~ → Fehlversuch wird mit Versuchsnummer
  angezeigt ("WLAN fehlgeschlagen (n)", 2 s lesbar), dann erneuter Versuch.
  Kein Retry-Limit - gewollt: das Kit ist ein Dauerläufer ohne WLAN nie im
  IDLE sinnvoll nutzbar, und das Fehlerbild ist jetzt sichtbar.

**Bewusst so gelassen (Entscheidung):**
- **OTA-Retry-Semantik:** `otaCheckAvailable()` unterscheidet nicht "kein
  Update" vs. "Check fehlgeschlagen" - beides wartet bis zum nächsten
  täglichen Takt (24 h). Für den Kit-Einsatz (nächtliche Fenster) akzeptabel.
- **OTA_ERR-Sichtbarkeit:** ein fehlgeschlagener `PERFORM_UPDATE` setzt das
  Flag, aber kein State zeigt es an (SYS_ERROR triggert nur bei
  GPIO/DISPLAY/SYS). Nach OTA-Fehler läuft der Normalbetrieb weiter.

**Umgesetzt nach dem Review (Level 3/4-Einstieg):**
- **Verspätungs-Hervorhebung (Level 3):** `Departure.delayMin` (Echtzeit
  minus `departureTimePlanned`, in efa_client beim Parsen berechnet); die
  Minutenzahl auf dem Board färbt sich orange/rot ab
  `DELAY_ORANGE_MIN`/`DELAY_RED_MIN` (config.h), gelb = pünktliche Echtzeit.
- **Start-Melodie (Level 4):** `SOUND_START` (C5-E5-G5-Fanfare) läuft
  einmalig beim ersten IDLE-Betreten (`startupJinglePlayed` in main.cpp) -
  dort schaltet `audioUpdate` die Noten weiter, in den blockierenden
  Boot-States würde die Melodie stocken.

## Verwandte Dokumentation

- [`../gui.md`](../gui.md) - UI/Gesten-Referenz
- [`state-machine-refactor-notes.md`](state-machine-refactor-notes.md) - ursprünglicher Planungsstand
- [`AGENTS.md`](../../AGENTS.md) - Projekt-Konventionen
- [`../adr/adr001_vvs-anbindung.md`](adr001_vvs-anbindung.md) - EFA/Verbund-Entscheidung
