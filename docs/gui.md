# GUI-Referenz - Ein-Taster-Bedienung

Die komplette Bedienung läuft über **einen Taster** (GPIO0). Gesten, Seiten
und Zustände sind bewusst klein gehalten - dasselbe Vokabular auf jeder Seite.

## Gesten-Vokabular

| Geste | Auslösung | Bedeutung (global) |
|---|---|---|
| **SHORT** | Drücken + loslassen (Feuert erst nach 500 ms Fenster, falls kein 2. Druck) | Scrollen / Wert +1 / Snooze+Refresh |
| **DOUBLE** | Zweiter Druck innerhalb 500 ms (feuert sofort beim 2. Druck-Edge) | Auswählen / zurück |
| **LONG 3s** | 3 s gehalten (feuert einmalig im Halten) | "Nach Hause" (zurück Richtung Board/Menü) |
| **LONG_REPEAT** | Nach LONG weitergehalten: alle 200 ms | Wert-Ramp im Param-Edit (nur dort!) |

Die Gesten-Erkennung sitzt komplett im `gpio`-Modul (`readButtonGesture()`);
`ui_controller::pollButtonGesture()` delegiert nur.

## Seitenkarte

```
        LONG 3s                     LONG 3s                      LONG 3s
  ┌───────────┐ ──────────────► ┌───────────┐ ─────────────► ┌──────────────┐
  │   BOARD   │                 │   MENU    │                │ FIRMWARE_INFO│
  └───────────┘ ◄────────────── └─────┬─────┘ ◄───────────── └──────┬───────┘
   SHORT: Snooze (bei Alarm)         │ DOUBLE                       │ DOUBLE
   SHORT: Refresh (sonst)            │ Parameter/Software           │
   DOUBLE: Alert ON/OFF        ┌─────▼─────┐                 ┌──────▼───────┐
   LONG:   → MENU              │PARAM_EDIT │                 │SOFTWARE_INFO │
                               └───────────┘                 └──────────────┘
```

Globale Regel: **LONG 3s = "nach Hause"** - aus dem Menü aufs Board, aus
Firmware/Software-Info zurück ins Menü. `LONG_PRESS_REPEAT` wird nur im
Param-Edit ausgewertet; alle anderen Seiten ignorieren ihn (sonst würde ein
gehaltener LONG dort unbeabsichtigt "zurück" auslösen).

## Gesten pro Seite

| Geste | BOARD | MENU | PARAM_EDIT | FIRMWARE_INFO | SOFTWARE_INFO |
|---|---|---|---|---|---|
| SHORT | Snooze bei Alarm, sonst Refresh | nächster Eintrag (nur abwärts, wrap) | Wert +1 (wrap) | Auswahl scrollt (Zurueck ↔ Software) | Bestätigungs-Beep |
| DOUBLE | Alert ON/OFF | auswählen | zurück ins Menü | `Zurueck`→Menü · `Software`→Figur | → FIRMWARE_INFO |
| LONG 3s | → MENU | → BOARD | Wert +1 & Ramp | → MENU | → MENU |

## Seiten im Detail

### BOARD (Abfahrtsmonitor)

Kopfzeile: WLAN-/Alarm-Icon links, Uhrzeit rechts. Darunter die Abfahrtsliste
(Linien-Badge, Ziel, Minuten rechtsbündig). Die Minutenzahl codiert die
Verspätung (aus Echtzeit minus Fahrplanzeit, `delayMin` in `Departure`):

| Farbe | Bedeutung |
|---|---|
| **weiß** | Fahrplanzeit (keine Echtzeitdaten) |
| **gelb** | Echtzeit, pünktlich oder < +3 min |
| **orange** | Echtzeit, ≥ +3 min Verspätung (`DELAY_ORANGE_MIN`) |
| **rot** | Echtzeit, ≥ +5 min Verspätung (`DELAY_RED_MIN`) |

SHORT ist kontextabhängig: klingelt der Alarm, snoozt er (Dismiss für diese
Abfahrt); sonst fordert er frische Daten an (`ctx.refreshRequested` →
`FETCH_DISPLAY`, bei totem WLAN stattdessen `CONNECTING`). DOUBLE toggelt den
Alarm-Eingang an/aus (Icon in der Kopfzeile zeigt den Zustand).

Beim ersten Erreichen des IDLE (Daten stehen) läuft einmalig die
Start-Melodie `SOUND_START` (Dreiklang-Fanfare, Level 4).

### MENU (Einstellungen)

```
       [Zahnrad]
    Einstellungen
  Zurueck            ◄
  Helligkeit        80%
  Alarmvorlauf      4 min
  Lautstaerke       50 %
  Standby           5 min
  Firmware ►
```

- **Kopf:** Zahnrad-Icon (`drawSettingsIcon`) zentriert über dem Titel -
  Icon + Titel passen nicht in eine 170-px-Zeile.
- **Auswahl = farblich markiert**: die ganze Zeile (Label + Wert) wird gelb.
- **`►` = Untermenü-Symbol** (gefülltes Dreieck, rechtsbündig): Einträge, die
  eine weitere Seite öffnen (`Firmware`).
- **`◄` = Rück-Pfeil** (`drawBackArrowIcon`, ebenfalls Dreieck+Schaft): an
  allen `Zurueck`-Einträgen (Menü und Firmware-Fenster).
- SHORT scrollt **nur abwärts** und wrappt vom letzten Eintrag nach oben.
- DOUBLE wählt: `Zurueck` → Board, Parameter → Param-Edit, `Firmware` →
  Firmware-Fenster.
- Menüsounds laufen über das SoundId-Vokabular: Scroll = `SOUND_CLICK`,
  Auswahl = `SOUND_LONG_ACK` (Lautstärke einstellbar, siehe unten).

### PARAM_EDIT

Titel = Parametername, Wert groß und gelb mittig, Bedienhinweise klein/grau
unten. SHORT zählt +1 (Helligkeit in 10 %-Schritten, Alarmvorlauf/Standby in
1-min-Schritten, Lautstärke in 10-%-Schritten), gehaltener Taster rampt nach
dem ersten LONG alle 200 ms weiter. Alle Werte **wirken live** (Display-
Helligkeit, Alarmfenster, Buzzer-Duty, Standby-Timeout lesen den ctx direkt)
und werden beim Verlassen gespeichert (LittleFS). Wraps: Helligkeit 100 % → 0 %,
Alarmvorlauf 60 → 0 min, Standby 60 → 1 min, Lautstärke 100 → 0 %.

### FIRMWARE_INFO

```
  Zurueck    ◄
Version
  1.0.0
IP
  192.168.178.42

  Software ►
```

Zwei wählbare Einträge (`Zurueck` oben mit Rück-Pfeil-Icon, `Software` unten
mit Untermenü-Dreieck), dazwischen reine
Info: Labels weiß, Werte **hellgrau** (`COL_GREY`) darunter - die Darunter-
Position gibt langen IPs volle Breite (rechts neben dem Label kollidiert ein
14-stelliger IP-String bei Textgröße 2 mit dem Label). DOUBLE auf `Zurueck`
zurück ins Menü, auf `Software` öffnet sich das Easter Egg.

### SOFTWARE_INFO (Easter Egg)

Vollbild mit der Firmware-Figur (`drawFirmwareIcon`) und "catch it"-Caption.
DOUBLE zurück zu FIRMWARE_INFO, LONG ins Menü.

## Zustand & Module

- **Kein privater UI-State**: Alles lebt im `AppContext`
  (`currentPage`, `selectedMenuItem` = Menü-Cursor, `firmwareCursor` für die
  Firmware-Seite, Einstellungswerte, `lastInteractionMs`).
- `ui_controller` ist reiner Dispatcher (eine Input-Handler-Funktion pro
  Seite, ~5 Zeilen Logik je Geste); `display_manager` rendert jede Seite als
  eigene Funktion (`renderMenuPage`, `renderParamEditorPage`,
  `renderFirmwarePage`, ...).
- **Auto-Rückkehr**: `checkUiTimeout()` (im main-IDLE gerufen) verlässt Menü/
  Param/Firmware nach 5 min Inaktivität - sonst würde `uiIsBusy()` die
  Datenabrufe dauerhaft blockieren. Der Timeout fasst die Alarm-Einstellung
  nicht an.
- **Rendern nur bei Änderung**: `handleUiInput()`/`checkUiTimeout()` geben
  `true` zurück, wenn eine Geste Seite oder Wert wirklich verändert hat; nur
  dann rendert main neu. Ignorierte Gesten (z. B. `LONG_PRESS_REPEAT` außerhalb
  des Param-Edits) erzeugen kein Flackern durch `fillScreen`.
- **Timestamps nur bei echter Geste**: `handleUiInput` ignoriert `NONE`
  vollständig; dadurch können UI-Timeout und Standby-Inaktivität überhaupt
  ablaufen.
