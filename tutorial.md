# Tutorial - Webpage

## Goal

- SW-Entwicklung lernen, modulares Coden, Git, …
- Ziel sind Abstraktionsebenen: `main` ruft Dateien auf → Unterfunktionen sind in einem eigenen `.cpp`-File.

## Steps

> **Git-Konvention:** Nach jedem Software-Schritt wird committet und mit einem
> Tag `TXX_YY` markiert (XX = Schritt-Nummer 01-07, YY = laufende Nummer, z. B.
> `T02_01`). So bleiben alle Zwischenstände wiederauffindbar.

### 0. HW-Setup - Löten, Verdrahten & Montage

**Voraussetzungen**
- Schaltplan vorhanden (Pin-Übersicht siehe README → „Verdrahtung")
- Kabel schon konfektioniert
- Gehäuse gedruckt: Mast, Hut, Sockel, Display-Halter

**Stückliste**
- ESP8266 NodeMCU v1.0 (ESP-12E)
- 1,9″ ST7789-SPI-Display (170×320, Querformat)
- taktiler Taster (`GPIO0`), passiver Piezo-Buzzer (`GPIO4`), LDR (`A0`)
- USB-C-Breakout (5,1-kΩ-CC-Widerstände bereits onboard; heraus führen
  nur `VIN`, `D±`, `GND` — nichts zu löten)
- Schrauben-Set für das 3D-Druck-Gehäuse

**Werkzeug**
- Lötkolben + Lötzinn (ggf. Entlötlitze)
- Heißklebepistole
- Seitenschneider / Abisolierzange
- Schraubendreher (passende Größe)
- optional: Multimeter für Durchgangsprüfung

> 📸 **Bilder folgen später:** Fotos bzw. die IPT-Datei (3D-Modell) werden
> nachgereicht und hier an den markierten Stellen eingebaut.

1. **Verdrahtung legen** - Leitungen gemäß Schaltplan sortieren und auf Länge
   bringen (Display, Buzzer, Taster, LDR, USB-C-Port). _(Bild folgt)_
2. **Bauteile ins Gehäuse einkleben** - USB-Port, Taster, LDR und
   Lautsprecher (Piezo) in ihre Aussparungen einkleben. _(Bild folgt)_
3. **Leitungen kürzen** - überstehende Drahtenden auf die nötige Länge kürzen
   (vermeidet Kabelsalat im Gehäuse). _(Bild folgt)_
4. **Display-Leitungen durch den Mast führen** - die Kabel des Displays vor dem
   Verlöten durch den Mast (pole) fädeln; das Display selbst kommt zuletzt.
   _(Bild folgt)_
5. **Komponenten verlöten** - alle Anschlüsse (ESP, Display, Buzzer, Taster,
   LDR, USB-C) verlöten; Polung und LDR-Teiler laut Schaltplan prüfen.
   _(Bild folgt)_
6. **Erster Einschalt-Test** - Board mit Strom versorgen; die Test-Firmware ist
   schon aufgespielt. Stromquelle: Micro-USB genügt für den Test (im Gehäuse
   läuft das Kit später über die externe USB-C-Buchse an `VIN`/`GND`).
   - **Check vor dem Einschalten:** `3V3`/`GND` nirgends vertauscht, Taster
     (`GPIO0`) beim Einschalten nicht gedrückt halten, Display nur mit 3,3 V
     versorgen, LDR-Teiler auf ≤ 1 V (Peak).
   - **Bestanden, wenn:** Display ein Testbild zeigt, der Buzzer einen Ton
     ausgibt, der Taster eine sichtbare Reaktion auslöst (LED/Seriell) und
     der LDR-Wert sich mit dem Licht ändert (Seriell-Monitor). _(Bild folgt)_
7. **Bei Erfolg: ausschalten, Display einkleben** - Spannung weg, dann das
   Display in seinen Halter einkleben. _(Bild folgt)_
8. **Display-Halter an den Mast schrauben, Hut aufsetzen** - Oberteil
   zusammensetzen (Mast + Hut). _(Bild folgt)_
9. **Mast in den Sockel schrauben, ESP am Sockel festschrauben** - unteres
   Gehäuseteil montieren. _(Bild folgt)_
10. **Erneut einschalten (Endkontrolle)** - finaler Funktionstest im fertigen
    Aufbau. _(Bild folgt)_

### 1. Setup - Git: Klonen, erster Commit & Branch

**Ziel:** die ersten Git-Grundlagen sicher machen - klonen, branchen,
committen, pushen, mergen - bevor am Code gearbeitet wird.

**Installation & erste Schritte (Links)**
- Git installieren: <https://git-scm.com/downloads>
- Git-Grundlagen lernen (offizielles Buch, deutsch): <https://git-scm.com/book/de/v2>
- GitHub-Grundlagen (offizielle Doku, deutsch): <https://docs.github.com/de/get-started>

**Voraussetzungen**
- Git lokal installiert (siehe Links oben)
- Account auf GitHub mit HTTPS-Zugangsdaten (Personal Access Token)

**Warum GitHub?**
Das Kit und diese Anleitung nutzen GitHub als Plattform: eigenes Repository,
Pull Requests für Änderungen und GitHub Actions + Releases für die automatische
Firmware (**Schritt 6**). Beachte: Beim Push über HTTPS akzeptiert GitHub kein
Konto-Passwort - es braucht einen *Personal Access Token*
(Settings → Developer settings → Personal access tokens).

**Schritte**
1. **Eigenes Repo erstellen** (GitHub: oben rechts „+“ → **New repository**,
   mit README + `.gitignore`). _(Bild folgt)_
2. **Lokal klonen (HTTPS):** `git clone <deine-repo-url>` - die HTTPS-URL aus
   dem grünen **Code**-Button deines Repos kopieren → in das Verzeichnis
   wechseln (`cd catch-it`). Beim ersten Push nach Benutzername/Token gefragt
   werden. _(Bild folgt)_
3. **Git-Identität setzen:** `git config user.name "Dein Name"` und
   `git config user.email "deine@email.de"`.
4. **Eigenen Branch anlegen:** `git checkout -b tutorial` - so bleiben
   `main`/`starter` sauber und Branching wird direkt geübt.
5. **README bearbeiten:** eine persönliche Notiz ergänzen (darf rudimentär sein).
6. **Committen:** `git add README.md` → `git commit -m "docs: erste Notiz"`.
7. **Branch pushen:** `git push -u origin tutorial`.
8. **Zurück in `main` mergen:** auf GitHub einen **Pull Request** anlegen
   und mergen (GitHub schlägt den Vergleich nach dem Push direkt auf der
   Startseite deines Repos vor), oder lokal: `git checkout main` →
   `git pull` → `git merge tutorial` → `git push`.
9. **Tag setzen:** `git tag T01_01` → `git push --tags`.

> **Merke:** `include/secrets.h` und `.env` werden **nie** committet - sie sind
> per `.gitignore` geschützt und enthalten Zugangsdaten.

**Checkliste „geschafft“**
- [ ] lokaler Clone existiert
- [ ] Git-Identität gesetzt
- [ ] eigener Branch angelegt & gepusht
- [ ] README-Änderung committet und zurück in `main` gemergt

### 2. PIO-Setup - Projektstruktur & Hello World

**Ziel:** ein eigenes PlatformIO-Projekt aufsetzen - Ordnerstruktur anlegen,
`platformio.ini` verstehen, `src/main.cpp` zum Laufen bringen und die Pins
selbst in `include/config.h` eintragen.

**Voraussetzungen**
- PlatformIO installieren: VS-Code-Erweiterung **PlatformIO IDE** (empfohlen)
  oder CLI (`pip install platformio`) - siehe <https://platformio.org/install>
- USB-Treiber des Boards prüfen (siehe 2.0)

**2.0 Entwicklungsumgebung & USB-Treiber**

1. **VS Code** installieren: <https://code.visualstudio.com/Download>
2. Im Erweiterungs-Marketplace **PlatformIO IDE** (Autor: PlatformIO)
   installieren und VS Code neu starten - dann gibt es unten die Leiste mit
   den Board-/Upload-Symbolen.
3. **USB-Treiber prüfen** - ohne passenden Treiber findet PlatformIO das Board
   nicht, Upload/Monitor schlagen fehl:
   - **Original-NodeMCU** (Silicon-Labs-Chip): **CP2102** - Windows braucht
     meist keinen Zusatztreiber; falls doch, offizieller VCP-Treiber:
     <https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers>
   - **günstige Clones**: oft **CH340** - Treiber von WCH (Windows):
     <https://www.wch.cn/downloads/CH341SER_EXE.html>; Linux bringt den
     `ch341`-Treiber im Kernel mit (kein Nachinstallieren nötig)
   - Welcher Chip? Aufschrift am Board („CP2102"/„CH340") oder im Windows-
     **Geräte-Manager** unter „Ports (COM & LPT)" nachsehen.
4. **Port merken:** Windows zeigt den Port als `COMx` an. Linux: `/dev/ttyUSB0`
   - nachsehen mit `pio device list`; bei „Permission denied" den eigenen
   Nutzer in die Gruppe `dialout` aufnehmen (`sudo usermod -aG dialout $USER`)
   und neu anmelden.

**2.1 Ordnerstruktur & Dateien anlegen**

Ein PlatformIO-Projekt besteht mindestens aus:

```
catch-it/
├── platformio.ini   # Projekt-Konfiguration (Board, Framework, Baudrate)
├── src/             # Quellcode (main.cpp)
├── include/         # Header/Schnittstellen (config.h)
├── lib/             # eigene Bibliotheken (erst mal leer)
├── test/            # Unit-Tests (erst mal leer)
├── .gitignore       # was nie ins Repo soll (siehe Schritt 1)
└── README.md        # Projektbeschreibung
```

Später kommen dazu: `include/secrets.h` + `secrets.example.h` (Schritt 5),
`.env`/`.env.example` (optional, DevContainer), `.github/workflows/build.yml`
(Schritt 6), ggf. `.devcontainer/` + `.vscode/`.

Windows-CMD (im Projektordner ausführen):

```cmd
mkdir catch-it
cd catch-it
mkdir src
mkdir include
mkdir lib
mkdir test
type nul > platformio.ini
type nul > src\main.cpp
type nul > include\config.h
type nul > .gitignore
type nul > README.md
```

PowerShell-Alternative:

```powershell
mkdir catch-it; cd catch-it
mkdir src, include, lib, test
New-Item platformio.ini, src\main.cpp, include\config.h, .gitignore, README.md
```

Minimaler `.gitignore` (verhindert, dass Secrets & Build-Artefakte ins Repo
geraten):

```gitignore
.pio/            # Build-Artefakte
include/secrets.h  # Zugangsdaten (Kopie der Vorlage, s. u.)
.env             # DevContainer-Umgebung
```

> `include/secrets.h` entsteht in Schritt 5 als Kopie der **Vorlage**
> `include/secrets.example.h` (die bleibt im Repo - deine Datei mit den echten
> Zugangsdaten nie!).

> 💡 **Schneller Weg:** `pio project init --board nodemcuv2` erstellt die
> komplette Struktur inkl. `platformio.ini` selbst. Fürs Lernen lohnt es aber,
> einmal von Hand anzulegen, um zu verstehen, wofür jeder Ordner da ist.

**2.2 `platformio.ini` Schritt für Schritt füllen** - Code kopieren

```ini
[env:esp8266]            ; Umgebungs-Name (frei wählbar)
platform = espressif8266 ; ESP8266-Plattform (nicht ESP32!)
board = nodemcuv2        ; NodeMCU v1.0 (ESP-12E)
framework = arduino      ; Arduino-Framework
monitor_speed = 115200   ; Seriell-Monitor Baudrate
```

- `platform`: Chip-Familie - hier **ESP8266**, nicht ESP32.
- `board`: konkretes Board (`nodemcuv2` = NodeMCU v1.0).
- `monitor_speed`: muss zu `Serial.begin(115200)` im Code passen.

**2.3 `src/main.cpp` - Hello World**

```cpp
#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  Serial.println("Hello World!");
}

void loop() {
  // Hier passiert später mehr …
}
```

```bash
pio run -t upload        # kompilieren + aufs Board flashen
pio device monitor       # Seriell-Ausgabe ansehen
```

> Beim Flashen den Taster an `GPIO0` nicht gedrückt halten (Boot-/Flash-Modus).

**2.4 `include/config.h` - Pins selbst eintragen**

Nur die Namen sind vorgegeben - die Pin-Nummern kommen aus dem Schaltplan:

```cpp
#pragma once
#include <Arduino.h>

// Display (ST7789, SPI)
constexpr int PIN_CS     = ; // Chip Select - ??
constexpr int PIN_DC     = ; // Data/Command - ??
constexpr int PIN_BL     = ; // Backlight - ??
// Peripherie
constexpr int PIN_BUTTON = ; // Taster - ??
constexpr int PIN_BUZZER = ; // passiver Piezo - ??
constexpr int PIN_LDR    = ; // Lichtsensor (analog) - ??
```

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

| Konstante | Pin (D) | GPIO | Hinweis |
| :--- | :--- | :--- | :--- |
| `PIN_CS` | `D8` | `15` | - |
| `PIN_DC` | `D0` | `16` | digital genügt - GPIO16 kann kein PWM |
| `PIN_BL` | `D1` | `5` | PWM-fähig (`analogWrite`) → echtes Dimmen |
| `PIN_BUTTON` | `D3` | `0` | boot-kritisch, `INPUT_PULLUP` |
| `PIN_BUZZER` | `D2` | `4` | passiver Piezo |
| `PIN_LDR` | `A0` | analog | nur 0-1 V (Teiler) |

</details>

**2.5 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: PIO-Setup, Hello World, config.h"
git tag T02_01
git push
git push --tags
```

> Der Tag `T02_01` markiert den fertigen Zwischenstand von Schritt 2.
> `TXX_YY`: XX = Schritt, YY = laufende Nummer.

**Checkliste „geschafft“**
- [ ] Ordnerstruktur angelegt
- [ ] `platformio.ini` verstanden & befüllt
- [ ] Hello World läuft auf dem Board („Hello World!" im Seriell-Monitor)
- [ ] `config.h` selbst ausgefüllt und mit der Lösung verglichen
- [ ] Commit + Tag `T02_01` gesetzt und gepusht

### 3. HW-Test - GPIO-, Audio-Modul, LDR & Button-Gesten

**Ziel:** die ersten zwei echten Module bauen - `gpio` (Hardware-Zugriff,
Entprellung, Gesten-Erkennung, Timer-Flags) und `audio` (nicht-blockierender
Ton-Generator). Beide Module bleiben **exakt so** auch in der fertigen
Firmware - wir schreiben hier nichts "Vereinfachtes", das später weggeworfen
wird.

**Bauplan:** Weil das viel Stoff auf einmal wäre, bauen wir in kleinen
**Baukästen**. Jeder Baukasten ist ein eigener Teilschritt mit Rahmen,
Hinweisen und Lösung zum Aufklappen - und wird sofort im Seriell-Monitor
getestet, bevor der nächste kommt:

1. **Schritte 3.1-3.4:** Fundament - LDR-Konstanten in `config.h`, dann die
   gemeinsamen Typen in `types.h` (in drei kleinen Teilen)
2. **Schritte 3.5-3.10:** Modul `gpio` in fünf Baukästen - Taster roh →
   entprellt → Gesten-FSM → Timer → LDR. Nach jedem Baukasten ein Test.
3. **Schritte 3.11-3.12:** Modul `audio` in zwei Baukästen - Ton an/aus →
   Melodie-Engine
4. **Schritt 3.13:** Alles zusammen im finalen Test-main + Commit & Tag

**Voraussetzungen**
- Schritt 2 abgeschlossen (`config.h` mit Pins ausgefüllt)
- Button an `GPIO0` (INPUT_PULLUP), Buzzer an `GPIO4`, LDR an `A0`

**3.1 `config.h` ergänzen: LDR-Konstanten**

Das GPIO-Modul liest den LDR später über einen EMA-Filter (gleitender
Mittelwert). Die Schwellen dafür - und fürs spätere Display-Dimmen - gehören
nach `include/config.h`, denn dort leben alle hardwarebezogenen Zahlen.

**Aufgabe:** Ergänze in `include/config.h` einen neuen Abschnitt mit vier
Konstanten: ADC-Obergrenze, Dunkel-/Hell-Schwelle und das Flag, ob ein LDR
bestückt ist.

<details>
<summary>💡 Hinweis</summary>

Warum das Flag `LDR_PRESENT`? Damit du alles auch <em>ohne</em> bestückten
Sensor entwickeln kannst: Auf `false` meldet das Modul später fest "hell".
Die Schwellen kalibrierst du in 3.10 mit dem Seriell-Monitor (Wert
beobachten, dann eintragen).

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

```cpp
// ===== LDR / Helligkeit =====
constexpr int LDR_ADC_MAX         = 1023;  // 10-Bit-ADC
constexpr int LDR_DARK_THRESHOLD  = 200;   // unterhalb -> dunkel
constexpr int LDR_LIGHT_THRESHOLD = 350;   // oberhalb -> hell
// Noch kein LDR bestueckt? false = Sensor-Reads liefern fest "hell"
constexpr bool LDR_PRESENT = false;        // nach Anschliessen auf true
```

</details>

> **Check:** `pio run` muss weiterhin durchlaufen - in `config.h` steht jetzt
> ein neuer Abschnitt, der noch von niemandem benutzt wird. Das ist okay: Der
> Compiler stört sich nicht an ungenutzten Konstanten.

**3.2 Gemeinsame Typen: `types.h` Teil 1a - `SoundId`**

Mehrere Module teilen sich dieselben Typen (Gesten, Sounds, Laufzeit-Kontext).
Damit sie nicht in jedem Modul doppelt definiert werden, legen wir sie einmal
in `include/types.h` an. Diese Datei wächst mit den Schritten - heute
starten wir mit den Audio-Typen.

**Aufgabe:** Lege `include/types.h` an mit einem `enum SoundId` (fünf Werte)
und der Konstante `AUDIO_VOLUME_MAX`.

<details>
<summary>💡 Hinweis</summary>

Das Vokabular ist bewusst klein: `NONE` (still), ein kurzer und ein langer
Bestätigungston, ein Alarm (der später loopt) und eine Start-Melodie. Die
<em>Definition</em>, welcher Ton wie klingt, kommt später ins Audio-Modul -
hier steht nur, <em>welche</em> Sounds es gibt.

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

```cpp
#pragma once
#include <Arduino.h>

// =====================================================================
// AUDIO-TYPEN
// =====================================================================
enum SoundId {
  SOUND_NONE,
  SOUND_CLICK,       // kurzer Bestaetigungston
  SOUND_LONG_ACK,    // langer Bestaetigungston
  SOUND_ALARM,       // Alarm-Muster (loopt, Steuerung durch das alarm-Modul)
  SOUND_START        // Start-Melodie beim ersten IDLE-Betreten
};

// Buzzer-Lautstaerke in % Duty: ueber ~50 % klingt der Piezo nicht lauter
constexpr uint8_t AUDIO_VOLUME_MAX = 50;

// (ButtonGesture folgt in Teil 1b, AppContext in Teil 1c.)
```

</details>

> **Check:** `pio run` läuft. `AUDIO_VOLUME_MAX = 50` bedeutet: 50 % Duty-
> Cycle - lauter klingt der Piezo dadurch nicht, er klingt nur verzerrt.

**3.3 `types.h` Teil 1b - `ButtonGesture`**

Der eine Taster soll fünf verschiedene Bedienungen unterscheiden können - das
ist die halbe Benutzeroberfläche des Kits. Der Typ dafür gehört nach
`types.h`, denn sowohl das GPIO-Modul (er erkennt die Gesten) als auch die
spätere Firmware (sie reagiert darauf) brauchen ihn.

**Aufgabe:** Ergänze in `types.h` ein `enum class ButtonGesture` mit den fünf
Gesten.

<details>
<summary>💡 Hinweis</summary>

<code>enum class</code> statt <code>enum</code>: Die Werte sind dann stark
getippt (<code>ButtonGesture::SHORT_PRESS</code>) und verwechselt der
Compiler nicht versehentlich mit Zahlen oder anderen Enums. Welche fünf
Gesten? Denk daran, was du auf dem Gerät machen willst: kurz tippen, doppelt
tippen, lang drücken - und im Menü Werte hochzählen, ohne loszulassen.

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

```cpp
// =====================================================================
// BUTTON-GESTEN (Anwendungs-Ebene)
// =====================================================================
enum class ButtonGesture {
  NONE,
  SHORT_PRESS,
  DOUBLE_PRESS,
  LONG_PRESS,
  LONG_PRESS_REPEAT  // feuert im Halten alle 200 ms (Wert-Ramp im Menue)
};
```

</details>

> **Check:** `pio run` läuft. Noch benutzt niemand diese Gesten - das ändert
> sich in 3.7.

**3.4 `types.h` Teil 1c - `AppContext` (erst mal minimal)**

Der `AppContext` ist der eine geteilte Zustand zwischen den Modulen
(Lautstärke, aktuelle Seite, Einstellungen …). Wir legen ihn heute
**minimal** an - nur das Feld, das das Audio-Modul wirklich braucht - und
erweitern ihn in den späteren Schritten, sobald ein Modul ein Feld braucht.
So bleibt überschaubar, wofür jedes Feld gut ist.

**Aufgabe:** Ergänze in `types.h` das `struct AppContext` mit einem Feld:
`volume`.

<details>
<summary>💡 Hinweis</summary>

Das Audio-Modul wird die Lautstärke lesen, ohne dass du ihm etwas übergibst -
deshalb bekommt <code>volume</code> hier schon den Startwert 50. Weitere
Felder kommen später dazu: z. B. <code>brightnessFactor</code> mit dem
Display-Dimmen (Schritt 4) und <code>currentPage</code> mit dem UI
(Schritt 5). Der Compiler stört sich nicht an Feldern, die noch niemand nutzt
- aber wir fügen sie erst an, wenn sie drankommen, damit du jeden Wert
zuordnen kannst.

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

```cpp
// =====================================================================
// LAUFZEIT-KONTEXT (der eine shared State zwischen den Modulen)
// =====================================================================
struct AppContext {
  uint8_t volume = 50;  // 0 .. AUDIO_VOLUME_MAX (Schritt +5)
};

// Dieses Struct waechst mit den Schritten:
// - brightnessFactor kommt mit dem Display-Dimmen (Schritt 4)
// - currentPage & alertEnabled kommen mit dem UI (Schritt 5)
// - MenuItem & Co. kommen mit dem Menue (Schritt 7)
```

</details>

> **Check:** `pio run` läuft. Damit steht das Fundament - jetzt geht's ans
> erste echte Modul.

**3.5 Verständnis-Pause: Taster roh auslesen (Wegwerf-Test)**

Bevor das GPIO-Modul entsteht, verstehst du die Hardware hinter dem Taster:
Er hängt zwischen `GPIO0` und GND. Der eingebaute Pull-up-Widerstand zieht
den Pin auf HIGH; drückst du, verbindet der Taster nach GND - der Pin fällt
auf LOW. *Gedrückt heißt also LOW, nicht HIGH!*

**Aufgabe:** Ersetze `src/main.cpp` durch ein Wegwerf-Testprogramm, das den
Pin alle 200 ms liest und druckt.

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

```cpp
#include <Arduino.h>
#include "config.h"   // PIN_BUTTON

void setup() {
  Serial.begin(115200);
  pinMode(PIN_BUTTON, INPUT_PULLUP);  // Pull-up: gedrueckt = LOW
}

void loop() {
  Serial.printf("Taster: %d\n", digitalRead(PIN_BUTTON));
  delay(200);
}
```

</details>

> **Check:** Im Seriell-Monitor steht dauerhaft `Taster: 1`; beim Drücken
> `Taster: 0`. Beim Loslassen kannst du evtl. kurz 0/1-Flackern sehen
> (*Prellen*) - genau das entprellt 3.6. **Nicht vergessen:** `GPIO0` ist
> boot-kritisch - beim Einschalten/Flashen den Taster nicht gedrückt halten.

**3.6 GPIO-Baukasten 1: Grundgerüst, ISR & Entprellung**

Jetzt entsteht das Modul `include/gpio.h` + `src/gpio.cpp`. Der Header ist
die Schnittstelle - sie steht hier vollständig (genau so kennt sie auch die
Referenz-Firmware). Die Implementierung bauen wir in fünf Baukästen; nach
jedem ist die Datei lauffähig.

`gpio.h` - die Schnittstelle:

```cpp
#pragma once
#include <Arduino.h>
#include "types.h"
#include "config.h" // PIN_* (einzige Wahrheitsquelle, keine extern-Dubletten)

// =====================================================================
// GPIO & Hardware Abstraction Layer
//
// Responsibilities:
// - Hardware initialization (button, LDR sensor)
// - Interrupt service routines (button edge, periodic timer flags)
// - Hardware state polling (button state/gesture, filtered LDR)
// =====================================================================

/**
 * Initialize GPIO subsystem
 * - Configures button (GPIO0) with pull-up (against GND, pressed = LOW)
 * - Attaches the button interrupt (FALLING edge, ISR sets flags only)
 * - LDR (A0) needs no pinMode (fixed ESP8266 ADC, 0-1.0 V)
 * - Buzzer (GPIO4) is owned by the audio module (audioInit)
 * - Backlight (PIN_BL/GPIO5) is owned by the display module
 *
 * @return true if all initializations succeeded
 */
bool gpioInit();

/**
 * Initialize hardware timers
 * - 40s periodic fetch timer
 * - 24h OTA check timer
 */
void timersInit();

/** Take the periodic fetch flag (read & clear) - set by the 40s timer ISR */
bool takeFetchDueFlag();

/** Take the OTA-check flag (read & clear) - set by the 24h timer ISR */
bool takeOtaDueFlag();

/**
 * Read the current button gesture (non-blocking state machine)
 * - Debounces the raw pin (BUTTON_DEBOUNCE_MS)
 * - SHORT_PRESS / DOUBLE_PRESS / LONG_PRESS / LONG_PRESS_REPEAT
 * - Must be called every loop iteration for correct timing
 */
ButtonGesture readButtonGesture();

/** Direct button state check (HIGH/LOW, z. B. fuer Schlaf-Wake) */
bool readButtonState();

/** Read LDR value in ADC scale (EMA-filtered, 0-1023) */
int readLdrRaw();

/** Same filtered value as readLdrRaw, mapped to 8 bit (0-255) */
uint8_t readLdrScaled();

// Constants
constexpr uint32_t BUTTON_DEBOUNCE_MS    = 40;      // Anti-bounce delay
constexpr uint32_t BUTTON_LONG_PRESS_MS  = 600;     // Long press threshold
constexpr uint32_t BUTTON_DOUBLE_PRESS_MS = 500;    // Max between presses
constexpr uint32_t BUTTON_LONG_REPEAT_MS = 200;     // Wert-Ramp-Intervall
constexpr uint32_t FETCH_PERIOD_MS       = 40000;   // 40 s between fetches
constexpr uint32_t OTA_CHECK_PERIOD_MS   = 86400000; // 24 hours
constexpr uint8_t  LDR_EMA_SHIFT         = 3;       // EMA-Glaettung alpha = 1/8
```

**Aufgabe (Baukasten 1):** Lege `src/gpio.cpp` an mit: `gpioInit()` (pinMode +
Interrupt anmelden), der Interrupt-Funktion (setzt nur Flag + Zeitstempel),
der Entprellung und `readButtonState()`. Alle übrigen Funktionen bekommst du
als Stubs mit `TODO`-Markierung - sie werden in den Baukästen 2-5 gefüllt.

<details>
<summary>💡 Hinweis - warum ein Interrupt, wenn wir doch pollen?</summary>

Der Interrupt fängt den <em>exakten Zeitpunkt</em> des Drucks
(<code>pressStartMs</code>) - auch wenn <code>loop()</code> gerade mit etwas
anderem beschäftigt ist (z. B. später einem Netzwerk-Fetch). Die Entprellung
selbst passiert im Polling: Ein Wechsel zählt erst, wenn der rohe Pin für
<code>BUTTON_DEBOUNCE_MS</code> (40 ms) stabil bleibt.

</details>

<details>
<summary>💡 Hinweis - Aufbau der Datei</summary>

Halte dich an die vier Bausteine, so ist auch die Referenz gegliedert:
<em>Private Data &amp; State</em> (static Variablen) → <em>Public
Functions</em> → <em>Interrupt Service Routines</em> → <em>Private Helper
Functions</em>. <code>IRAM_ATTR</code> ist an ISRs Pflicht (der veraltete
Name <code>ICACHE_RAM_ATTR</code> funktioniert nicht mehr).

</details>

<details>
<summary>🔍 Lösung (gpio.cpp nach Baukasten 1)</summary>

```cpp
#include "gpio.h"
#include <Arduino.h>
#include <Ticker.h>

// =====================================================================
// Private Data & State
// =====================================================================

// ISR-Flags fuer den Taster (AGENTS.md: ISR setzt nur Flags)
static volatile bool     flagButtonEdge = false;
static volatile uint32_t pressStartMs   = 0;  // Zeitstempel des rawen Druck-Edges

// Entprellung: roher Pin vs. stabiler Zustand (BUTTON_DEBOUNCE_MS)
static bool     btnRawLast     = false;
static bool     btnStable      = false;
static uint32_t btnRawChangeMs = 0;

static void IRAM_ATTR onButtonPressed();

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool gpioInit() {
    // Taster: GPIO0 gegen GND, Pull-up -> gedrueckt = LOW;
    // Interrupt (FALLING = Druck): ISR setzt nur Flags
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButtonPressed, FALLING);

    // Buzzer (PIN_BUZZER/GPIO4) gehoert dem Audio-Modul (audioInit).
    // LDR an A0: kommt in Baukasten 5. Backlight (PIN_BL) bewusst NICHT
    // anfassen: das Display-Modul besitzt es.

    return true;
}

void timersInit() {
    // TODO Baukasten 4: Ticker fuer 40 s-Fetch und 24 h-OTA
}

bool takeFetchDueFlag() {
    return false;  // TODO Baukasten 4
}

bool takeOtaDueFlag() {
    return false;  // TODO Baukasten 4
}

ButtonGesture readButtonGesture() {
    // TODO Baukasten 2: Gesten-FSM
    return ButtonGesture::NONE;
}

bool readButtonState() {
    // Entprellter Zustand (Baukasten 5 wechselt auf den rohen Pegel)
    return btnStable;
}

int readLdrRaw() {
    return 0;  // TODO Baukasten 5: LDR-EMA
}

uint8_t readLdrScaled() {
    return 0;  // TODO Baukasten 5
}

// =====================================================================
// Interrupt Service Routines (Private)
// =====================================================================

static void IRAM_ATTR onButtonPressed() {
    // AGENTS.md: ISR moeglichst kurz - nur Flag + Zeitstempel
    pressStartMs   = millis();
    flagButtonEdge = true;
}
```

</details>

**Sofort-Test.** Ersetze den Inhalt deiner `loop()` (die `setup()` braucht
nur `Serial.begin` + `gpioInit()`; das `pinMode` aus 3.5 gehört jetzt dem
Modul):

```cpp
void loop() {
  static uint32_t lastPrint = 0;
  if (millis() - lastPrint >= 20) {   // alle 20 ms raw vs. stabil vergleichen
    lastPrint = millis();
    Serial.printf("raw=%d stabil=%d\n",
                  digitalRead(PIN_BUTTON) == LOW, readButtonState());
  }
}
```

> **Check:** Drücke mehrfach und beobachte: `raw` kann beim Loslassen kurz
> flackern (*Prellen*), `stabil` wechselt genau einmal pro Druck - 40 ms
> Glättung. Genau dieses saubere Signal baut der nächste Baukasten zu Gesten
> aus.

**3.7 GPIO-Baukasten 2: Gesten-FSM - Kurzdruck & Doppelklick**

Eine Geste ist mehr als ein Zustand: Beim Loslassen weiß der Code noch nicht,
ob du zu Ende warst - ein zweiter Druck innerhalb 500 ms macht daraus einen
Doppelklick. Deshalb läuft eine kleine Zustandsmaschine (FSM), die jede
Loop-Iteration abgefragt wird:

```
            Druck-Edge                 Release-Edge            Fenster (500 ms) abgelaufen
   IDLE ─────────────────► PRESSED ───────────────────► WAIT_SECOND ────────────────► IDLE
                              │   ▲                        │
                              │   └── 2. Druck-Edge ───────┘
                              │       → DOUBLE_PRESS
                              │
                              └── 600 ms gehalten → LONG_PRESS (Baukasten 3)
```

**Aufgabe:** Ergänze den FSM-Zustand im Private-Block und ersetze den Stub
von `readButtonGesture()`. Kurzdruck wird erst gemeldet, wenn das
Doppelklick-Fenster ohne zweiten Druck ablauft - danach gilt er als
bestätigt.

<details>
<summary>💡 Hinweis - welche Variablen brauchst du?</summary>

Drei Zustände (<code>IDLE, PRESSED, WAIT_SECOND</code> als <code>enum class
BtnFsm</code>), ein Merker <code>btnLongFired</code> (kommt in Baukasten 3
voll zum Tragen, verhindert aber schon jetzt, dass ein zweiter Druck nach
Long-Press falsch zählt), der Zeitstempel des Drucks und der Start des
Doppelklick-Fensters.

</details>

<details>
<summary>💡 Hinweis - woher kommt die Druckdauer?</summary>

Nicht von <code>now</code> beim Druck-Edge, sondern vom ISR-Zeitstempel
<code>pressStartMs</code>: Der Interrupt hat den <em>wahren</em> Druckbeginn
gemessen, auch wenn die Entprellung erst 40 ms später zuschlägt. Ist kein
ISR-Flag da (Sonderfall), nimm <code>now</code> als Fallback.

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

Private Data & State ergänzen:

```cpp
// Gesten-FSM: nicht-blockierend, wird jede Loop-Iteration abgefragt
enum class BtnFsm : uint8_t { IDLE, PRESSED, WAIT_SECOND };
static BtnFsm   btnFsm         = BtnFsm::IDLE;
static bool     btnLongFired   = false;      // Long-Press dieses Drucks schon gefeuert
static uint32_t btnPressStart  = 0;
static uint32_t btnWindowStart = 0;          // Start des Doppelklick-Fensters
```

`readButtonGesture()` ersetzen:

```cpp
ButtonGesture readButtonGesture() {
    const uint32_t now = millis();
    ButtonGesture gesture = ButtonGesture::NONE;

    // --- Entprellung: Wechsel gilt erst nach BUTTON_DEBOUNCE_MS stabil ---
    const bool rawPressed = (digitalRead(PIN_BUTTON) == LOW);
    if (rawPressed != btnRawLast) {
        btnRawLast     = rawPressed;
        btnRawChangeMs = now;
    }
    bool stableEdge = false;
    if (rawPressed != btnStable && (now - btnRawChangeMs) >= BUTTON_DEBOUNCE_MS) {
        btnStable  = rawPressed;
        stableEdge = true;
    }

    // Verwaistes ISR-Flag verwerfen (Druck war kuerzer als die Entprellung)
    if (btnFsm == BtnFsm::IDLE && !btnStable && !rawPressed && flagButtonEdge) {
        flagButtonEdge = false;
    }

    // --- Gesten-FSM auf Basis der stabilen Edges ---
    if (stableEdge) {
        if (btnStable) {  // Druck-Edge
            if (btnFsm == BtnFsm::WAIT_SECOND) {
                gesture      = ButtonGesture::DOUBLE_PRESS;
                btnLongFired = true;  // zweiter Druck gilt als konsumiert
            } else {
                btnLongFired = false;
            }
            btnFsm = BtnFsm::PRESSED;
            if (flagButtonEdge) {
                flagButtonEdge = false;
                btnPressStart  = pressStartMs;  // echte Haltedauer ab rawem Edge
            } else {
                btnPressStart  = now;           // Fallback: kein alter Zeitstempel
            }
        } else {          // Release-Edge
            if (btnFsm == BtnFsm::PRESSED && !btnLongFired) {
                btnFsm         = BtnFsm::WAIT_SECOND;
                btnWindowStart = now;
            } else {
                btnFsm = BtnFsm::IDLE;  // Release nach Long-Press unterdrueckt
            }
        }
    }

    // (Baukasten 3: Long-Press + Repeat-Ramp)

    // Doppelklick-Fenster abgelaufen -> einfacher Kurzdruck
    if (btnFsm == BtnFsm::WAIT_SECOND &&
        (now - btnWindowStart) >= BUTTON_DOUBLE_PRESS_MS) {
        gesture = ButtonGesture::SHORT_PRESS;
        btnFsm  = BtnFsm::IDLE;
    }

    return gesture;
}
```

</details>

**Sofort-Test.** Wieder in die `loop()`:

```cpp
void loop() {
  const ButtonGesture g = readButtonGesture();
  if (g == ButtonGesture::SHORT_PRESS)  Serial.println("[BTN] kurz");
  if (g == ButtonGesture::DOUBLE_PRESS) Serial.println("[BTN] doppelt");
  delay(2);  // Testgeruest - spaeter entfaellt auch dieses delay()
}
```

> **Check:** Ein kurzer Druck meldet `[BTN] kurz` <em>erst nach dem Loslassen
> + 0,5 s</em> (Warten auf möglichen zweiten Druck). Zwei Drücke innerhalb
> 0,5 s melden stattdessen `[BTN] doppelt`. Dass der Kurzdruck "spät" kommt,
> ist der Preis für die Doppelklick-Unterscheidung - im echten Betrieb fällt
> das nicht auf.

**3.8 GPIO-Baukasten 3: Long-Press & Repeat-Ramp**

Hältst du den Taster 600 ms, feuert `LONG_PRESS` einmalig - und danach alle
200 ms `LONG_PRESS_REPEAT`, solange du hältst (die "Wert-Ramp", mit der du
später im Menü z. B. die Lautstärke hochdrehst). Loslassen meldet dann nichts
mehr - die Geste wurde schon als Lang-Druck erkannt.

**Aufgabe:** Ergänze zwei Variablen (Repeat-Zeitstempel, Ramp-Merker), setze
den Ramp-Merker beim Druck-Edge zurück und füge die zwei Halte-Prüfungen in
`readButtonGesture()` ein.

<details>
<summary>💡 Hinweis</summary>

Beide Prüfungen brauchen dieselbe Wache: <code>btnFsm == BtnFsm::PRESSED
&amp;&amp; btnStable</code> (es wird noch gehalten). Der Unterschied:
<code>LONG_PRESS</code> feuert nur, wenn <code>!btnLongFired</code>, und
setzt danach <code>btnRampActive = true</code>; der Repeat feuert nur, wenn
diese Rampe läuft.

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

Private Data & State ergänzen:

```cpp
static uint32_t btnLastRepeatMs = 0;         // letzter LONG_PRESS_REPEAT
static bool     btnRampActive  = false;      // Wert-Ramp laeuft erst nach LONG_PRESS
```

Im Druck-Edge (nach `btnFsm = BtnFsm::PRESSED;`) ergänzen:

```cpp
            btnFsm        = BtnFsm::PRESSED;
            btnRampActive = false;   // NEU: jede neue Geste startet ohne Rampe
```

In `readButtonGesture()` anstelle der Baukasten-3-Markierung einfügen (vor
dem Doppelklick-Fenster-Check):

```cpp
    // Halten: Long-Press feuert einmalig bei Erreichen der Schwelle
    if (btnFsm == BtnFsm::PRESSED && btnStable && !btnLongFired &&
        (now - btnPressStart) >= BUTTON_LONG_PRESS_MS) {
        gesture         = ButtonGesture::LONG_PRESS;
        btnLongFired    = true;
        btnRampActive   = true;
        btnLastRepeatMs = now;
    }

    // Weiter gehalten nach Long-Press: Wert-Ramp
    if (btnFsm == BtnFsm::PRESSED && btnStable && btnRampActive &&
        (now - btnLastRepeatMs) >= BUTTON_LONG_REPEAT_MS) {
        gesture         = ButtonGesture::LONG_PRESS_REPEAT;
        btnLastRepeatMs = now;
    }
```

</details>

**Sofort-Test.** Die beiden neuen Fälle in die `loop()` ergänzen:

```cpp
  if (g == ButtonGesture::LONG_PRESS)        Serial.println("[BTN] lang");
  if (g == ButtonGesture::LONG_PRESS_REPEAT) Serial.println("[BTN] repeat");
```

> **Check:** 0,6 s halten → genau einmal `[BTN] lang`, danach im Halten
> `[BTN] repeat` alle 200 ms. Loslassen stoppt die Rampe; ein kurzer Druck
> danach zählt wieder normal.

**3.9 GPIO-Baukasten 4: Timer-Flags (40 s & 24 h)**

Zwei regelmäßige Aufgaben will die Firmware später erledigen: alle 40 s
Abfahrten abrufen, einmal am Tag nach Updates sehen. Beide Takte liefert die
ESP8266-Core-Bibliothek `Ticker`. Wichtig: Die Ticker-Callbacks laufen
außerhalb der `loop()` - sie dürfen deshalb nur ein `volatile` Flag setzen.
Die Haupt-Loop nimmt das Flag ab (*read & clear*) und entscheidet, was zu tun
ist.

**Aufgabe:** Ersetze die drei TODO-Stubs aus Baukasten 1 (`timersInit`,
`takeFetchDueFlag`, `takeOtaDueFlag`) und ergänze Flags, ISRs und
Ticker-Instanzen.

<details>
<summary>💡 Hinweis</summary>

<code>attach_ms(interval, callback)</code> meldet einen Millisekunden-Takt an
- die Intervalle stehen schon als <code>FETCH_PERIOD_MS</code>/
<code>OTA_CHECK_PERIOD_MS</code> im Header. Die <em>take</em>-Funktionen
machen genau drei Dinge: Wert lesen, Flag löschen, Wert zurückgeben.

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

Private Data & State ergänzen:

```cpp
// ISR-Flags fuer die Timer-Trigger (nimmt die Haupt-Loop ab)
static volatile bool flagFetchDue = false;
static volatile bool flagOtaDue   = false;

static void IRAM_ATTR onTimer40s();
static void IRAM_ATTR onTimer24h();

// Ticker-Instanzen (ESP8266-Core-Lib): Callbacks laufen im SYS-Timer-Kontext
// und setzen deshalb nur volatile Flags
static Ticker tickerFetch;
static Ticker tickerOta;
```

Stubs ersetzen:

```cpp
void timersInit() {
    // 40 s: regelmaessiger EFA-Abruf (Flag -> State FETCH_DISPLAY)
    tickerFetch.attach_ms(FETCH_PERIOD_MS, onTimer40s);
    // 24 h: taeglicher OTA-Check (Flag -> State CHECK_OTA)
    tickerOta.attach_ms(OTA_CHECK_PERIOD_MS, onTimer24h);
}

bool takeFetchDueFlag() {
    const bool due = flagFetchDue;
    flagFetchDue = false;
    return due;
}

bool takeOtaDueFlag() {
    const bool due = flagOtaDue;
    flagOtaDue = false;
    return due;
}
```

Im ISR-Abschnitt ergänzen:

```cpp
static void IRAM_ATTR onTimer40s() {
    // 40s-Takt: Flag fuer die Haupt-Loop (EFA-Abruf)
    flagFetchDue = true;
}

static void IRAM_ATTR onTimer24h() {
    // 24h-Takt: Flag fuer die Haupt-Loop (OTA-Check)
    flagOtaDue = true;
}
```

</details>

**Sofort-Test.** In `setup()` nach `gpioInit()` ein `timersInit();`
ergänzen, in der `loop()`:

```cpp
  if (takeFetchDueFlag()) Serial.println("[TIMER] 40s-Fetch faellig");
  if (takeOtaDueFlag())   Serial.println("[TIMER] 24h-OTA faellig"); // erst nach 24 h
```

> **Check:** Alle 40 s erscheint `[TIMER] 40s-Fetch faellig`. Die
> 24-h-Meldung siehst du heute nicht - außer du lässt das Board einen Tag
> laufen. (Auch die Gesten-Tests aus 3.7/3.8 laufen daneben weiter - die
> stören sich nicht.)

**3.10 GPIO-Baukasten 5: LDR mit EMA-Filter + Schwellen kalibrieren**

Der LDR an `A0` liefert Rohwerte 0-1023, die aber rauschen. Ein EMA-Filter
(*Exponential Moving Average*) glättet: Jeder neue Wert verschiebt den
Mittelwert nur um 1/8 der Differenz (`LDR_EMA_SHIFT = 3`). Ist kein Sensor
bestückt (`LDR_PRESENT = false`), meldet das Modul fest "hell" - du kannst
also alles ohne LDR entwickeln.

**Aufgabe:** Ergänze den Filter-Zustand und die Helper-Funktion
`ldrFiltered()`, ersetze die beiden LDR-Stubs - und ändere
`readButtonState()` auf den rohen Pegel (den braucht später der Schlaf-Wake;
entprellt liest du über `readButtonGesture()`).

<details>
<summary>💡 Hinweis</summary>

Der allererste Messwert initialisiert den Filter direkt
(<code>ldrEma = raw</code>) - sonst würde der Wert beim Einschalten sichtbar
von 0 aufsteigen. Das ADC-<code>analogRead()</code> braucht kein
<code>pinMode</code>: <code>A0</code> ist auf dem ESP8266 fest verdrahtet
(10 Bit, 0-1,0 V).

</details>

<details>
<summary>🔍 Lösung (erst nach eigenem Versuch öffnen)</summary>

Private Data & State ergänzen:

```cpp
// Aktueller Hardware-Zustand (LDR)
static int  ldrEma      = 0;     // EMA-geglätteter LDR-Rohwert (0-1023)
static bool ldrEmaValid = false; // erster Messwert initialisiert ohne Rampe

static int  ldrFiltered();
```

Die beiden LDR-Stubs ersetzen:

```cpp
int readLdrRaw() {
    // LDR in ADC-Skala (0-1023), EMA-geglättet gegen ADC-Rauschen
    return ldrFiltered();
}

uint8_t readLdrScaled() {
    // Derselbe gefilterte Wert wie readLdrRaw, auf 8 Bit skaliert (0-255)
    return ldrFiltered() >> 2;
}
```

`readButtonState()` ersetzen:

```cpp
bool readButtonState() {
    // Aktueller GPIO0-Pegel direkt (fuer nicht-ISR-Kontexte, z. B. Schlaf-Wake);
    // entprellt liest du ueber readButtonGesture()
    return digitalRead(PIN_BUTTON) == LOW;
}
```

Neuer Helper-Abschnitt am Dateiende:

```cpp
// =====================================================================
// Private Helper Functions
// =====================================================================

static int ldrFiltered() {
    if (!LDR_PRESENT) {
        // Bypass ohne Sensor (config.h): fest "hell" melden
        return LDR_ADC_MAX;
    }
    const int raw = analogRead(PIN_LDR);
    if (!ldrEmaValid) {
        ldrEma      = raw;  // erster Wert: keine Einschwing-Rampe von 0
        ldrEmaValid = true;
    } else {
        ldrEma += (raw - ldrEma) / (1 << LDR_EMA_SHIFT); // EMA, alpha = 1/2^N
    }
    return ldrEma;
}
```

</details>

**Sofort-Test & Kalibrierung.** In der `loop()` alle 250 ms den Wert
drucken und beobachten:

```cpp
  static uint32_t lastLdr = 0;
  if (millis() - lastLdr >= 250) {
    lastLdr = millis();
    Serial.printf("LDR: %d\n", readLdrRaw());
  }
```

> **Check:** Mit `LDR_PRESENT = false` steht konstant `LDR: 1023`. Zum
> Kalibrieren: `LDR_PRESENT = true` setzen, die Werte bei Raumlicht und bei
> abgedecktem Sensor notieren, und `LDR_DARK_THRESHOLD`/
> `LDR_LIGHT_THRESHOLD` in `config.h` passend eintragen (dunkler Wert plus
> Sicherheitsabstand / heller Wert minus Sicherheitsabstand).

<details>
<summary>🔍 Vergleichsstand: dein komplettes <code>gpio.cpp</code></summary>

So soll die Datei jetzt aussehen - identisch zur Referenz-Firmware:

```cpp
#include "gpio.h"
#include <Arduino.h>
#include <Ticker.h>

// =====================================================================
// Private Data & State
// =====================================================================

// ISR-Flags fuer den Taster (AGENTS.md: ISR setzt nur Flags)
static volatile bool     flagButtonEdge = false;
static volatile uint32_t pressStartMs   = 0;  // Zeitstempel des rawen Druck-Edges

// Gesten-FSM: nicht-blockierend, wird jede Loop-Iteration abgefragt
enum class BtnFsm : uint8_t { IDLE, PRESSED, WAIT_SECOND };
static BtnFsm   btnFsm         = BtnFsm::IDLE;
static bool     btnLongFired   = false;      // Long-Press dieses Drucks schon gefeuert
static uint32_t btnPressStart  = 0;
static uint32_t btnWindowStart = 0;          // Start des Doppelklick-Fensters
static uint32_t btnLastRepeatMs = 0;         // letzter LONG_PRESS_REPEAT
static bool     btnRampActive  = false;      // Wert-Ramp laeuft erst nach LONG_PRESS

// Entprellung: roher Pin vs. stabiler Zustand (BUTTON_DEBOUNCE_MS)
static bool     btnRawLast     = false;
static bool     btnStable      = false;
static uint32_t btnRawChangeMs = 0;

static void IRAM_ATTR onButtonPressed();

// ISR-Flags fuer die Timer-Trigger (nimmt die Haupt-Loop ab)
static volatile bool flagFetchDue = false;
static volatile bool flagOtaDue = false;

static void IRAM_ATTR onTimer40s();
static void IRAM_ATTR onTimer24h();

// Ticker-Instanzen (ESP8266-Core-Lib): Callbacks laufen im SYS-Timer-Kontext
// und setzen deshalb nur volatile Flags
static Ticker tickerFetch;
static Ticker tickerOta;

// Aktueller Hardware-Zustand (LDR)
static int  ldrEma      = 0;     // EMA-geglätteter LDR-Rohwert (0-1023)
static bool ldrEmaValid = false; // erster Messwert initialisiert ohne Rampe

static int  ldrFiltered();

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool gpioInit() {
    // Taster: GPIO0 gegen GND, Pull-up -> gedrueckt = LOW;
    // Interrupt (FALLING = Druck): ISR setzt nur Flags
    pinMode(PIN_BUTTON, INPUT_PULLUP);
    attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButtonPressed, FALLING);

    // Buzzer (PIN_BUZZER/GPIO4) gehoert dem Audio-Modul (audioInit).
    // LDR an A0: Festbelegung des ESP8266 (10 Bit, 0-1,0 V) - kein pinMode
    // noetig; readLdrRaw()/readLdrScaled() lesen ueber den EMA-Filter.

    // Backlight (PIN_BL) bewusst NICHT anfassen: das Display-Modul besitzt es.

    return true;
}

void timersInit() {
    // 40 s: regelmaessiger EFA-Abruf (Flag -> State FETCH_DISPLAY)
    tickerFetch.attach_ms(FETCH_PERIOD_MS, onTimer40s);
    // 24 h: taeglicher OTA-Check (Flag -> State CHECK_OTA)
    tickerOta.attach_ms(OTA_CHECK_PERIOD_MS, onTimer24h);
}

bool takeFetchDueFlag() {
    const bool due = flagFetchDue;
    flagFetchDue = false;
    return due;
}

bool takeOtaDueFlag() {
    const bool due = flagOtaDue;
    flagOtaDue = false;
    return due;
}

ButtonGesture readButtonGesture() {
    const uint32_t now = millis();
    ButtonGesture gesture = ButtonGesture::NONE;

    // --- Entprellung: Wechsel gilt erst nach BUTTON_DEBOUNCE_MS stabil ---
    const bool rawPressed = (digitalRead(PIN_BUTTON) == LOW);
    if (rawPressed != btnRawLast) {
        btnRawLast     = rawPressed;
        btnRawChangeMs = now;
    }
    bool stableEdge = false;
    if (rawPressed != btnStable && (now - btnRawChangeMs) >= BUTTON_DEBOUNCE_MS) {
        btnStable  = rawPressed;
        stableEdge = true;
    }

    // Verwaistes ISR-Flag verwerfen (Druck war kuerzer als die Entprellung)
    if (btnFsm == BtnFsm::IDLE && !btnStable && !rawPressed && flagButtonEdge) {
        flagButtonEdge = false;
    }

    // --- Gesten-FSM auf Basis der stabilen Edges ---
    if (stableEdge) {
        if (btnStable) {  // Druck-Edge
            if (btnFsm == BtnFsm::WAIT_SECOND) {
                gesture      = ButtonGesture::DOUBLE_PRESS;
                btnLongFired = true;  // zweiter Druck gilt als konsumiert
            } else {
                btnLongFired = false;
            }
            btnFsm        = BtnFsm::PRESSED;
            btnRampActive = false;
            if (flagButtonEdge) {
                flagButtonEdge = false;
                btnPressStart  = pressStartMs;  // echte Haltedauer ab rawem Edge
            } else {
                btnPressStart  = now;           // Fallback: kein alter Zeitstempel
            }
        } else {          // Release-Edge
            if (btnFsm == BtnFsm::PRESSED && !btnLongFired) {
                btnFsm         = BtnFsm::WAIT_SECOND;
                btnWindowStart = now;
            } else {
                btnFsm = BtnFsm::IDLE;  // Release nach Long-Press unterdrueckt
            }
        }
    }

    // Halten: Long-Press feuert einmalig bei Erreichen der Schwelle
    if (btnFsm == BtnFsm::PRESSED && btnStable && !btnLongFired &&
        (now - btnPressStart) >= BUTTON_LONG_PRESS_MS) {
        gesture         = ButtonGesture::LONG_PRESS;
        btnLongFired    = true;
        btnRampActive   = true;
        btnLastRepeatMs = now;
    }

    // Weiter gehalten nach Long-Press: Wert-Ramp
    if (btnFsm == BtnFsm::PRESSED && btnStable && btnRampActive &&
        (now - btnLastRepeatMs) >= BUTTON_LONG_REPEAT_MS) {
        gesture         = ButtonGesture::LONG_PRESS_REPEAT;
        btnLastRepeatMs = now;
    }

    // Doppelklick-Fenster abgelaufen -> einfacher Kurzdruck
    if (btnFsm == BtnFsm::WAIT_SECOND &&
        (now - btnWindowStart) >= BUTTON_DOUBLE_PRESS_MS) {
        gesture = ButtonGesture::SHORT_PRESS;
        btnFsm  = BtnFsm::IDLE;
    }

    return gesture;
}

bool readButtonState() {
    // Aktueller GPIO0-Pegel direkt (fuer nicht-ISR-Kontexte, z.B. Schlaf-Wake)
    return digitalRead(PIN_BUTTON) == LOW;
}

int readLdrRaw() {
    // LDR in ADC-Skala (0-1023), EMA-geglättet gegen ADC-Rauschen
    return ldrFiltered();
}

uint8_t readLdrScaled() {
    // Derselbe gefilterte Wert wie readLdrRaw, auf 8 Bit skaliert (0-255)
    return ldrFiltered() >> 2;
}

// =====================================================================
// Interrupt Service Routines (Private)
// =====================================================================

static void IRAM_ATTR onButtonPressed() {
    // AGENTS.md: ISR moeglichst kurz - nur Flag + Zeitstempel
    pressStartMs   = millis();
    flagButtonEdge = true;
}

static void IRAM_ATTR onTimer40s() {
    // 40s-Takt: Flag fuer die Haupt-Loop (EFA-Abruf)
    flagFetchDue = true;
}

static void IRAM_ATTR onTimer24h() {
    // 24h-Takt: Flag fuer die Haupt-Loop (OTA-Check)
    flagOtaDue = true;
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static int ldrFiltered() {
    if (!LDR_PRESENT) {
        // Bypass ohne Sensor (config.h): fest "hell" melden
        return LDR_ADC_MAX;
    }
    const int raw = analogRead(PIN_LDR);
    if (!ldrEmaValid) {
        ldrEma      = raw;  // erster Wert: keine Einschwing-Rampe von 0
        ldrEmaValid = true;
    } else {
        ldrEma += (raw - ldrEma) / (1 << LDR_EMA_SHIFT); // EMA, alpha = 1/2^N
    }
    return ldrEma;
}
```

</details>

**3.11 Audio-Baukasten 1: Ton an & aus (Beep)**

Das Audio-Modul erzeugt Töne auf dem passiven Piezo an `GPIO4` - per
`startWaveform()` ("Pro-Pin-Waveform" des ESP8266-Cores) statt `tone()`:
Damit sind Frequenz *und* Duty-Cycle (= Lautstärke) pro Pin einstellbar, ohne
das spätere Backlight-PWM zu stören. Auch hier steht der Header als
Schnittstelle vollständig.

`audio.h`:

```cpp
#pragma once
#include <Arduino.h>
#include "types.h"

// =====================================================================
// Audio Feedback Module (Piezo Buzzer)
//
// Responsibilities:
// - Tone output: beeps, melodies, alarm pattern (pure sound generation)
// - User interaction feedback (button presses)
// - Non-blocking playback state machine (audioUpdate)
// =====================================================================

/** Initialize audio subsystem (GPIO4 fuer PWM-Ton-Ausgabe) */
bool audioInit();

/**
 * Update audio state machine
 * - Handles tone completion, advances through melodies
 * - Must be called every loop iteration
 */
void audioUpdate();

/**
 * Stop the current tone immediately without touching melody/beep state
 * - Fuer blockierende Phasen (Fetch/OTA), in denen audioUpdate() nicht laufen kann
 */
void audioPauseTone();

/** Stop everything: tone, melody and pending beep */
void audioStop();

/** Generate a beep for user feedback (non-blocking) */
void audioPlayBeep(uint16_t frequency, uint32_t duration);

/** Play a melody pattern (array of tone, duration pairs), non-blocking */
void audioPlayMelody(const uint16_t pattern[][2], size_t length);

/**
 * Play a named sound from the SoundId vocabulary (types.h)
 * - SOUND_ALARM loopt bis audioStop() (Steuerung durch das alarm-Modul)
 */
void audioPlaySound(SoundId id);

// Audio state constants
constexpr uint16_t ALERT_FREQ_HIGH    = 2000;  // Hz for warning tones
constexpr uint16_t ALERT_FREQ_LOW     = 1200;  // Hz for info tones
constexpr uint16_t AUDIO_BOOT_BEEP_MS = 80;    // kurzer Testton bei audioInit
```

**Aufgabe (Baukasten 1):** Lege `src/audio.cpp` an mit: `audioInit()`,
`audioPlayBeep()`, `audioUpdate()` (schaltet den Beep nach Ablauf aus) und
den Ton-Helfern `startTone()`/`stopTone()`. Melodien und das Sound-Vokabular
kommen in Baukasten 2 (Stubs mit `TODO`).

<details>
<summary>💡 Hinweis - wie entsteht der Ton?</summary>

<code>startWaveform(pin, highUs, lowUs)</code> schaltet den Pin mit deiner
Periodenzeit: <code>periodUs = 1.000.000 / Frequenz</code>, der HIGH-Anteil
ergibt sich aus der Lautstärke (<code>ctx.volume</code> % von
<code>periodUs</code>, gedeckelt bei <code>AUDIO_VOLUME_MAX</code>). Bei
Lautstärke 0 oder unmöglichen Dutys: Ton aus. Das <code>extern AppContext
ctx;</code> holt den geteilten Zustand - definiert wird <code>ctx</code> in
<code>main.cpp</code>.

</details>

<details>
<summary>💡 Hinweis - warum nicht einfach delay()?</summary>

<code>audioPlayBeep()</code> merkt sich nur den Endzeitpunkt
(<code>beepUntilMs</code>) und startet den Ton. Das Abschalten macht
<code>audioUpdate()</code> bei jedem Loop-Durchlauf - die Firmware bleibt die
ganze Zeit bedienbar. Blokkierendes <code>tone(freq, dur)</code> würde
<code>loop()</code> für die Tondauer einfrieren.

</details>

<details>
<summary>🔍 Lösung (audio.cpp nach Baukasten 1)</summary>

```cpp
#include "audio.h"
#include <Arduino.h>
#include <core_esp8266_waveform.h> // startWaveform/stopWaveform (pro-Pin-Frequenz)
#include "config.h"     // PIN_BUZZER
#include "types.h"

// Lautstaerke lebt im AppContext (ctx.volume) - das Audio-Modul ist
// reiner Ton-Generator, die Alarm-Policy liegt spaeter im alarm-Modul
extern AppContext ctx;

// =====================================================================
// Private Data & State
// =====================================================================

static uint32_t beepUntilMs = 0;  // 0 = kein Beep aktiv
static bool     toneActive  = false;

// =====================================================================
// Forward Declarations for Helper Functions
// =====================================================================

static void startTone(uint16_t frequency);
static void stopTone();

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool audioInit() {
    // GPIO4 fuer PWM-Ton-Ausgabe (pinMode ist idempotent)
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);
    return true;
}

void audioUpdate() {
    // Beep abgelaufen -> Ton aus (Melodien kommen in Baukasten 2)
    const uint32_t now = millis();
    if (beepUntilMs != 0 && static_cast<int32_t>(now - beepUntilMs) >= 0) {
        beepUntilMs = 0;
        stopTone();
    }
}

void audioPauseTone() {
    // Ton sofort aus (Baukasten 2: Melodie-/Beep-Zustand schonen)
    stopTone();
}

void audioStop() {
    // Ton UND Beep beenden (Baukasten 2: + Melodie)
    beepUntilMs = 0;
    stopTone();
}

void audioPlayBeep(uint16_t frequency, uint32_t duration) {
    beepUntilMs = millis() + duration;
    startTone(frequency);
}

void audioPlayMelody(const uint16_t pattern[][2], size_t length) {
    (void)pattern;
    (void)length;  // TODO Baukasten 2: Melodie-Engine
}

void audioPlaySound(SoundId id) {
    (void)id;      // TODO Baukasten 2: Vokabular aus types.h
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static void startTone(uint16_t frequency) {
    if (frequency == 0) {
        stopTone();
        return;
    }
    // Pro-Pin-Waveform statt tone()/analogWrite: Frequenz UND Duty (=
    // Lautstaerke) pro Pin einstellbar; analogWriteFreq waere global und
    // wuerde das Backlight-PWM (PIN_BL) mitverstellen.
    const int vol = constrain(static_cast<int>(ctx.volume), 0, AUDIO_VOLUME_MAX);
    if (vol == 0) {
        stopTone();
        return;
    }

    const uint32_t periodUs = 1000000UL / frequency;
    const uint32_t highUs   = (periodUs * static_cast<uint32_t>(vol)) / 100UL;
    if (highUs == 0 || highUs >= periodUs) {
        stopTone();
        return;
    }

    stopTone();
    startWaveform(PIN_BUZZER, highUs, periodUs - highUs);
    toneActive = true;
}

static void stopTone() {
    if (toneActive) {
        stopWaveform(PIN_BUZZER);
        toneActive = false;
    }
    digitalWrite(PIN_BUZZER, LOW);
}
```

</details>

**Sofort-Test.** In `setup()` nach `gpioInit()`: `audioInit();`. In der
`loop()` zuerst immer `audioUpdate();`, dann der Test:

```cpp
void loop() {
  audioUpdate();  // IMMER zuerst: schaltet Beeps (spaeter Melodien) weiter

  const ButtonGesture g = readButtonGesture();
  if (g == ButtonGesture::SHORT_PRESS) {
    Serial.println("[BTN] kurz - beep");
    audioPlayBeep(ALERT_FREQ_LOW, 50);
  }
}
```

> **Check:** Kurzer Druck → kurzer Piepton. Probiere auch `ctx.volume` in
> `main.cpp` auf 10 oder 25 zu setzen (neu flashen) - der Ton wird leiser.
> Und: Der Ton endet von selbst, obwohl nirgends ein `delay()` steht.

**3.12 Audio-Baukasten 2: Melodie-Engine & Sound-Vokabular**

Eine Melodie ist ein Array aus `{Frequenz, Dauer}`-Paaren; `0` als Frequenz
ist eine Pause. Der Ablauf: `audioPlayMelody()` startet nur - das
Weiterschalten der Noten macht `audioUpdate()` in jeder Loop-Iteration.
`SOUND_ALARM` ist ein Loop-Muster: Es wiederholt sich, bis `audioStop()` es
beendet (steuert später das Alarm-Modul). Das Sound-Vokabular aus `types.h`
mappt dann eine `SoundId` auf Beep oder Muster - eine Stelle, die Sounds
definiert.

**Aufgabe:** Ersetze die drei TODO-Stubs und die Minimal-Zustände aus
Baukasten 1 durch die komplette Ton-Engine. Danach ist dein `audio.cpp`
fertig und identisch zur Referenz.

<details>
<summary>💡 Hinweis - der Melodie-Zustand</summary>

Du brauchst: einen Zeiger auf das laufende Muster
(<code>activeMelody</code>) und seine Länge, den Noten-Index, das Ende der
aktuellen Note (<code>noteEndMs</code>) sowie das
<code>melodyLoop</code>-Flag (Alarm). Ausgaben schützt
<code>audioPlayBeep()</code> mit <code>if (audioState.melodyActive)
return;</code> - eine laufende Melodie (z. B. Alarm) hat Vorrang vor
Klick-Beeps.

</details>

<details>
<summary>🔍 Lösung (audio.cpp komplett - Referenzstand)</summary>

```cpp
#include "audio.h"
#include <Arduino.h>
#include <core_esp8266_waveform.h> // startWaveform/stopWaveform (pro-Pin-Frequenz)
#include "config.h"     // PIN_BUZZER
#include "types.h"

// Lautstaerke lebt im AppContext (ctx.volume) - das Audio-Modul ist
// reiner Ton-Generator, die Alarm-Policy liegt spaeter im alarm-Modul
extern AppContext ctx;

// =====================================================================
// Private Data & State
// =====================================================================

// Alarm-Muster: Doppelton + Tiefton + Pause
static const uint16_t ALARM_PATTERN[][2] = {
  { ALERT_FREQ_HIGH, 150 },
  { ALERT_FREQ_HIGH, 150 },
  { ALERT_FREQ_LOW,  300 },
  { 0,               400 },  // 0 = Pause
};
constexpr size_t ALARM_PATTERN_LEN =
    sizeof(ALARM_PATTERN) / sizeof(ALARM_PATTERN[0]);

// Start-Melodie: kurze aufsteigende Dreiklang-Fanfare
static const uint16_t STARTUP_MELODY[][2] = {
  { 523, 110 },  // C5
  { 659, 110 },  // E5
  { 784, 200 },  // G5
};
constexpr size_t STARTUP_MELODY_LEN =
    sizeof(STARTUP_MELODY) / sizeof(STARTUP_MELODY[0]);

// Aktueller Audio-Zustand
static struct {
    bool     melodyActive;
    bool     melodyLoop;    // Muster endlos wiederholen (Alarm) bis audioStop()
    size_t   melodyIndex;
    uint32_t noteEndMs;     // Ende der laufenden Note (millis-Basis)
    uint32_t beepUntilMs;   // 0 = kein Beep aktiv
} audioState = {
    .melodyActive = false,
    .melodyLoop = false,
    .melodyIndex = 0,
    .noteEndMs = 0,
    .beepUntilMs = 0,
};

// Laufende Melodie (Zeiger auf {Frequenz, Dauer}-Paare)
static const uint16_t (*activeMelody)[2] = nullptr;
static size_t activeMelodyLength = 0;

// Laeuft aktuell ein startWaveform-Ton auf dem Buzzer?
static bool toneActive = false;

// =====================================================================
// Forward Declarations for Helper Functions
// =====================================================================

static void startTone(uint16_t frequency);
static void stopTone();
static void playNextMelodyNote();
static void startMelody(const uint16_t pattern[][2], size_t length, bool loop);

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool audioInit() {
    // GPIO4 fuer PWM-Ton-Ausgabe (pinMode ist idempotent)
    pinMode(PIN_BUZZER, OUTPUT);
    digitalWrite(PIN_BUZZER, LOW);
    return true;
}

void audioUpdate() {
    const uint32_t now = millis();

    // 1) Beep abgelaufen -> Ton aus (sofern keine Melodie laeuft)
    if (audioState.beepUntilMs != 0 &&
        static_cast<int32_t>(now - audioState.beepUntilMs) >= 0) {
        audioState.beepUntilMs = 0;
        if (!audioState.melodyActive) stopTone();
    }

    // 2) Melodie weiterschalten, sobald die aktuelle Note abgelaufen ist;
    //    einmalige Melodien enden selbst, Loop-Muster (Alarm) laufen bis
    //    audioStop()
    if (audioState.melodyActive &&
        static_cast<int32_t>(now - audioState.noteEndMs) >= 0) {
        if (audioState.melodyIndex >= activeMelodyLength) {
            if (audioState.melodyLoop) {
                audioState.melodyIndex = 0; // Muster von vorn
                playNextMelodyNote();
            } else {
                stopTone();
                audioState.melodyActive = false;
            }
        } else {
            playNextMelodyNote();
        }
    }
}

void audioPauseTone() {
    // Ton sofort aus, Melodie-/Beep-Zustand bleibt erhalten
    stopTone();
}

void audioStop() {
    // Ton UND Melodie vollstaendig beenden
    stopTone();
    audioState.melodyActive = false;
    audioState.beepUntilMs  = 0;
}

void audioPlayBeep(uint16_t frequency, uint32_t duration) {
    if (audioState.melodyActive) return; // laufende Melodie (z.B. Alarm) hat Vorrang
    audioState.beepUntilMs = millis() + duration;
    startTone(frequency);
}

void audioPlayMelody(const uint16_t pattern[][2], size_t length) {
    startMelody(pattern, length, false);
}

void audioPlaySound(SoundId id) {
    // Vokabular aus types.h: eine Stelle, die Sounds definiert
    switch (id) {
        case SOUND_CLICK:    audioPlayBeep(ALERT_FREQ_LOW, 50);   break;
        case SOUND_LONG_ACK: audioPlayBeep(ALERT_FREQ_HIGH, 100); break;
        case SOUND_ALARM:    startMelody(ALARM_PATTERN, ALARM_PATTERN_LEN, true); break;
        case SOUND_START:    audioPlayMelody(STARTUP_MELODY, STARTUP_MELODY_LEN); break;
        default:             break; // SOUND_NONE = still
    }
}

// =====================================================================
// Private Helper Functions
// =====================================================================

static void startTone(uint16_t frequency) {
    if (frequency == 0) {
        stopTone();
        return;
    }
    // Pro-Pin-Waveform statt tone()/analogWrite: Frequenz UND Duty (=
    // Lautstaerke) pro Pin einstellbar; analogWriteFreq waere global und
    // wuerde das Backlight-PWM (PIN_BL) mitverstellen.
    const int vol = constrain(static_cast<int>(ctx.volume), 0, AUDIO_VOLUME_MAX);
    if (vol == 0) {
        stopTone();
        return;
    }

    const uint32_t periodUs = 1000000UL / frequency;
    const uint32_t highUs   = (periodUs * static_cast<uint32_t>(vol)) / 100UL;
    if (highUs == 0 || highUs >= periodUs) {
        stopTone();
        return;
    }

    stopTone();
    startWaveform(PIN_BUZZER, highUs, periodUs - highUs);
    toneActive = true;
}

static void stopTone() {
    if (toneActive) {
        stopWaveform(PIN_BUZZER);
        toneActive = false;
    }
    digitalWrite(PIN_BUZZER, LOW);
}

static void playNextMelodyNote() {
    if (!audioState.melodyActive ||
        audioState.melodyIndex >= activeMelodyLength) {
        return;
    }
    const uint16_t* note = activeMelody[audioState.melodyIndex];
    ++audioState.melodyIndex;
    if (note[0] == 0) stopTone(); // Pause
    else              startTone(note[0]);
    audioState.noteEndMs = millis() + note[1];
}

static void startMelody(const uint16_t pattern[][2], size_t length, bool loop) {
    activeMelody            = pattern;
    activeMelodyLength      = length;
    audioState.melodyActive = true;
    audioState.melodyLoop   = loop;
    audioState.melodyIndex  = 0;
    playNextMelodyNote();
}
```

</details>

> **Check:** `pio run` läuft ohne Warnung zu ungenutzten Parametern - alle
> drei Stubs sind jetzt echt. Die Sounds testet der finale Haupttest in 3.13.

**3.13 Finale: Test-main für alles + Commit & Tag**

Beide Module sind fertig. Jetzt kommt der Gesamttest in `src/main.cpp`:
Gesten erzeugen Sounds, die Timer-Flags kommen, der LDR-Wert läuft mit. Das
ist auch das erste Mal, dass die Module *zusammen* über `ctx` und `types.h`
spielen - genau so bleibt es in der Firmware.

**Aufgabe:** Ersetze dein Testgerüst durch das finale Haupttest-Programm und
arbeite die erwarteten Beobachtungen ab.

<details>
<summary>🔍 Lösung (src/main.cpp - erst nach eigenem Versuch öffnen)</summary>

```cpp
#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "audio.h"

AppContext ctx;   // Laufzeit-Kontext (audio liest ctx.volume)

void setup() {
  Serial.begin(115200);
  gpioInit();
  timersInit();
  audioInit();
  Serial.println("[BOOT] HW-Test bereit");
}

void loop() {
  audioUpdate();  // IMMER aufrufen: schaltet Beeps/Melodien weiter

  const ButtonGesture g = readButtonGesture();
  switch (g) {
    case ButtonGesture::SHORT_PRESS:
      Serial.println("[BTN] kurz");    audioPlaySound(SOUND_CLICK);    break;
    case ButtonGesture::DOUBLE_PRESS:
      Serial.println("[BTN] doppelt"); audioPlaySound(SOUND_START);    break;
    case ButtonGesture::LONG_PRESS:
      Serial.println("[BTN] lang");    audioPlaySound(SOUND_LONG_ACK); break;
    case ButtonGesture::LONG_PRESS_REPEAT:
      Serial.println("[BTN] Repeat");  break;
    default: break;
  }

  if (takeFetchDueFlag()) Serial.println("[TIMER] 40s-Fetch faellig");
  if (takeOtaDueFlag())   Serial.println("[TIMER] 24h-OTA faellig"); // erst nach 24 h

  Serial.printf("LDR: %d\n", readLdrRaw());
  delay(10);
}
```

</details>

Erwartet im Seriell-Monitor:
- LDR-Wert ändert sich mit dem Licht (bei `LDR_PRESENT = false` konstant 1023)
- kurzer Druck → „[BTN] kurz" + Klick-Ton (erst nach dem Loslassen, wegen
  Doppelklick-Fenster)
- zweiter Druck innerhalb 0,5 s → „[BTN] doppelt" + Fanfare
- 0,6 s halten → „[BTN] lang" + Bestätigungston
- alle 40 s → „[TIMER] 40s-Fetch faellig"

**3.14 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: HW-Test - gpio/audio-Module, LDR, Gesten-FSM, Timer-Flags"
git tag T03_01
git push
git push --tags
```

> Der Tag `T03_01` markiert den fertigen Zwischenstand von Schritt 3.
> `TXX_YY`: XX = Schritt, YY = laufende Nummer.

**Checkliste „geschafft"**
- [ ] `types.h` (Teil 1) in drei kleinen Schritten angelegt: SoundId,
      ButtonGesture, AppContext (erst mal nur `volume`)
- [ ] `gpio.h`/`gpio.cpp` in fünf Baukästen fertig: ISR, Entprellung,
      Gesten-FSM, EMA-LDR und Ticker-Flags
- [ ] `audio.h`/`audio.cpp` in zwei Baukästen fertig, nicht-blockierend
      (`audioUpdate()` im Loop)
- [ ] jeder Baukasten direkt im Seriell-Monitor geprüft (roh vs. entprellt,
      kurz/doppelt/lang/repeat, 40-s-Flag, LDR-Wert)
- [ ] Kurz/Doppelt/Lang erzeugen die richtigen Meldungen und Töne
- [ ] 40-s-Timer-Flag kommt regelmäßig
- [ ] Commit + Tag `T03_01` gesetzt und gepusht

### 4. Display - LovyanGFX, Grundfunktionen & statisches Design

**Ziel:** das ST7789-Display (170×320) zum Laufen bringen - Panel-Init,
Backlight-Dimming, Boot-Checkliste, Status- und Fehlerbilder über das echte
`display_manager`-Modul, plus die vektorbasierten Symbole aus
`display_figures`. Auch dieses Modul bleibt 1:1 in der Firmware.

**Voraussetzungen**
- Schritt 3 abgeschlossen (`gpio` liefert `readLdrRaw()`)
- Display verdrahtet laut README („Verdrahtung") - SCK/D5, MOSI/D7, CS/D8,
  DC/D0, BL/D1

**4.1 LovyanGFX in `platformio.ini` einbinden**

```ini
[env:esp8266]
platform = espressif8266
board = nodemcuv2
framework = arduino
monitor_speed = 115200

lib_deps =
    lovyan03/LovyanGFX@^1.2.7
```

> **Warum LovyanGFX?** Schneller SPI-Treiber für ST7789, gute Fonts, Sprites
> und Software-Dimming - die Referenz-Firmware nutzt dieselbe Bibliothek.

**4.2 Display-Abschnitt in `config.h` ergänzen**

CS/DC/BL hast du in 2.4 schon eingetragen - hier kommen SPI, Reset und die
Panel-Geometrie dazu (Werte wie in der Referenz):

```cpp
// ===== Display (ST7789 170x320, SPI) =====
// SPI-Bus (HW-SPI, fest)
constexpr int PIN_SCK  = 14; // D5 (fest)
constexpr int PIN_MOSI = 13; // D7 (fest)
constexpr int PIN_MISO = -1; // nicht beschaltet (kein MISO noetig)
constexpr int PIN_DC   = 16; // D0 (D/C; digital genuegt - GPIO16 kann kein PWM)
constexpr int PIN_CS   = 15; // D8
constexpr int PIN_RST  = -1; // RES am HW-RST (kein eigener GPIO)
constexpr int PIN_BL   = 5;  // D1 (Backlight; GPIO5 ist PWM-faehig -> Dimmen)
constexpr int BL_PWM_MAX = 255; // Duty-Skala (analogWriteRange)
constexpr int PIN_GPIO12_FREE = 12; // D6 (nach SPI-Init freigeben)

// SPI-Takt (8 MHz stabil fuer Dupont-Verdrahtung)
constexpr int TFT_SPI_FREQ = 8000000;

// Panel-Geometrie (Treiber 240x320, sichtbar 170x320)
constexpr int TFT_MEM_WIDTH  = 240;
constexpr int TFT_MEM_HEIGHT = 320;
constexpr int TFT_WIDTH      = 170;
constexpr int TFT_HEIGHT     = 320;
constexpr int TFT_OFFSET_X   = 35;
constexpr int TFT_OFFSET_Y   = 0;
constexpr bool TFT_INVERT    = true;
constexpr bool TFT_RGB_ORDER = false;
constexpr int TFT_ROTATION   = 1; // Querformat
```

**4.3 `types.h` ergänzen (Teil 2): Fehler-Bitmaske & Checkliste**

Das Display zeigt Fehler als Bitmaske und die Boot-Prüfung als Checkliste -
die zugehörigen Typen leben in `types.h`:

```cpp
// =====================================================================
// BITMASKEN FÜR SYSTEMFEHLER (mehrere Fehler gleichzeitig kombinierbar)
// =====================================================================
using ErrorCode = uint16_t;

enum ErrorFlag : ErrorCode {
  NO_ERR      = 0,
  GPIO_ERR    = (1 << 0),
  DISPLAY_ERR = (1 << 1),
  WIFI_ERR    = (1 << 2),
  TIME_ERR    = (1 << 3),
  OTA_ERR     = (1 << 4),
  EFA_ERR     = (1 << 5),
  AUDIO_ERR   = (1 << 6),
  SYS_ERR     = (1 << 7)
};

// =====================================================================
// BOOT-CHECKLISTE (Anzeige-Zustand einer Pruefzeile)
// =====================================================================
enum class CheckState : uint8_t {
  PENDING,  // offener Kreis
  RUNNING,  // gestrichelter Kreis (aktueller Schritt)
  PASS,     // gruennes Haken-Symbol
  FAIL      // rotes X-Symbol
};

struct CheckItem {
  const char* label;
  CheckState  state;
};
```

Und der `AppContext` aus Teil 1c wächst: Das Dimmen in 4.7 braucht den
Nutzer-Faktor, mit dem du die Helligkeit später im Menü verstellst
(Schrittweite +0,10). Ersetze die struct-Definition (und ihren
Wachstums-Kommentar) durch:

```cpp
// =====================================================================
// LAUFZEIT-KONTEXT (der eine shared State zwischen den Modulen)
// =====================================================================
struct AppContext {
  uint8_t volume = 50;              // 0 .. AUDIO_VOLUME_MAX (Schritt +5)
  float   brightnessFactor = 1.00f; // 0.00 .. 1.00 (Schritt +0.10 im Menue)
};

// Dieses Struct waechst weiter: currentPage & alertEnabled kommen mit
// dem UI (Schritt 5).
```

> Warum schon hier? `displayApplyBrightness(readLdrRaw(),
> ctx.brightnessFactor)` im Test 4.7 liest den Faktor aus dem Kontext - so
> bleibt die Helligkeits-Einstellung an einem Ort, sobald sie im Menü
> verstellbar wird (Schritt 7).

**4.4 Display-Modul: `include/display_manager.h`**

Die Palette (alle `COL_*`-Farben) und die Modul-Schnittstelle:

```cpp
// display_manager.h
#pragma once
#include <LovyanGFX.hpp>
#include "types.h"

// =====================================================================
// BASIS-FARBEN (RGB565) - Display-Palette
// =====================================================================
constexpr uint16_t COL_BLACK    = 0x0000;
constexpr uint16_t COL_WHITE    = 0xFFFF;
constexpr uint16_t COL_RED      = 0xF800;
constexpr uint16_t COL_GREEN    = 0x07E0;
constexpr uint16_t COL_BLUE     = 0x001F;
constexpr uint16_t COL_YELLOW   = 0xFFE0;
constexpr uint16_t COL_ORANGE   = 0xFD20; // Verspaetung ab +3 min
constexpr uint16_t COL_CYAN     = 0x07FF;
constexpr uint16_t COL_MAGENTA  = 0xF81F;
constexpr uint16_t COL_GREY     = 0xC618; // helles Grau (sekundaere Werte)
constexpr uint16_t COL_HIGHLIGHT = 0x1905; // dunkles Grau (aktive Zeile)

// DFI-Palette des Abfahrts-Boards
constexpr uint16_t COL_DFI_BG      = 0x18EB; // tiefes DFI-Dunkelblau
constexpr uint16_t COL_DFI_DIVIDER = 0x5B33; // Trennlinie zwischen Zeilen
constexpr uint16_t COL_BUS_BLUE    = 0x03B9; // VVS Bus-Blau (Linien-Badge)
constexpr uint16_t COL_S2_RED      = 0xE8E4; // VVS S-Bahn-Rot (Linien-Badge)
constexpr uint16_t COL_LIVE_GRN    = 0x6F53; // Echtzeit-Gruen (< 5 min)

// Gemeinsame Kopfzeile der Vollbild-Seiten (Board & Boot-Checkliste)
constexpr int      HEADER_H  = 22;
constexpr uint16_t HEADER_BG = 0x1947;

bool displayInit();                                    // SPI + ST7789 + Startbildschirm
void displaySetPower(bool powerOn);                    // Backlight aus/ein (PIN_BL)
void displayApplyBrightness(int ldrRaw, float factor); // LDR + Faktor -> PWM-Duty
void displayRenderActivePage(const AppContext& ctx);   // Seiten-Weiche (Schritt 5)
void displayShowStatus(const char* title, const char* sub); // Lade-/Statusbild
void displayShowError(ErrorCode error);                // gesetzte ErrorFlags als Text
void displayRenderChecklist(const char* title, const CheckItem* items,
                            uint8_t count, uint8_t activeIndex); // Boot-Checkliste
void displaySetFetching(bool active);                  // Fetch-Punkt im Header

lgfx::LGFXBase& displayPanel();                        // Zeichenfläche für display_figures
```

**4.5 `src/display_manager.cpp` - Panel, Backlight, Checkliste, Fehlerbild**

```cpp
#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "config.h"
#include "display_manager.h"
#include "display_figures.h"

// =====================================================================
// Display Manager (ST7789 170x320 via LovyanGFX) - Fassade des Moduls:
// Panel-Init, Backlight/Dimmen, Boot-Checkliste, Fehlerbild. Die
// Seiten-Renderer (Abfahrts-Board, Menü) folgen in Schritt 5.
// =====================================================================

// Panel-Konfiguration (ST7789 170x320) - Werte aus config.h
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  LGFX() {
    auto b = _bus.config();      // SPI-Bus
    b.pin_sclk   = PIN_SCK;
    b.pin_mosi   = PIN_MOSI;
    b.pin_miso   = PIN_MISO;
    b.pin_dc     = PIN_DC;
    b.freq_write = TFT_SPI_FREQ;
    _bus.config(b);
    _panel.setBus(&_bus);

    auto p = _panel.config();    // Panel
    p.pin_cs        = PIN_CS;
    p.pin_rst       = PIN_RST;
    p.memory_width  = TFT_MEM_WIDTH;
    p.memory_height = TFT_MEM_HEIGHT;
    p.panel_width   = TFT_WIDTH;
    p.panel_height  = TFT_HEIGHT;
    p.offset_x      = TFT_OFFSET_X;
    p.offset_y      = TFT_OFFSET_Y;
    p.invert        = TFT_INVERT;
    p.rgb_order     = TFT_RGB_ORDER;
    _panel.config(p);
    setPanel(&_panel);
  }
};
LGFX tft;

// Redraw-Marker der Seiten (Schritt 5; Definitionen stehen schon hier)
bool    boardDrawnOnce = false;
bool    menuDrawnOnce  = false;
uint8_t lastScrollOff  = 0;
uint8_t lastSelected   = 255;
bool    fwDrawnOnce    = false;
uint8_t lastFwCursor   = 255;

// Checklisten-Zustand (Teil-Redraw der Boot-Pruefzeilen)
static bool       checklistDrawnOnce  = false;
static uint8_t    lastChecklistActive = 255;
static uint8_t    lastChecklistCount  = 0;
static CheckState lastChecklistStates[8]; // reicht fuer bis zu 8 Boot-Checks

bool displayInit() {
  analogWriteRange(BL_PWM_MAX);       // Duty-Skala fixieren
  analogWrite(PIN_BL, BL_PWM_MAX);    // Backlight an (Splash hell)

  tft.init();
  pinMode(PIN_GPIO12_FREE, OUTPUT);   // GPIO12 nach SPI-Init freigeben (HW-MISO)
  tft.setRotation(TFT_ROTATION);

  // Startbildschirm (wird vom ersten Render ueberschrieben)
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(2);
  tft.drawString("catch-it", tft.width() / 2, tft.height() / 2);

  checklistDrawnOnce = false;
  return true;
}

// =====================================================================
// Backlight & Dimmen (PIN_BL/GPIO5: PWM via analogWrite)
// =====================================================================
static bool blPower    = true;       // displaySetPower-Zustand
static int  wantedDuty = BL_PWM_MAX; // Ziel-Duty aus displayApplyBrightness

static void blApply() { analogWrite(PIN_BL, blPower ? wantedDuty : 0); }

void displaySetPower(bool powerOn) {
  if (blPower == powerOn) return;
  blPower = powerOn;
  blApply();
}

void displayApplyBrightness(int ldrRaw, float factor) {
  // Sanfte Rampe: unter DARK aus, oberhalb LIGHT voll, dazwischen linear.
  // Der Nutzer-Faktor skaliert das Ergebnis (0.0 = aus, 1.0 = volle Rampe).
  int duty = 0;
  if (ldrRaw >= LDR_LIGHT_THRESHOLD) {
    duty = BL_PWM_MAX;
  } else if (ldrRaw > LDR_DARK_THRESHOLD) {
    duty = (ldrRaw - LDR_DARK_THRESHOLD) * BL_PWM_MAX /
           (LDR_LIGHT_THRESHOLD - LDR_DARK_THRESHOLD);
  }
  duty = static_cast<int>(duty * factor);

  if (duty != wantedDuty) {  // nur bei Aenderung schreiben (jede Loop-Iteration)
    wantedDuty = duty;
    blApply();
  }
}

// =====================================================================
// Statusbilder
// =====================================================================

void displayShowStatus(const char* title, const char* sub) {
  checklistDrawnOnce = false;
  boardDrawnOnce     = false;
  menuDrawnOnce      = false;
  fwDrawnOnce        = false;
  // Lade-/Statusbild: Titel oben, optionale Info-Zeile darunter
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.drawString(title, tft.width() / 2, tft.height() / 2 - 16);
  if (sub && sub[0]) {
    tft.drawString(sub, tft.width() / 2, tft.height() / 2 + 16);
  }
}

// =====================================================================
// Checklisten-Glyphen (Haken / X / Spinner / offener Kreis)
// =====================================================================
static void drawCheckGlyph(lgfx::LGFXBase& g, int cx, int cy, CheckState state) {
  switch (state) {
    case CheckState::PASS:
      g.fillCircle(cx, cy, 6, COL_GREEN);
      g.drawLine(cx - 3, cy,     cx - 1, cy + 3, COL_WHITE);  // Haken
      g.drawLine(cx - 1, cy + 3, cx + 4, cy - 3, COL_WHITE);
      g.drawLine(cx - 3, cy + 1, cx - 1, cy + 4, COL_WHITE);
      g.drawLine(cx - 1, cy + 4, cx + 4, cy - 2, COL_WHITE);
      break;
    case CheckState::FAIL:
      g.fillCircle(cx, cy, 6, COL_RED);
      g.drawLine(cx - 3, cy - 3, cx + 3, cy + 3, COL_WHITE);  // X
      g.drawLine(cx - 3, cy + 3, cx + 3, cy - 3, COL_WHITE);
      g.drawLine(cx - 4, cy - 3, cx + 2, cy + 3, COL_WHITE);
      g.drawLine(cx - 4, cy + 3, cx + 2, cy - 3, COL_WHITE);
      break;
    case CheckState::RUNNING:
      for (int a = 0; a < 360; a += 90) {                     // 4 Bogen mit Luecken
        g.drawArc(cx, cy, 6, 5, a + 10, a + 70, COL_CYAN);
      }
      break;
    case CheckState::PENDING:
    default:
      g.drawCircle(cx, cy, 6, COL_BLUE);
      break;
  }
}

static void drawChecklistRow(const CheckItem& item, uint8_t i, bool active) {
  const int y  = 26 + i * 20;
  const uint16_t bg = active ? COL_HIGHLIGHT : COL_BLACK;

  tft.fillRect(0, y, tft.width(), 20, bg);
  drawCheckGlyph(tft, 16, y + 10, item.state);

  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);
  tft.setTextColor(COL_WHITE, bg);
  tft.drawString(item.label, 30, y + 2);
}

void displayRenderChecklist(const char* title, const CheckItem* items,
                            uint8_t count, uint8_t activeIndex) {
  if (!checklistDrawnOnce || count != lastChecklistCount) {
    tft.fillScreen(COL_BLACK);

    // Header-Zeile: erst Hintergrund, dann Text
    tft.fillRect(0, 0, tft.width(), HEADER_H, HEADER_BG);
    tft.setTextSize(2);
    tft.setTextDatum(lgfx::textdatum::middle_left);
    tft.setTextColor(COL_WHITE, HEADER_BG);
    tft.drawString(title, 8, HEADER_H / 2);

    // Alle Zeilen sofort zeichnen (inkl. PENDING)
    for (uint8_t i = 0; i < count; ++i) {
      drawChecklistRow(items[i], i, i == activeIndex);
      if (i < 8) lastChecklistStates[i] = items[i].state;
    }

    checklistDrawnOnce  = true;
    lastChecklistCount  = count;
    lastChecklistActive = activeIndex;
    return;
  }

  // Danach nur noch geaenderte Zeilen (Icon / Hintergrundmarkierung) updaten
  for (uint8_t i = 0; i < count; ++i) {
    const bool stateChanged  = (i < 8 && items[i].state != lastChecklistStates[i]);
    const bool activeChanged = ((i == activeIndex) != (i == lastChecklistActive));
    if (stateChanged || activeChanged) {
      drawChecklistRow(items[i], i, i == activeIndex);
      if (i < 8) lastChecklistStates[i] = items[i].state;
    }
  }
  lastChecklistActive = activeIndex;
}

void displayShowError(ErrorCode error) {
  // Zeichnet nur bei geaenderter Fehlermaske neu
  static ErrorCode lastShown = 0xFFFF;
  if (error == lastShown) return;
  lastShown = error;

  struct FlagText {
    ErrorCode   flag;
    const char* text;
  };
  static const FlagText FLAGS[] = {
    { GPIO_ERR,    "GPIO"    },
    { DISPLAY_ERR, "Display" },
    { WIFI_ERR,    "WLAN"    },
    { TIME_ERR,    "Time"    },
    { OTA_ERR,     "OTA"     },
    { EFA_ERR,     "EFA"     },
    { AUDIO_ERR,   "Audio"   },
    { SYS_ERR,     "System"  },
  };

  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);
  tft.drawString("System Error", 8, 4);

  // Eine Zeile pro gesetztem Flag, rotes X wie in der Boot-Checkliste
  int y = 30;
  for (auto& f : FLAGS) {
    if (!(error & f.flag)) continue;
    if (y + 22 > tft.height() - 16) break;  // Platz fuer Hinweiszeile
    drawCheckGlyph(tft, 16, y + 11, CheckState::FAIL);
    tft.drawString(f.text, 30, y + 3);
    y += 22;
  }

  tft.setTextSize(1);
  tft.drawString("Press button to restart", 8, tft.height() - 12);
}

lgfx::LGFXBase& displayPanel() { return tft; }
```

> **In Schritt 5 ergänzen wir genau zwei Dinge** in dieser Datei: oben
> `#include "display_pages.h"` und die Funktion `displayRenderActivePage()`
> (die Weiche auf die Seiten-Renderer). Alles andere bleibt unverändert.

Warum die Aufteilung Panel / Backlight / Checkliste?

- **Panel-Klasse:** alle Hardware-Werte kommen aus `config.h` - im Code
  stehen keine Magic Numbers.
- **`displayApplyBrightness()`:** PWM-Rampe zwischen zwei LDR-Schwellen
  (statt Ein/Aus - gegen Flackern an der Kante) multipliziert mit dem
  Nutzer-Faktor. Wird nur bei Änderung geschrieben.
- **Checkliste mit Teil-Redraw:** beim ersten Aufruf komplettes Bild, danach
  nur geänderte Zeilen - kein Flackern beim Abarbeiten der Boot-Prüfung.

**4.6 Symbole: `include/display_figures.h` + `src/display_figures.cpp`**

Vektorbasierte Symbole (keine Bitmaps). Die Funktionen zeichnen auf eine
übergebene Zeichenfläche (`lgfx::LGFXBase&`) - so funktionieren sie auf dem
Panel und später in den Seiten-Renderern.

`display_figures.h`:

```cpp
// display_figures.h
#pragma once
#include <LovyanGFX.hpp>
#include "display_manager.h" // COL_* Display-Palette (Default-Argument fgCol)

// fgCol = Vordergrundfarbe (Default COL_WHITE), bgCol = Hintergrundfarbe
// fuer Aussparungen (Fenster, Raeder). Alle Groessen in Pixel.

void drawBusIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawTrainIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawSettingsIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawWifiIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawBuzzerIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawFirmwareIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawBackArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawSubmenuArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t fgCol);
```

`display_figures.cpp`:

```cpp
#include "display_figures.h"
#include "display_manager.h" // COL_* Display-Palette

void drawBusIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillRoundRect(x, y, 13, 14, 2, fgCol);  // Bus-Karosserie
  g.fillRect(x + 2, y + 3, 9, 5, bgCol);    // Fenster
  g.fillCircle(x + 3, y + 11, 1, bgCol);    // Räder
  g.fillCircle(x + 9, y + 11, 1, bgCol);
}

void drawTrainIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillRoundRect(x, y, 15, 10, 2, fgCol);  // Wagenkasten
  g.fillRect(x + 2, y + 2, 11, 3, bgCol);   // Fensterband
  g.fillCircle(x + 3, y + 11, 2, bgCol);    // Räder
  g.fillCircle(x + 11, y + 11, 2, bgCol);
}

void drawSettingsIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  const int cx = x + 11;
  const int cy = y + 11;
  // 8 Zaehne im 45°-Raster
  const int8_t teeth[8][2] = {
    {  0, -8 }, {  6, -6 }, {  8,  0 }, {  6,  6 },
    {  0,  8 }, { -6,  6 }, { -8,  0 }, { -6, -6 }
  };
  for (auto& t : teeth) {
    g.fillRect(cx + t[0] - 2, cy + t[1] - 2, 5, 5, fgCol);
  }
  g.fillCircle(cx, cy, 7, fgCol);  // Zahnrad-Koerper
  g.fillCircle(cx, cy, 3, bgCol);  // Bohrung
}

void drawWifiIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  const int cx = x + 7;
  const int cy = y + 8;              // Mittelpunkt unten (Punkt), Bogen nach oben
  g.fillCircle(cx, cy, 1, fgCol);    // Sende-Punkt
  g.fillArc(cx, cy, 3, 4, 225.0f, 315.0f, fgCol);  // innerer Bogen
  g.fillArc(cx, cy, 6, 7, 225.0f, 315.0f, fgCol);  // aeusserer Bogen
}

void drawBuzzerIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  g.fillRect(x, y + 4, 2, 4, fgCol);               // Treiber-Box
  g.fillTriangle(x + 2, y + 4, x + 2, y + 8, x + 6, y + 1, fgCol);   // Membrane oben
  g.fillTriangle(x + 2, y + 4, x + 2, y + 8, x + 6, y + 11, fgCol);  // Membrane unten
  g.fillArc(x + 5, y + 6, 3, 4, 300.0f, 420.0f, fgCol);  // Welle klein
  g.fillArc(x + 5, y + 6, 6, 7, 300.0f, 420.0f, fgCol);  // Welle gross
}

void drawFirmwareIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  // Easter-Egg - surprise, surprise (Details siehe Referenz)
  g.fillEllipse(x + 28, y + 12, 4, 12, fgCol);
  g.fillEllipse(x + 34, y + 13, 3, 11, fgCol);
  g.fillCircle(x + 36, y + 26, 9, fgCol);
  g.fillCircle(x + 39, y + 24, 1, bgCol);
  g.fillCircle(x + 45, y + 27, 1, bgCol);
  g.fillEllipse(x + 22, y + 40, 14, 11, fgCol);
  g.fillEllipse(x + 15, y + 46, 8, 5, fgCol);
  g.fillRoundRect(x + 18, y + 48, 12, 5, 2, fgCol);
  g.fillRoundRect(x + 30, y + 43, 6, 10, 2, fgCol);
  g.fillCircle(x + 7, y + 41, 5, fgCol);
}

void drawBackArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol) {
  // Pfeil nach links (Zurueck): Kopf + Schaft, ca. 14x10 px
  g.fillTriangle(x + 6, y, x + 6, y + 10, x, y + 5, fgCol);
  g.fillRect(x + 6, y + 3, 8, 4, fgCol);
}

void drawSubmenuArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t fgCol) {
  // Untermenü-Pfeil als gefuelltes Dreieck (Default-Font hat kein "►")
  g.fillTriangle(x, y, x, y + 10, x + 8, y + 5, fgCol);
}
```

**4.7 Test in `src/main.cpp` - Checkliste, Status & Dimmen**

```cpp
#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "display_manager.h"
#include "display_figures.h"

AppContext ctx;   // brightnessFactor steuert das Dimmen mit

CheckItem checks[6] = {
  { "Display", CheckState::PENDING },
  { "GPIO",    CheckState::PENDING },
  { "Audio",   CheckState::PENDING },
  { "LDR",     CheckState::PENDING },
  { "Dimmen",  CheckState::PENDING },
  { "Fertig",  CheckState::PENDING },
};

void setup() {
  Serial.begin(115200);
  gpioInit();
  displayInit();

  // Checkliste Zeile fuer Zeile abhaken (das echte boot_check macht
  // das spaeter mit Hardware-Pruefungen statt delay)
  displayRenderChecklist("catch-it", checks, 6, 0);
  for (uint8_t i = 0; i < 6; ++i) {
    checks[i].state = CheckState::RUNNING;
    displayRenderChecklist("catch-it", checks, 6, i);
    delay(400);
    checks[i].state = CheckState::PASS;
    displayRenderChecklist("catch-it", checks, 6, i);
    delay(200);
  }
  delay(800);
  displayShowStatus("Display", "LovyanGFX OK");
}

void loop() {
  // Dimmen: LDR + Nutzer-Faktor -> PWM-Duty (Hand draufhalten / Licht an)
  displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
  delay(20);
}
```

**4.8 Bonus: statisches Mini-Board (Zeichenfläche + Symbole)**

Ein Vorgeschmack auf das Abfahrts-Board in Schritt 5 - diesmal selbst
gezeichnet, direkt über `displayPanel()`:

```cpp
// (in setup() nach displayInit(), statt displayShowStatus:)
lgfx::LGFXBase& g = displayPanel();
g.fillScreen(COL_DFI_BG);
g.fillRect(0, 0, g.width(), HEADER_H, HEADER_BG);
drawWifiIcon(g, 8, 4, HEADER_BG);

struct Row { const char* line; const char* dest; bool isTrain; };
const Row rows[2] = { { "74", "Bernhausen", false }, { "S2", "Schorndorf", true } };

for (int i = 0; i < 2; ++i) {
  const int y = 40 + i * 60;
  const uint16_t badge = rows[i].isTrain ? COL_S2_RED : COL_BUS_BLUE;
  g.fillRoundRect(8, y, 40, 24, 6, badge);           // Linien-Badge
  g.setTextColor(COL_WHITE);
  g.setTextDatum(lgfx::textdatum::middle_center);
  g.drawString(rows[i].line, 28, y + 12);
  g.setTextDatum(lgfx::textdatum::middle_left);
  g.drawString(rows[i].dest, 56, y + 12);
  if (rows[i].isTrain) drawTrainIcon(g, 150, y + 5, badge);
  else                 drawBusIcon(g, 150, y + 5, badge);
}
```

> Genau so ein Badge + Ziel + Minuten-Bild rendert ab Schritt 5 das echte
> Seiten-Modul `display_page_board.cpp` - dann mit echten EFA-Daten,
> Uhrzeit-Kopfzeile und Live-Färbung.

**4.9 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: Display - display_manager (Panel/Dimmen/Checkliste), display_figures"
git tag T04_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] LovyanGFX in `platformio.ini` eingebunden
- [ ] Display-Abschnitt in `config.h` ergänzt, Pins selbst eingetragen
- [ ] `types.h` (Teil 2): ErrorCode-Bitmaske, Checklisten-Typen und
      AppContext.brightnessFactor
- [ ] `display_manager.h/.cpp` compiliert; Startbildschirm sichtbar
- [ ] Checkliste läuft Zeile für Zeile durch (Teil-Redraw, kein Flackern)
- [ ] Dimmen: LDR abdecken → Backlight dunkelt ab (`displayApplyBrightness`)
- [ ] Mini-Board mit Badge + Symbol sichtbar
- [ ] Commit + Tag `T04_01` gesetzt und gepusht

### 5. EFA - Echte Abfahrten abrufen & anzeigen

**Ziel:** WLAN-Zugang einrichten (`secrets.h`), Haltestellen-IDs am PC
ermitteln, per HTTPS echte Abfahrten holen - und sie auf dem Display als
Abfahrts-Board zeigen. Neu sind die Module `net_manager` (WLAN + NTP) und
`efa_client` (EFA-API) sowie der erste Seiten-Renderer
(`display_page_board.cpp`).

**Voraussetzungen**
- Schritt 4 abgeschlossen; Board hat WLAN in der Nähe
- Zugangsdaten für dein WLAN liegen bereit

**5.1 `secrets.h` anlegen & `.gitignore` prüfen**

Die Zugangsdaten (WLAN, später OTA-Zugang) kommen in eine **ignorierte** Datei:

```cmd
copy include\secrets.example.h include\secrets.h
```

Dann in `include/secrets.h` WLAN eintragen:

```cpp
#define WIFI_SSID     "dein-wlan"
#define WIFI_PASSWORD "dein-passwort"
```

Kontrolle: `include/secrets.h` steht bereits in `.gitignore` - die Datei darf
**nie** committet werden (Zugangsdaten!).

**5.2 Bibliothek in `platformio.ini` ergänzen**

Für das JSON-Parsing kommt ArduinoJson zu LovyanGFX dazu:

```ini
lib_deps =
    lovyan03/LovyanGFX@^1.2.7
    bblanchon/ArduinoJson@^7.4.3
```

(`ESP8266HTTPClient` und `WiFiClientSecure` sind im Arduino-Core enthalten,
kein Extra-Paket nötig.)

**5.3 WLAN-Modul: `include/net_manager.h` + `src/net_manager.cpp`**

WLAN braucht auch OTA (Schritt 6) und den Standby (Referenz) - deshalb lebt
der Verbindungs-Code in einem eigenen Modul. Die Funktionen sind **frei**
(keine Klasse nötig - die Referenz nutzt genau diese Signaturen):

`net_manager.h`:

```cpp
#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <time.h>

// =====================================================================
// Network Manager Module
//
// Responsibilities:
// - WiFi connection management (station mode, credentials aus secrets.h)
// - Network connectivity checking
// - Time synchronization (NTP, POSIX-TZ)
// =====================================================================

/**
 * Connect to WiFi network
 * - Blocks until connection established or timeout
 * - @param outIp Optional: receives the assigned IP on success
 */
bool wifiConnect(unsigned long timeoutMs, IPAddress* outIp = nullptr);

/** Check WiFi connection status (live read, no ping) */
bool wifiIsConnected();

/**
 * Synchronize system time with NTP server
 * - Configures POSIX time zone (DST rules) + servers from config.h
 * - Waits up to NTP_SYNC_TIMEOUT_S for a plausible time
 */
bool timeSync();

/** true after a successful timeSync(); SNTP haelt die Zeit frisch */
bool isTimeSynced();

/** Enter low-power WiFi mode (MODEM_SLEEP) - fuer Display-aus-Phasen */
void wifiEnterLowPowerMode();

/** Exit low-power WiFi mode (volle Funk-Bereitschaft) */
void wifiExitLowPowerMode();

/** Get the current station IP address (0.0.0.0 wenn nicht verbunden) */
IPAddress wifiGetLocalIp();

// Constants
constexpr uint8_t WIFI_CONNECT_TIMEOUT_S = 30;  // Seconds to wait for WiFi
constexpr uint8_t NTP_SYNC_TIMEOUT_S = 5;       // Maximum NTP sync wait
constexpr time_t TIME_VALID_THRESHOLD = 1600000000; // ~Sep 2020: plausibel
```

`net_manager.cpp`:

```cpp
#include "net_manager.h"
#include "config.h" // NTP_SERVER_*, TZ_INFO
#include <ESP8266WiFi.h>
#include <time.h>
#include "secrets.h" // WIFI_SSID/WIFI_PASSWORD

// =====================================================================
// Private Data & State
// =====================================================================

static bool timeSynced = false; // true nach erfolgreicher timeSync()

// =====================================================================
// Public Functions (High-Level Structure)
// =====================================================================

bool wifiConnect(unsigned long timeoutMs, IPAddress* outIp) {
    // Blockierender Aufbau mit Timeout. Statusanzeige (IP) uebernimmt
    // main, nicht dieses Modul.
    WiFi.mode(WIFI_STA);
    WiFi.persistent(false);
    WiFi.setSleepMode(WIFI_NONE_SLEEP);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

    const unsigned long start = millis();
    while (WiFi.status() != WL_CONNECTED && (millis() - start) < timeoutMs) {
        delay(250);
    }
    if (WiFi.status() != WL_CONNECTED) {
        return false;
    }

    if (outIp) *outIp = WiFi.localIP();
    return true;
}

bool wifiIsConnected() {
    // Live-Status
    return WiFi.status() == WL_CONNECTED;
}

bool timeSync() {
    // Bereits synchron? SNTP haelt die Zeit im Hintergrund aktuell
    time_t now = time(nullptr);
    if (timeSynced && now > TIME_VALID_THRESHOLD) {
        return true;
    }

    // POSIX-TZ (DST-Regeln) + NTP-Server; SNTP synchronisiert asynchron
    configTime(TZ_INFO, NTP_SERVER_1, NTP_SERVER_2, nullptr);

    // Blockierend warten, bis die Zeit plausibel ist (max. NTP_SYNC_TIMEOUT_S)
    const unsigned long start = millis();
    now = time(nullptr);
    while (now <= TIME_VALID_THRESHOLD && (millis() - start) < NTP_SYNC_TIMEOUT_S * 1000UL) {
        delay(250);
        now = time(nullptr);
    }

    timeSynced = (now > TIME_VALID_THRESHOLD);
    return timeSynced;
}

bool isTimeSynced() {
    return timeSynced;
}

void wifiEnterLowPowerMode() {
    // MODEM_SLEEP: Radio schlafen zwischen DTIM-Beacons, Assoziation bleibt.
    // (WIFI_LIGHT_SLEEP ist auf dem ESP8266 unzuverlaessig - bewusst nicht
    // verwendet.)
    WiFi.setSleepMode(WIFI_MODEM_SLEEP);
}

void wifiExitLowPowerMode() {
    // Volle Funk-Bereitschaft (Zustand wie in wifiConnect aufgebaut)
    WiFi.setSleepMode(WIFI_NONE_SLEEP);
}

IPAddress wifiGetLocalIp() {
    // 0.0.0.0 solange nicht verbunden
    return WiFi.localIP();
}
```

> Der ESP8266 hat **keine Uhr** - `timeSync()` konfiguriert SNTP mit
> POSIX-Zeitzone (`TZ_INFO`, Sommerzeit automatisch) und wartet blockierend,
> bis die Zeit plausibel ist. Ohne die Systemzeit kann `efa_client` keine
> „Minuten bis Abfahrt" rechnen - deshalb prüft es später selbst
> `isTimeSynced()`.

Vorabtest in `src/main.cpp`:

```cpp
#include <Arduino.h>
#include "net_manager.h"

void setup() {
  Serial.begin(115200);
  IPAddress ip;
  if (wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip) && timeSync()) {
    Serial.println("WLAN verbunden: " + ip.toString());
    const time_t now = time(nullptr);
    Serial.printf("Systemzeit: %s", ctime(&now));
  } else {
    Serial.println("WLAN/NTP fehlgeschlagen");
  }
}

void loop() {
  delay(1000);
}
```

Bestanden, wenn IP + aktuelle Uhrzeit im Monitor erscheinen.

**5.4 Haltestellen-IDs am PC ermitteln (Windows)**

PowerShell (mit `Invoke-RestMethod`):

```powershell
$r = Invoke-RestMethod "https://www3.vvs.de/mngvvs/XML_STOPFINDER_REQUEST?outputFormat=rapidJSON&type_sf=stop&name_sf=Sielmingen%20Kantstrasse"
$r.locations | ForEach-Object { "$($_.name)`tstopId=$($_.properties.stopId)`tid=$($_.id)" }
```

Ausgabe z. B.:

```
Sielmingen, Kantstraße   stopId=5002033   id=de:08116:2033
```

> In `config.h` kommt die **numerische `stopId`** (ohne `de:`-Präfix) in den
> `STATIONS[]`-Eintrag - hier `"5002033"` für „Sielmingen, Kantstraße". Die
> `id` (DHID) ist die moderne Form; die Firmware nutzt die `stopId`.

**5.5 EFA-Abschnitt in `include/config.h`**

Der komplette EFA-Abschnitt wie in der Referenz - Haltestellen, Linien und
Richtungen sind **Daten**, nicht Code:

```cpp
// ===== EFA-API (Verbund) & Haltestellen (VVS) =====
constexpr const char* EFA_BASE_URL = "https://www3.vvs.de/mngvvs/XML_DM_REQUEST";
constexpr const char* EFA_HOST = "www3.vvs.de"; // Host-Anteil (MFLN-Probe)

struct StationConfig {
  const char* stopId;                // EFA-Haltestellen-ID
  const char* shortCode;             // Kürzel auf dem Display
  const char* lineFilter;            // "74", "S2", "S*", "" = alle Linien
  const char* const* destinationAny; // nullptr-terminierte Ziel-Teilstrings
  const char* platformFilter;        // "Gleis 1" oder "" = alle
};

// 1. Sielmingen Kantstr. -> Bernhausen / Degerloch (Linie 74)
const char* const DIR_DEGERLOCH[]  = { "Bernhausen", "Degerloch", nullptr };

// 2. Bernhausen Bahnhof -> Stuttgart / Waiblingen / Schorndorf (S2)
const char* const DIR_SCHORNDORF[] = {
  "Schorndorf", "Waiblingen", "Endersbach", nullptr
};

const StationConfig STATIONS[] = {
  // stopId           Kurz  Linie  Ziel(e)          Plattform
  { "5002033",       "SI", "74", DIR_DEGERLOCH,  "" }, // Sielmingen, Kantstr.
  { "de:08116:2006", "BH", "S2", DIR_SCHORNDORF, "" }, // Bernhausen, Bahnhof
};

constexpr size_t NUM_STATIONS = sizeof(STATIONS) / sizeof(STATIONS[0]);

// Anzeige & Abfrage-Parameter
constexpr int  MAX_DEPARTURES    = 3;  // 3 Zeilen a 48 px unter der Kopfzeile
constexpr int  FETCH_LIMIT       = 6;
constexpr int  MAX_MINUTES_AHEAD = 90;

// Minuten-Hervorhebung auf dem Board
constexpr int DELAY_ORANGE_MIN = 3; // ab +3 min orange
constexpr int DELAY_RED_MIN    = 5; // ab +5 min rot
constexpr int LIVE_SOON_MIN    = 5; // ab 5 min vor Abfahrt gruen

// ===== ZEIT (NTP & Zeitzone) =====
constexpr const char* NTP_SERVER_1 = "pool.ntp.org";
constexpr const char* NTP_SERVER_2 = "de.pool.ntp.org";
// POSIX-TZ Deutschland: MEZ/MESZ, Sommerzeit automatisch
constexpr const char* TZ_INFO = "CET-1CEST,M3.5.0,M10.5.0/3";
```

> **Anderer Verbund?** Nur diese Zeilen ändern: `EFA_BASE_URL`/`EFA_HOST`
> (z. B. KVV: `https://www.kvv.de/...`) und `STATIONS[]`. Der Rest des Codes
> bleibt identisch.

**Fair Use:** Die EFA-Schnittstelle ist inoffiziell. Das Abfrage-Intervall von
**40 s** (`FETCH_PERIOD_MS` in `gpio.h`) nicht unterbieten, den User-Agent im
Code setzen und nur die nötigen Haltestellen abfragen. `FETCH_LIMIT` klein
halten (Wert `6`): Die Antwort muss unter ~30 KB bleiben (der ESP8266 hat nur
~40 KB nutzbaren SRAM).

**5.6 `types.h` ergänzen (Teil 3): `UiPage`, `AppContext` & `Departure`**

Zwei Ergänzungen: Die Seiten-Weiche unten schaltet über `ctx.currentPage`,
und das Buzzer-Icon im Board-Header liest `ctx.alertEnabled` - beide Felder
wandern jetzt in den `AppContext`. (`MenuItem` & Co. folgen mit dem Menü in
Schritt 7.) Danach der Datentyp, den `efa_client` füllt und das Board
rendert:

```cpp
// =====================================================================
// UI-SEITEN (Anwendungs-Ebene)
// =====================================================================
enum class UiPage {
  MAIN_BOARD,      // Abfahrtsmonitor
  SETTINGS_MENU,   // Menü-Liste (Schritt 7)
  PARAM_EDIT,      // Inline-Bearbeitung des gewählten Parameters (Schritt 7)
  FIRMWARE_INFO,   // Version/IP (Schritt 7)
  SOFTWARE_INFO    // Easter-Egg-Seite (Schritt 7)
};

// AppContext waechst: aktive Seite (Seiten-Weiche) + Alarm-Status
// (Buzzer-Icon im Board-Header):
struct AppContext {
  uint8_t volume = 50;              // 0 .. AUDIO_VOLUME_MAX (Schritt +5)
  float   brightnessFactor = 1.00f; // 0.00 .. 1.00 (Schritt +0.10 im Menue)
  UiPage  currentPage = UiPage::MAIN_BOARD; // aktive Seite
  bool    alertEnabled = false;     // Alarm an/aus
};

// =====================================================================
// EFA-DATENTYP (geteilt zwischen efa_client & display_manager)
// =====================================================================
struct Departure {
  String line;
  String destination;
  String stationCode;
  String platform;
  time_t departureEpoch;
  bool   isRealtime;
  int16_t delayMin = 0;   // Echtzeit-Verspaetung in min (negativ = frueher)
};
```

**5.7 EFA-Client: `include/efa_client.h` + `src/efa_client.cpp`**

Dieses eine Modul ist der schwerste Brocken des Kits - TLS-Handshake,
MFLN-Probe, HTTP-Streaming, JSON-Filter, ISO-8601-Zeitparsing und die
lokalen Filter. **Du tippst es nicht selbst:** Kopiere beide Dateien 1:1 aus
dem `solution`-Branch der Kit-Vorlage in dein Projekt. Konfigurieren (5.5)
und benutzen lernst du hier; verstehen kannst du danach:

`include/efa_client.h` - die komplette Schnittstelle (3 Funktionen!):

```cpp
// efa_client.h
#pragma once
#include <vector>

#include "types.h"

bool efaInit();                                 // Stationen/Filter aus config.h prüfen
bool efaFetchDepartures();                      // alle STATIONS abfragen & sortieren
const std::vector<Departure>& efaDepartures();  // letzter Stand (leer bei Fehler)
```

Was in `src/efa_client.cpp` passiert - die vier Bausteine (Auszüge):

*1) Request-URL je Station* - Verbund-unabhängige EFA-Parameter, `line_dm`
hilft der API bei konkreten Linien:

```cpp
String buildRequestUrl(const StationConfig& station) {
  String url = String(EFA_BASE_URL);
  url += "?outputFormat=rapidJSON";
  url += "&type_dm=stop";
  url += "&mode=direct";
  url += "&useRealtime=1";
  url += "&limit=";
  url += String(FETCH_LIMIT);
  url += "&name_dm=";
  url += station.stopId;

  if (station.lineFilter && *station.lineFilter &&
      strchr(station.lineFilter, '*') == nullptr &&
      strlen(station.lineFilter) > 1) {
    url += "&line_dm=";
    url += station.lineFilter;
  }
  return url;
}
```

*2) Abruf: TLS mit MFLN-Probe + Streaming-JSON* - die kleinen TLS-Puffer
(2048/512) sparen ~14 KB Heap, funktionieren aber nur, wenn der Server MFLN
(RFC 6066) unterstützt - deshalb erst **messen**, dann setzen. Und: die
Antwort wird **direkt aus dem Stream** deserialisiert (`getString()` über TLS
bricht auf dem ESP8266 bei großen Antworten ab!):

```cpp
bool fetchJson(const StationConfig& station, const String& url, JsonDocument& doc) {
  WiFiClientSecure client;
  client.setInsecure();
  if (client.probeMaxFragmentLength(EFA_HOST, 443, 2048)) {
    client.setBufferSizes(2048, 512);   // nur nach erfolgreicher MFLN-Probe!
  }

  HTTPClient http;
  http.setTimeout(9000);
  http.setReuse(false);
  http.setUserAgent("catch-it-esp8266/1.2");

  if (!http.begin(client, url)) { lastError = "HTTP begin fehlgeschlagen"; return false; }

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) { lastError = "HTTP " + String(httpCode); http.end(); return false; }

  JsonDocument filter;               // nur benoetigte JSON-Pfade parsen (Heap sparen)
  filter["stopEvents"][0]["departureTimePlanned"] = true;
  filter["stopEvents"][0]["departureTimeEstimated"] = true;
  filter["stopEvents"][0]["isRealtimeControlled"] = true;
  filter["stopEvents"][0]["transportation"]["number"] = true;
  filter["stopEvents"][0]["transportation"]["destination"]["name"] = true;
  filter["stopEvents"][0]["location"]["properties"]["platformName"] = true;

  WiFiClient* stream = http.getStreamPtr();
  stream->setTimeout(3000);

  const DeserializationError err =
      deserializeJson(doc, *stream, DeserializationOption::Filter(filter));

  http.end();
  if (err) { lastError = String("JSON: ") + err.c_str(); return false; }
  return true;
}
```

*3) Lokale Filter & Mapping* - pro Station maximal 2 Abfahrten, gefiltert
nach Zeitfenster (±30 s … `MAX_MINUTES_AHEAD`), Linie (`lineMatches`,
unterstützt `S*`-Wildcards), Ziel (`destinationAny`, Teilstring-Abgleich) und
optional Plattform. Aus `departureTimeEstimated` − `departureTimePlanned`
wird die `delayMin`-Verspätung gerechnet; ISO-Zeitstempel parst
`parseIsoUtc` (inkl. Julian-Day-Algorithmus `daysFromCivil` - Zeitzonen-
Offsets stecken im Zeitstempel).

*4) Sortieren & Kürzen* - `efaFetchDepartures()` fragt alle `STATIONS[]` ab,
sortiert nach `departureEpoch` aufsteigend und kürzt auf `MAX_DEPARTURES`:

```cpp
bool efaFetchDepartures() {
  departures.clear();
  lastError = "";

  if (!isTimeSynced() || time(nullptr) < TIME_VALID_THRESHOLD) {
    lastError = "Systemzeit noch nicht synchron";
    return false;
  }
  // ... alle STATIONS[i] via fetchStation() abfragen ...
  std::sort(all.begin(), all.end(), [](const Departure& a, const Departure& b) {
    return a.departureEpoch < b.departureEpoch;
  });
  if (all.size() > static_cast<size_t>(MAX_DEPARTURES)) {
    all.resize(MAX_DEPARTURES);
  }
  departures.swap(all);
  return true;
}
```

**5.8 Das Abfahrts-Board: `src/display_pages.h` + `src/display_page_board.cpp`**

Jetzt die erste echte **Seite**. Der Display-Split der Referenz: eine interne
Header-Datei `src/display_pages.h` (liegt bewusst in `src/`, gehört nicht zur
Modul-Oberfläche) deklariert die Seiten-Renderer und die Redraw-Marker:

```cpp
// display_pages.h - INTERNER Header des display-Moduls (liegt in src/)
#pragma once
#include "types.h"

// Redraw-Marker (Definition in display_manager.cpp)
extern bool    boardDrawnOnce; // BOARD: Vollbild inkl. Header beim ersten Betreten
extern bool    menuDrawnOnce;  // SETTINGS_MENU
extern uint8_t lastScrollOff;  // SETTINGS_MENU: Scroll-Fenster-Offset
extern uint8_t lastSelected;   // SETTINGS_MENU: Cursor-Position
extern bool    fwDrawnOnce;    // FIRMWARE_INFO
extern uint8_t lastFwCursor;   // FIRMWARE_INFO: 0=Zurueck, 1=Software

void renderBoardPage(const AppContext& ctx);
void renderMenuPage(const AppContext& ctx);        // Schritt 7 (Referenz)
void renderParamEditorPage(const AppContext& ctx); // Schritt 7 (Referenz)
void renderFirmwarePage(const AppContext& ctx);    // Schritt 7 (Referenz)
void renderSoftwareInfoPage();                     // Schritt 7 (Referenz)
```

`src/display_page_board.cpp` - das DFI-Design: Badge, Ziel, Minuten mit
Live-Färbung (orange/rot ab Verspätungsschwelle, grün kurz vor Abfahrt):

```cpp
#include <Arduino.h>
#include "display_manager.h"
#include "display_figures.h"
#include "display_pages.h"
#include "config.h"     // MAX_DEPARTURES, MAX_MINUTES_AHEAD, DELAY_*/LIVE_SOON_MIN
#include "efa_client.h" // efaDepartures - Zeilen des Boards
#include <time.h>

// =====================================================================
// Seite: Abfahrts-Board (DFI-Design)
// =====================================================================

namespace {

constexpr int BOARD_ROW_Y0  = 26;   // erste Abfahrtszeile unter der Kopfzeile
constexpr int BOARD_ROW_H   = 48;   // 3 Zeilen: 26 + 3*48 = 170 (Displayhoehe)
constexpr int BOARD_BADGE_X = 8;    // Linien-Badge (abgerundet, Referenz-Design)
constexpr int BOARD_BADGE_Y = 12;   // Badge-Rand innerhalb der Zeile
constexpr int BOARD_BADGE_W = 40;
constexpr int BOARD_BADGE_H = 24;
constexpr int BOARD_DEST_X  = 56;   // Ziel hinter dem Badge
constexpr int BOARD_DEST_W  = 200;  // Zielbreite bis zu den Live-Wellen

constexpr int FETCH_DOT_X = 52;     // rechts neben dem Buzzer-Icon
constexpr int FETCH_DOT_Y = 11;     // vertikal mittig in 22px Header
constexpr int FETCH_DOT_R = 4;      // Radius des Punktes

bool isSbahn(const String& line) {
  return line.length() > 0 && (line[0] == 'S' || line[0] == 's');
}

void drawDestTruncated(lgfx::LGFXBase& tft, const String& dest, int x, int y, int maxW) {
  // DejaVu18: an der tatsaechlichen Breite kuerzen, ".." markiert den Schnitt
  String shown = dest;
  if (tft.textWidth(shown) > maxW) {
    while (shown.length() > 1 && tft.textWidth(shown + "..") > maxW) {
      shown.remove(shown.length() - 1);
    }
    shown += "..";
  }
  tft.drawString(shown, x, y);
}

void drawLiveWaves(lgfx::LGFXBase& g, int cx, int cy, uint16_t col) {
  // Drei Bogen nach oben links (Referenz-Design): Echtzeit-Daten vorhanden
  g.drawArc(cx, cy, 2, 3, 180, 270, col);
  g.drawArc(cx, cy, 4, 5, 180, 270, col);
  g.drawArc(cx, cy, 6, 7, 180, 270, col);
}

// Eine Abfahrtszeile: Linien-Badge, Ziel, Minutenzahl (Live-Farbe + Wellen)
void drawBoardRow(lgfx::LGFXBase& tft, const Departure& d, time_t now, int y) {
  // 1) Linien-Badge (S-Bahn rot, Bus blau) mit weisser Liniennummer
  const uint16_t badgeCol = isSbahn(d.line) ? COL_S2_RED : COL_BUS_BLUE;
  tft.fillRoundRect(BOARD_BADGE_X, y + BOARD_BADGE_Y,
                    BOARD_BADGE_W, BOARD_BADGE_H, 6, badgeCol);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  tft.setTextColor(COL_WHITE);
  if (isSbahn(d.line)) {
    tft.setTextDatum(lgfx::textdatum::middle_center);
    tft.drawString(d.line, BOARD_BADGE_X + BOARD_BADGE_W / 2,
                   y + BOARD_BADGE_Y + BOARD_BADGE_H / 2 + 1);
  } else {
    tft.setTextDatum(lgfx::textdatum::middle_left);
    tft.drawString(d.line, BOARD_BADGE_X + 6,
                   y + BOARD_BADGE_Y + BOARD_BADGE_H / 2);
    drawBusIcon(tft, BOARD_BADGE_X + BOARD_BADGE_W - 18,
                y + BOARD_BADGE_Y + 10, badgeCol, COL_WHITE);
  }

  // 2) Zielhaltestelle (DejaVu18 -> kraeftiger & inkl. ä/ö/ü/ß)
  tft.setTextDatum(lgfx::textdatum::middle_left);
  tft.setFont(&fonts::DejaVu18);
  tft.setTextColor(COL_WHITE);
  drawDestTruncated(tft, d.destination, BOARD_DEST_X, y + BOARD_ROW_H / 2,
                    BOARD_DEST_W);

  // 3) Minuten rechts: Zahl (12pt Bold) + "min" (9pt Regular)
  long minutes = static_cast<long>(d.departureEpoch - now) / 60;
  if (minutes < 0) minutes = 0;
  if (minutes > MAX_MINUTES_AHEAD) minutes = MAX_MINUTES_AHEAD;
  uint16_t timeCol = COL_WHITE;
  if (d.isRealtime) {
    if      (d.delayMin >= DELAY_RED_MIN)    timeCol = COL_RED;
    else if (d.delayMin >= DELAY_ORANGE_MIN) timeCol = COL_ORANGE;
    else if (minutes <= LIVE_SOON_MIN)       timeCol = COL_LIVE_GRN;
    else                                     timeCol = COL_YELLOW;
  }
  tft.setTextColor(timeCol);
  tft.setTextDatum(lgfx::textdatum::bottom_right);
  tft.setFont(&fonts::FreeSans9pt7b);
  tft.drawString("min", tft.width() - 8, y + BOARD_ROW_H / 2 + 11);

  char minBuf[4];
  snprintf(minBuf, sizeof(minBuf), "%ld", minutes);
  tft.setFont(&fonts::FreeSansBold12pt7b);
  const int numRightX = tft.width() - 42;
  tft.drawString(minBuf, numRightX, y + BOARD_ROW_H / 2 + 12);

  if (d.isRealtime) {
    drawLiveWaves(tft, numRightX - tft.textWidth(minBuf) - 2,
                  y + BOARD_ROW_H / 2 - 2, timeCol);
  }
  tft.setTextDatum(lgfx::textdatum::top_left);
}

} // namespace

static bool lastAlertEnabled = true; // Buzzer-Icon nur bei Aenderung neu zeichnen

void renderBoardPage(const AppContext& ctx) {
  lgfx::LGFXBase& tft = displayPanel();
  const time_t now = time(nullptr);
  char clock[6] = "";
  strftime(clock, sizeof(clock), "%H:%M", localtime(&now));

  // 1) Vollbild + statische Header-Elemente nur beim ersten Betreten
  if (!boardDrawnOnce) {
    tft.fillScreen(COL_DFI_BG);
    tft.fillRect(0, 0, tft.width(), HEADER_H, HEADER_BG);
    drawWifiIcon(tft, 8, 4, HEADER_BG);
    boardDrawnOnce = true;
    lastAlertEnabled = !ctx.alertEnabled; // erzwingt einmaliges Buzzer-Icon
  }

  // 2) Buzzer-Icon nur neu zeichnen, wenn sich alertEnabled geaendert hat
  if (ctx.alertEnabled != lastAlertEnabled) {
    tft.fillRect(26, 2, 18, 18, HEADER_BG);
    drawBuzzerIcon(tft, 28, 3, HEADER_BG, ctx.alertEnabled ? COL_WHITE : COL_GREY);
    if (!ctx.alertEnabled) {
      tft.fillTriangle(28, 16, 31, 16, 41, 4, COL_GREY);
      tft.fillTriangle(28, 16, 38, 4, 41, 4, COL_GREY);
    }
    lastAlertEnabled = ctx.alertEnabled;
  }

  // Gruenen Fetch-Punkt im Header wieder entfernen
  tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, HEADER_BG);

  // 3) Uhrzeit aktualisieren (Hintergrundfarbe -> kein fillRect noetig)
  tft.setTextSize(2);
  tft.setTextColor(COL_WHITE, HEADER_BG);
  tft.setTextDatum(lgfx::textdatum::middle_right);
  tft.drawString(clock, tft.width() - 8, HEADER_H / 2);
  tft.setTextSize(1);

  // 4) Abfahrts-Bereich: zeilenweise aktualisieren statt fillScreen
  const std::vector<Departure>& deps = efaDepartures();
  if (deps.empty()) {
    tft.fillRect(0, BOARD_ROW_Y0, tft.width(), tft.height() - BOARD_ROW_Y0, COL_DFI_BG);
    tft.setTextDatum(lgfx::textdatum::middle_center);
    tft.setFont(&fonts::DejaVu18);
    tft.setTextColor(COL_RED);
    tft.drawString("Keine Abfahrten", tft.width() / 2, tft.height() / 2 + 10);
    tft.setFont(&fonts::Font0);
    tft.setTextDatum(lgfx::textdatum::top_left);
    return;
  }

  const uint8_t count = deps.size() > MAX_DEPARTURES ? MAX_DEPARTURES : deps.size();
  tft.setTextDatum(lgfx::textdatum::top_left);

  for (uint8_t i = 0; i < MAX_DEPARTURES; ++i) {
    const int y = BOARD_ROW_Y0 + i * BOARD_ROW_H;
    tft.fillRect(0, y, tft.width(), BOARD_ROW_H, COL_DFI_BG);
    if (i < MAX_DEPARTURES - 1) {
      tft.drawFastHLine(0, y + BOARD_ROW_H - 1, tft.width(), COL_DFI_DIVIDER);
    }
    if (i < count) drawBoardRow(tft, deps[i], now, y);
  }

  tft.setFont(&fonts::Font0);
  tft.setTextDatum(lgfx::textdatum::top_left);
}

void displaySetFetching(bool active) {
  // Gruener Punkt im Header waehrend des Fetches (nur wenn das Board
  // ueberhaupt gezeichnet ist)
  if (!boardDrawnOnce) return;

  lgfx::LGFXBase& tft = displayPanel();
  if (active) {
    tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, COL_GREEN);
  } else {
    tft.fillCircle(FETCH_DOT_X, FETCH_DOT_Y, FETCH_DOT_R, HEADER_BG);
  }
}
```

**5.9 `display_manager.cpp` ergänzen: die Seiten-Weiche**

Zwei Ergänzungen (das war in 4.5 angekündigt):

```cpp
// oben, neben den anderen Includes:
#include "display_pages.h" // Seiten-Renderer + Redraw-Marker

// neu, nach displayShowStatus():
void displayRenderActivePage(const AppContext& ctx) {
  checklistDrawnOnce = false;
  if (ctx.currentPage != UiPage::MAIN_BOARD) boardDrawnOnce = false;
  switch (ctx.currentPage) {
    case UiPage::MAIN_BOARD:
    default:
      renderBoardPage(ctx);
      break;
  }
  // Die Menue-/Info-Faelle (SETTINGS_MENU/PARAM_EDIT/FIRMWARE_INFO/
  // SOFTWARE_INFO) kommen mit ui_controller + menu_item dazu (7.6) -
  // die Referenz schaltet dort auf renderMenuPage/renderParamEditorPage/
  // renderFirmwarePage/renderSoftwareInfoPage.
}
```

> Die vier Menü-/Info-Seiten baut die Referenz (`solution`-Branch) mit
> `ui_controller` + `menu_item` - das ist Level-4-Stoff (siehe Schritt 7).
> Für den Aufruf hier reicht der Board-Fall: `ctx.currentPage` steht auf
> `MAIN_BOARD`.

**5.10 Test in `src/main.cpp` - Abfahrten auf dem Display**

```cpp
#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "audio.h"
#include "display_manager.h"
#include "net_manager.h"
#include "efa_client.h"

AppContext ctx;   // currentPage steht auf MAIN_BOARD (Default)
ErrorCode  error = NO_ERR;

bool fetchAndRender() {
  audioPauseTone();                          // blockierende Phase: Ton aus
  if (ctx.currentPage == UiPage::MAIN_BOARD) displaySetFetching(true);

  if (efaFetchDepartures()) {
    error &= ~EFA_ERR;                       // frischer Stand: alten Fehler entwerten
    displaySetFetching(false);
    displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
    displayRenderActivePage(ctx);
    return true;
  }
  displaySetFetching(false);
  error |= EFA_ERR;
  return false;
}

void setup() {
  Serial.begin(115200);
  gpioInit();
  timersInit();
  audioInit();
  displayInit();

  displayShowStatus("WLAN", "verbinde...");
  IPAddress ip;
  if (wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip) && timeSync()) {
    const String ipStr = ip.toString();
    displayShowStatus("WLAN", ipStr.c_str());
  } else {
    displayShowStatus("WLAN", "fehlgeschlagen");
  }

  fetchAndRender();  // erster Abruf direkt nach dem Verbinden
}

void loop() {
  audioUpdate();
  displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);

  if (takeFetchDueFlag()) {  // alle 40 s (Ticker-Flag aus gpio)
    fetchAndRender();
  }
  delay(10);
}
```

Erwartet: Startbildschirm → WLAN-Status mit IP → das Abfahrts-Board mit
echten Abfahrten (Uhrzeit oben rechts, grüner Punkt während des Fetches,
Minuten in Gelb/Grün/Orange/Rot je nach Echtzeit-Lage), Aktualisierung alle
40 s.

**5.11 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: EFA - net_manager, efa_client (Referenz), Abfahrts-Board"
git tag T05_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] `secrets.h` aus Vorlage erstellt, WLAN eingetragen, nicht committet
- [ ] ArduinoJson in `platformio.ini` ergänzt
- [ ] `net_manager` angelegt; WLAN verbindet, NTP-Zeit stimmt
- [ ] Haltestellen-IDs per PowerShell ermittelt, `STATIONS[]` in `config.h` gefüllt
- [ ] `efa_client` aus der Referenz übernommen; Abfahrten erscheinen im Monitor
- [ ] `display_page_board.cpp` rendert das Board mit Echtzeit-Färbung
- [ ] Board aktualisiert sich alle 40 s (grüner Fetch-Punkt sichtbar)
- [ ] Commit + Tag `T05_01` gesetzt und gepusht

### 6. OTA - Automatische Updates (CI + Over-the-Air)

**Ziel:** die Firmware **ohne USB-Kabel** aktualisieren. Die CI baut bei jedem
Push eine neue Firmware und veröffentlicht sie; der ESP prüft regelmäßig auf
eine neue Version und aktualisiert sich selbst. Das Modul `ota_manager` nutzt
die echten Funktionen `otaCheckAvailable()` / `otaPerformUpdate()`.

> **Hinweis (Prototyp):** Der aktuelle Prototyp lädt aus der
> **GitLab-Package-Registry** (`.gitlab-ci.yml`, `GITLAB_HOST`/`PROJECT_ID` in
> `secrets.h`). Diese Anleitung beschreibt den Zielstand für das Kit: **GitHub
> Actions** baut, **GitHub Releases** liefern die Firmware - der einzige
> Code-Unterschied ist die URL (siehe 6.4). Für ein öffentliches Repo braucht
> der ESP für den OTA-Download **keine** Zugangsdaten.

**Voraussetzungen**
- Schritt 5 abgeschlossen (`net_manager` läuft)
- GitHub-Repo mit `main`-Branch im Zugriff

**6.1 WLAN-Secrets in GitHub hinterlegen** _(Bild folgt)_

GitHub → dein Repo → **Settings → Secrets and variables → Actions** →
**New repository secret**:

| Secret | Wert |
| :--- | :--- |
| `WIFI_SSID` | dein WLAN |
| `WIFI_PASSWORD` | dein WLAN-Passwort |

> Die WLAN-Zugangsdaten werden ausschließlich als Actions-Secrets gespeichert -
> nie eingecheckt. Die CI erzeugt daraus `include/secrets.h` (6.2).
> **Achtung:** Die gebaute `firmware.bin` enthält die Zugangsdaten trotzdem im
> Binary. Veröffentliche die Releases daher mit Bedacht - z. B. in einem
> privaten Repo (dann braucht der ESP für den Download allerdings einen Token)
> oder mit einem separaten Gast-/IoT-WLAN.

**6.2 CI-Workflow: `.github/workflows/build.yml` anlegen**

Auf `main` wird die Firmware gebaut und als Release `v<VERSION>` mit
`firmware.bin` + `version.txt` veröffentlicht:

```yaml
name: build

on:
  push:
    branches: [main]

permissions:
  contents: write   # Release erstellen/aktualisieren

jobs:
  build:
    runs-on: ubuntu-latest
    steps:
      - uses: actions/checkout@v4

      - uses: actions/setup-python@v5
        with:
          python-version: "3.11"

      - name: PlatformIO installieren
        run: pip install -U platformio

      - name: secrets.h aus den Actions-Secrets erzeugen
        env:
          WIFI_SSID: ${{ secrets.WIFI_SSID }}
          WIFI_PASSWORD: ${{ secrets.WIFI_PASSWORD }}
        run: |
          mkdir -p include
          cat > include/secrets.h <<EOF
          #pragma once
          #define WIFI_SSID     "${WIFI_SSID}"
          #define WIFI_PASSWORD "${WIFI_PASSWORD}"
          EOF

      - name: Bauen
        run: pio run -e firmware

      - name: Version auslesen
        run: |
          VERSION=$(sed -n 's/.*FIRMWARE_VERSION "\([^"]*\)".*/\1/p' include/config.h)
          echo "$VERSION" > version.txt
          echo "VERSION=$VERSION" >> "$GITHUB_ENV"

      - name: Release veröffentlichen
        env:
          GH_TOKEN: ${{ secrets.GITHUB_TOKEN }}
        run: |
          if gh release view "v$VERSION" > /dev/null 2>&1; then
            gh release upload "v$VERSION" firmware.bin version.txt --clobber
          else
            gh release create "v$VERSION" firmware.bin version.txt \
              --title "Firmware v$VERSION" \
              --notes "Automatischer Build von main" \
              --latest
          fi
```

> Der Workflow liest die Version direkt aus `include/config.h`
> (`FIRMWARE_VERSION`) und erzeugt `secrets.h` aus den Actions-Secrets - kein
> Zugangsdaten-Commit nötig. Existiert das Release zur Version schon, werden
> nur die Assets überschrieben (`--clobber`). Erster Lauf: Push auf `main` →
> Run im **Actions**-Tab prüfen; das Release erscheint unter **Releases**.

**6.3 Branch-Schutz für `main`** _(Bild folgt)_

GitHub → **Settings → Branches** → **Add branch protection rule** (klassisch)
oder **Rules → Rulesets**:

1. Branch name pattern: `main`, **Require a pull request before merging**
   (keine direkten Commits!)
2. Optional: **Require approvals**, damit ein zweiter Blick draufwirft.

Warum? Ohne Schutz könnte jemand direkt auf `main` schieben - übers
`Pull-Request`-Tor kommen nur geprüfte Änderungen durch.

> Ab jetzt läuft der normale Workflow: eigenen Branch anlegen, Änderungen
> committen, **Pull Request** auf `main` erstellen, erst nach Review mergen.

**6.4 OTA-Modul: `include/ota_manager.h` + `src/ota_manager.cpp`**

Zwei freie Funktionen - der Zustandsautomat (Schritt 7) entscheidet, wann
geprüft wird, das Modul nur noch **wie**:

`ota_manager.h`:

```cpp
// ota_manager.h
#pragma once

bool otaCheckAvailable();   // true = Update verfügbar (Registry)
void otaPerformUpdate();    // flasht & rebootet; kehrt bei Fehler zurück
```

`ota_manager.cpp` - der Prüflauf (Version holen + Semver-Vergleich) und der
Flash-Vorgang sind getrennt:

```cpp
#include "ota_manager.h"
#include "config.h"
#include "net_manager.h" // wifiIsConnected - Verbindungsstatus gehoert zum NetManager
#include "secrets.h"     // Registry-Zugang (siehe unten)

#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClientSecure.h>

// =====================================================================
// OTA Manager (Package-Registry)
// =====================================================================

static String lastError;

namespace {

// URL ins aktuelle Release - HIER unterscheiden sich Prototyp und Kit:
//
//   Prototyp (GitLab Package Registry):
String registryUrl(const char* file) {
  String url = "https://" + String(GITLAB_HOST) +
               "/api/v4/projects/" + String(PROJECT_ID) +
               "/packages/generic/" + OTA_PACKAGE + "/latest/" + file;
  return url;
}
//
//   Kit-Ziel (GitHub Releases) - stattdessen:
//   "https://github.com/" + OTA_REPO + "/releases/latest/download/" + file
//   (OTA_REPO = "owner/repo" aus config.h; setAuthorization entfaellt)

// Kleine TLS-Puffer (2048/512) sparten auf dem ESP8266 ~14 KB Heap -
// funktionieren aber nur, wenn der Server MFLN (RFC 6066) unterstuetzt.
void configureTls(WiFiClientSecure& client) {
  if (client.probeMaxFragmentLength(GITLAB_HOST, 443, 2048)) {
    client.setBufferSizes(2048, 512);
  }
  client.setInsecure(); // Hobby-Projekt; CA-Pinning spaeter ergaenzen.
}

bool parseSemver(const String& version, int& major, int& minor, int& patch) {
  major = minor = patch = 0;
  return sscanf(version.c_str(), "%d.%d.%d", &major, &minor, &patch) >= 1;
}

bool remoteVersionIsNewer(const String& remote, const String& current) {
  int remoteMajor = 0, remoteMinor = 0, remotePatch = 0;
  int currentMajor = 0, currentMinor = 0, currentPatch = 0;

  if (!parseSemver(remote, remoteMajor, remoteMinor, remotePatch)) return false;
  parseSemver(current, currentMajor, currentMinor, currentPatch);

  if (remoteMajor != currentMajor) return remoteMajor > currentMajor;
  if (remoteMinor != currentMinor) return remoteMinor > currentMinor;
  return remotePatch > currentPatch;
}

String fetchRemoteVersion() {
  WiFiClientSecure client;
  configureTls(client);

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setTimeout(9000);
  http.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN); // GitLab-Registry; GitHub-Release: entfaellt

  if (!http.begin(client, registryUrl("version.txt"))) {
    lastError = "HTTP begin fehlgeschlagen";
    return "";
  }

  const int httpCode = http.GET();
  if (httpCode != HTTP_CODE_OK) {
    lastError = "Versionscheck HTTP " + String(httpCode);
    http.end();
    return "";
  }

  String remoteVersion = http.getString();
  remoteVersion.trim();
  http.end();
  return remoteVersion;
}

} // namespace

bool otaCheckAvailable() {
  lastError = "";

  if (!wifiIsConnected()) {
    lastError = "Kein WLAN";
    return false;
  }

  const String remoteVersion = fetchRemoteVersion();
  if (remoteVersion.length() == 0) {
    Serial.printf("[OTA] %s\n", lastError.c_str());
    return false;
  }

  if (!remoteVersionIsNewer(remoteVersion, FIRMWARE_VERSION)) {
    Serial.printf("[OTA] aktuell (%s = %s)\n", FIRMWARE_VERSION,
                  remoteVersion.c_str());
    return false;
  }

  Serial.printf("[OTA] Update %s -> %s verfuegbar\n", FIRMWARE_VERSION,
                remoteVersion.c_str());
  return true;
}

void otaPerformUpdate() {
  lastError = "";

  WiFiClientSecure binClient;
  configureTls(binClient);

  HTTPClient httpBin;
  httpBin.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpBin.setTimeout(30000);
  httpBin.setAuthorization(DEPLOY_USER, DEPLOY_TOKEN); // GitHub-Release: entfaellt

  if (!httpBin.begin(binClient, registryUrl("firmware.bin"))) {
    lastError = "Firmware-Download nicht moeglich";
    Serial.printf("[OTA] %s\n", lastError.c_str());
    return;
  }

  ESP8266HTTPUpdate updater;
  updater.rebootOnUpdate(true);

  const HTTPUpdateResult result = updater.update(httpBin);
  httpBin.end();

  if (result == HTTP_UPDATE_FAILED) {
    lastError = updater.getLastErrorString();
    Serial.printf("[OTA] fehlgeschlagen (%d): %s\n", updater.getLastError(),
                  lastError.c_str());
  }
  // rebootOnUpdate(true): bei Erfolg kommt hierher keine Rueckkehr mehr.
}
```

Dazu in `include/secrets.h` (bzw. `secrets.example.h` als Vorlage) den
Registry-Zugang - bei der GitLab-Variante des Prototyps:

```cpp
#define GITLAB_HOST   "..."
#define PROJECT_ID    "..."
#define DEPLOY_USER   "..."
#define DEPLOY_TOKEN  "..."
```

> Für das **GitHub-Kit-Ziel** entfallen alle vier Zeilen: `latest/download`
> eines öffentlichen Releases braucht keinen Token. Dann genügt in
> `config.h` eine Konstante `OTA_REPO = "owner/repo"` und die URL-Variante
> aus dem Kommentar oben.

**6.5 Test in `src/main.cpp` - alle 5 min prüfen (Testphase)**

```cpp
#include <Arduino.h>
#include "config.h"
#include "net_manager.h"
#include "ota_manager.h"

void setup() {
  Serial.begin(115200);
  IPAddress ip;
  wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip);
  timeSync();
  Serial.printf("Firmware-Version: %s\n", FIRMWARE_VERSION);
}

void loop() {
  static unsigned long lastCheck = 0;
  // Testphase: alle 5 Minuten (spaeter uebernimmt das der 24h-Ticker aus gpio)
  if (millis() - lastCheck >= 5UL * 60UL * 1000UL) {
    lastCheck = millis();
    if (wifiIsConnected() && otaCheckAvailable()) {
      otaPerformUpdate();  // flasht & rebootet bei Erfolg
    }
  }
  delay(1000);
}
```

> In der Referenz übernimmt die Taktung der 24-h-`Ticker` aus
> `timersInit()`: `takeOtaDueFlag()` wird `true`, der Zustandsautomat
> (Schritt 7) geht in den State `CHECK_OTA` - genau diese Struktur bauen wir
> als Nächstes. Für den Test hier reicht der `millis()`-Vergleich, damit du
> nicht bis zum nächsten Tag warten musst.

**6.6 Test: Workflow + automatisches Update**

1. `FIRMWARE_VERSION` in `include/config.h` erhöhen - suche die Zeile
   `#define FIRMWARE_VERSION "1.2.0"` und setze z. B. `"1.3.0"`. Nur eine
   höhere Semver-Nummer löst den OTA-Trigger aus!
2. Änderung über einen Pull Request auf `main` mergen (6.3!) → Workflow läuft.
3. Im **Actions**-Tab wird der Run grün; unter **Releases** erscheint
   `v1.3.0` mit `firmware.bin` + `version.txt`.
4. Auf dem Board im Seriell-Monitor beobachten:

```
[OTA] Pruefe auf Update …
[OTA] aktuell (1.2.0 = 1.2.0)      ← nichts Neues
… (Firmware erscheint als Release auf GitHub)
[OTA] Update 1.2.0 -> 1.3.0 verfuegbar
[OTA] (flash & reboot)             ← ladet & flasht, Reboot
Firmware-Version: 1.3.0            ← nach dem Neustart
```

So weiß man über die Seriell-Ausgabe, ob das Update durchlief.

> **Achtung Partitionen:** Der OTA-Bereich ändert die Partitionstabelle
> **nicht**. Beim Wechsel von `default.csv` auf `min_spiffs.csv` einmalig per
> USB flashen (siehe README). Downgrades sind bewusst nicht möglich
> (Semver-Vergleich).

**6.7 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: OTA - CI, Releases, ota_manager (check/perform)"
git tag T06_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] WLAN-Secrets (`WIFI_SSID`, `WIFI_PASSWORD`) als Repository secrets angelegt
- [ ] `.github/workflows/build.yml` angelegt; Workflow baut + veröffentlicht Release mit `firmware.bin`/`version.txt`
- [ ] Branch-Schutz für `main` (kein Direkt-Push, nur Pull Requests)
- [ ] `ota_manager.h/.cpp` compiliert; `otaCheckAvailable()`/`otaPerformUpdate()` in Nutzung
- [ ] Update-Test: Version erhöhen → Workflow → serielle Meldung mit neuer Versionsnummer
- [ ] Commit + Tag `T06_01` gesetzt und gepusht

### 7. Kombinieren - Zustandsautomat & Gesamtsystem

**Ziel:** alle Module in einem **nicht-blockierenden Zustandsautomat**
zusammenführen. In drei Etappen:

1. **Werkzeugkasten** - die Highlevel-Funktionen aller Module auf einen Blick
2. **Skelett** - der Automat läuft erst nur mit `Serial.print` und
   Tasterdruck als Transition
3. **Verdrahten** - die echten Funktionen wandern State für State in die
   Handler

**Voraussetzungen**
- Schritte 2-6 umgesetzt: `gpio`/`audio`/`display_manager`/`display_figures`/
  `net_manager`/`efa_client`/`ota_manager`
- WLAN + Haltestellen laufen (Schritt 5), OTA-Pipeline steht (Schritt 6)

**7.1 Der Werkzeugkasten: Highlevel-Funktionen aller Module**

Bevor der Automat gebaut wird: Das ist die komplette API, die jetzt existiert.
Der Zustandsautomat ruft **nur diese Funktionen** - er selbst enthält keine
Hardware-Details mehr.

| Modul | Funktion | Aufgabe |
| :--- | :--- | :--- |
| `gpio` | `gpioInit()` / `timersInit()` | Taster + Interrupt, 40-s-/24-h-Ticker |
| | `readButtonGesture()` | Entprellt: SHORT / DOUBLE / LONG / LONG_REPEAT |
| | `readLdrRaw()` / `readLdrScaled()` | EMA-geglätteter LDR-Wert |
| | `takeFetchDueFlag()` / `takeOtaDueFlag()` | Timer-Flags abholen (read & clear) |
| `audio` | `audioInit()` / `audioUpdate()` | Ton-Engine; `audioUpdate()` in **jedem** State rufen |
| | `audioPlaySound(id)` | Klick / Bestätigung / Alarm-Loop / Start-Melodie |
| | `audioPauseTone()` / `audioStop()` | Ton aus für blockierende Phasen / ganz aus |
| `display_manager` | `displayInit()` | Panel + Backlight + Startbildschirm |
| | `displayRenderActivePage(ctx)` | Seiten-Weiche (Board, später Menü/Firmware) |
| | `displayShowStatus(t, sub)` | Lade-/Statusbild (WLAN, OTA …) |
| | `displayShowError(error)` | Fehlerbitmaske als Fehlerbild |
| | `displayApplyBrightness(ldr, f)` | LDR + Nutzer-Faktor → PWM-Duty |
| | `displaySetFetching(active)` | grüner Fetch-Punkt im Board-Header |
| `net_manager` | `wifiConnect(ms, &ip)` / `wifiIsConnected()` | WLAN aufbauen / Status |
| | `timeSync()` / `isTimeSynced()` | NTP + POSIX-Zeitzone |
| `efa_client` | `efaInit()` | Stationen/Filter aus `config.h` prüfen |
| | `efaFetchDepartures()` | alle Stationen abfragen, filtern, sortieren |
| | `efaDepartures()` | letzter Stand (`std::vector<Departure>`) |
| `ota_manager` | `otaCheckAvailable()` | gibt es eine neuere Version? |
| | `otaPerformUpdate()` | herunterladen, flashen, rebooten |

Dazu der gemeinsame Laufzeit-Zustand: die **globale `AppContext ctx`**
(Seite, Einstellungen, Alarm-Flags) und die **`ErrorCode error`-Bitmaske** -
beide leben in `main.cpp`, Module bekommen `ctx` als Parameter bzw. lesen
`ctx.volume` per `extern`.

> Die Referenz ergänzt sechs weitere Module (`boot_check`, `ui_controller`,
> `settings`, `alarm`, `sleep_manager`, `menu_item`) - deren Funktionen lernen
> wir in 7.5 kennen. Der Automat unten läuft auch ohne sie.

**7.2 Erst nachdenken: welche Zustände?** _(Bild: State-Diagramm folgt)_

Nicht jede „Aktion" ist ein Zustand - und die Liste ist offen zum Diskutieren:

| Kandidat | State oder Aktion? | Begründung |
| :--- | :--- | :--- |
| `INIT` | **State** (einmalig) | Hardware prüfen; Fehler können früh zu SYS_ERROR führen |
| `CONNECTING` | **State** | WLAN kann dauerhaft weg sein → Retry-Pfad nötig |
| `CHECK_OTA` | **State** | nur alle 24 h; eigener Takt (Ticker-Flag) |
| `PERFORM_UPDATE` | **State** | Download + Flashen; bei Erfolg rebootet das Board |
| `FETCH_DISPLAY` | **State** | alle 40 s; blockiert kurz (TLS-Puffer) |
| `render` | **Aktion** | nach dem Fetch, gehört zu `FETCH_DISPLAY` |
| `IDLE` | **State** | Standardzustand: Gesten, Dimmen, Takte abfragen |
| `dim_brightness` | **Aktion** | im `IDLE` periodisch (LDR), kein eigener State |
| `LIGHT_SLEEP` | **State** | Referenz: Nacht + dunkel + inaktiv |
| `SYS_ERROR` | **State** | Fehlerbild + Neustart per Taster |

> Es gibt bewusst **keine** parallelen Zustände: EFA- und OTA-Verkehr nutzen
> beide TLS-Puffer (ESP8266 hat nur ~40 KB Heap) - nie gleichzeitig.
> Blockieren nur der Fetch/Update, die `loop()` bleibt sonst nicht-blockierend.

**7.3 `types.h` ergänzen (Teil 4): `SystemState`**

```cpp
// =====================================================================
// HAUPT-ZUSTANDSAUTOMAT (System-Ebene)
// =====================================================================
enum class SystemState {
  INIT,
  CHECK_OTA,
  PERFORM_UPDATE,
  FETCH_DISPLAY,
  IDLE,
  LIGHT_SLEEP,
  CONNECTING,
  SYS_ERROR
};
```

**7.4 Skelett: der Automat mit `Serial.print` only**

Erst die Struktur - **jeder State ist eine eigene Funktion** (`run*()`), der
`switch` in `loop()` ist nur die Weiche. Als Verhalten genügt: Meldung im
Monitor, Tasterdruck im `IDLE` löst den Fetch-State aus:

```cpp
#include <Arduino.h>
#include "types.h"
#include "gpio.h"

// System-Globale
ErrorCode   error = NO_ERR;
SystemState state = SystemState::INIT;
AppContext  ctx;

// ---- State-Handler (eine Funktion pro State) ----
static void runInit();
static void runCheckOta();
static void runPerformUpdate();
static void runFetchDisplay();
static void runIdle();
static void runLightSleep();
static void runConnecting();
static void runSysError();

void setup() {
  Serial.begin(115200);
  Serial.println("[BOOT] catch-it Skelett");
  state = SystemState::INIT;
}

void loop() {
  switch (state) {
    case SystemState::INIT:           runInit();           break;
    case SystemState::CHECK_OTA:      runCheckOta();       break;
    case SystemState::PERFORM_UPDATE: runPerformUpdate();  break;
    case SystemState::FETCH_DISPLAY:  runFetchDisplay();   break;
    case SystemState::IDLE:           runIdle();           break;
    case SystemState::LIGHT_SLEEP:    runLightSleep();     break;
    case SystemState::CONNECTING:     runConnecting();     break;
    case SystemState::SYS_ERROR:
    default:                          runSysError();       break;
  }
}

// --- Skelett: nur Meldungen + Folgestate setzen ---
static void runInit()          { Serial.println("[STATE] INIT");           state = SystemState::CONNECTING; }
static void runConnecting()    { Serial.println("[STATE] CONNECTING");     state = SystemState::CHECK_OTA;  }
static void runCheckOta()      { Serial.println("[STATE] CHECK_OTA");      state = SystemState::FETCH_DISPLAY; }
static void runPerformUpdate() { Serial.println("[STATE] PERFORM_UPDATE"); state = SystemState::IDLE;  }
static void runFetchDisplay()  { Serial.println("[STATE] FETCH_DISPLAY (blockiert ca. 9 s beim echten Fetch)"); state = SystemState::IDLE; }
static void runLightSleep()    { Serial.println("[STATE] LIGHT_SLEEP");    state = SystemState::IDLE;  }
static void runSysError()      { Serial.println("[STATE] SYS_ERROR");      state = SystemState::INIT;  }

static void runIdle() {
  Serial.println("[STATE] IDLE - SHORT druecken fuer Fetch");
  if (readButtonGesture() == ButtonGesture::SHORT_PRESS) {
    state = SystemState::FETCH_DISPLAY;   // Tasterdruck als Transition
  }
  delay(200);
}
```

> **Warum eine Funktion pro State?** Der `switch` bleibt auf einen Blick
> lesbar (das ist die State-Map), und jeder Handler kann für sich entwickelt
> und getestet werden - genau so baut die Referenz es (`runInit()`,
> `runIdle()`, … in `src/main.cpp`).
>
> **Warum kein `delay(FETCH_PERIOD_MS)`?** Dann würde der Taster nie
> abgefragt und das Dimmen nie laufen. Der Automat fragt in `IDLE`
> regelmäßig ab, **ob** etwas fällig ist - so bleibt alles nebenläufig.

**7.5 Verdrahten: die echten Funktionen in die Handler**

Jetzt kommt das Zusammenbauen. Der komplette `src/main.cpp` - so sieht er
auch in der Referenz aus (dort zusätzlich die Module aus 7.6):

```cpp
#include <Arduino.h>
#include "types.h"
#include "gpio.h"
#include "audio.h"
#include "display_manager.h"
#include "net_manager.h"
#include "ota_manager.h"
#include "efa_client.h"

// =====================================================================
// System-Globale (einziger geteilter Zustand neben AppContext)
// =====================================================================

ErrorCode   error = NO_ERR;             // Fehler-Bitmaske (wird verODERt)
SystemState state = SystemState::INIT;
AppContext  ctx;                        // audio liest ctx.volume per extern

// Zaehler fuer sichtbare WLAN-Retrys im CONNECTING-State (0 = erster Versuch)
static uint8_t wifiRetryCount = 0;

// Start-Melodie nur einmal, beim ersten IDLE-Betreten
static bool startupJinglePlayed = false;

// =====================================================================
// Forward Declarations for State Handlers (eine Funktion pro State)
// =====================================================================

static void runInit();
static void runCheckOta();
static void runPerformUpdate();
static void runFetchDisplay();
static void runIdle();
static void runLightSleep();
static void runConnecting();
static void runSysError();
static bool takeBackgroundState(SystemState& next);

void setup() {
  Serial.begin(115200);

  timersInit();                    // 40-s- + 24-h-Ticker (gpio)
  state = SystemState::INIT;       // Hardware-Init passiert IM State INIT
}

void loop() {
  // Audio in JEDEM State (nicht-blockierend): der Boot-Beep endet so
  // nach 80 ms auch waehrend INIT/CHECK_OTA, und Tone stocken nirgends.
  // In blockierenden Calls (Fetch/OTA) laeuft es bewusst nicht - davor
  // pausiert audioPauseTone() den Ton.
  audioUpdate();

  switch (state) {
    case SystemState::INIT:           runInit();           break;
    case SystemState::CHECK_OTA:      runCheckOta();       break;
    case SystemState::PERFORM_UPDATE: runPerformUpdate();  break;
    case SystemState::FETCH_DISPLAY:  runFetchDisplay();   break;
    case SystemState::IDLE:           runIdle();           break;
    case SystemState::LIGHT_SLEEP:    runLightSleep();     break;
    case SystemState::CONNECTING:     runConnecting();     break;
    case SystemState::SYS_ERROR:
    default:                          runSysError();       break;
  }
}

// =====================================================================
// State Handlers
// =====================================================================

static void runInit() {
  // Hardware-Init mit Fehlerpfad. Die Referenz delegiert das an
  // bootCheckRun() und zeigt dabei die Checkliste aus Schritt 4.
  if (!displayInit()) error |= DISPLAY_ERR;
  if (!gpioInit())    error |= GPIO_ERR;
  if (!audioInit())   error |= AUDIO_ERR;
  if (!efaInit())     error |= SYS_ERR;   // STATIONS-Konfiguration pruefen

  if (error & (GPIO_ERR | DISPLAY_ERR | SYS_ERR)) state = SystemState::SYS_ERROR;
  else                                            state = SystemState::CONNECTING;
}

static void runConnecting() {
  IPAddress ip;
  displayShowStatus("WLAN", "verbinde...");
  if (wifiConnect(WIFI_CONNECT_TIMEOUT_S * 1000, &ip) && timeSync()) {
    error &= ~WIFI_ERR;
    wifiRetryCount = 0;
    const String ipStr = ip.toString();
    displayShowStatus("WLAN", ipStr.c_str());
    state = SystemState::CHECK_OTA;
  } else {
    // Fehlversuch sichtbar halten (mit Versuchsnummer), dann erneut
    error |= WIFI_ERR;
    ++wifiRetryCount;
    const String msg = "fehlgeschlagen (" + String(wifiRetryCount) + ")";
    displayShowStatus("WLAN", msg.c_str());
    delay(2000); // bewusst blockierend: Fehlerbild soll lesbar bleiben
  }
}

static void runCheckOta() {
  if (otaCheckAvailable()) {
    state = SystemState::PERFORM_UPDATE;
    return;
  }
  // Pruefung gelaufen (egal ob Update vorhanden): ein aelteres
  // OTA_ERR aus einem fehlgeschlagenen Update ist entwertet
  error &= ~OTA_ERR;
  state = SystemState::FETCH_DISPLAY;
}

static void runPerformUpdate() {
  displayShowStatus("OTA", "Update wird heruntergeladen");
  otaPerformUpdate();
  error |= OTA_ERR; // nur bei Fehler erreicht - Erfolg rebootet in ota_manager
  state = SystemState::IDLE;
}

static void runFetchDisplay() {
  audioPauseTone(); // blockierende Phase: Ton aus, Zustand bleibt erhalten
  if (ctx.currentPage == UiPage::MAIN_BOARD) {
    displaySetFetching(true);
  }

  if (efaFetchDepartures()) {
    error &= ~EFA_ERR; // frischer Stand: alten Fetch-Fehler entwerten
    displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);
    displayRenderActivePage(ctx);
  } else {
    displaySetFetching(false);
    error |= EFA_ERR;
  }
  state = SystemState::IDLE;
}

static void runIdle() {
  // Start-Melodie nur einmal, beim ersten IDLE-Betreten: audioUpdate
  // schaltet dort die Noten weiter - in den blockierenden Boot-States
  // (OTA-Check, Fetch) wuerde die Melodie stocken
  if (!startupJinglePlayed) {
    startupJinglePlayed = true;
    audioPlaySound(SOUND_START);
  }

  // 1) Eingabe & Anzeige (Referenz: handleUiInput + alarmCheck hier)
  const ButtonGesture gesture = readButtonGesture();
  if (gesture == ButtonGesture::SHORT_PRESS) {
    audioPlaySound(SOUND_CLICK);
    ctx.refreshRequested = true;   // manueller Daten-Refresh (Board)
  }
  displayApplyBrightness(readLdrRaw(), ctx.brightnessFactor);

  // 2) Hintergrund-Tasks nur starten, wenn die UI frei ist
  //    (Referenz: Gate via uiIsBusy(ctx))
  SystemState next;
  if (takeBackgroundState(next)) state = next;
}

static void runLightSleep() {
  // Referenz: enterLightSleep() - blockiert bis Tasterdruck, 06:00 oder
  // Raumlicht. Ohne das sleep_manager-Modul bleibt der State ein Platzhalter.
  Serial.println("[SLEEP] Platzhalter - Referenz: enterLightSleep()");
  delay(1000);
  state = SystemState::FETCH_DISPLAY;
}

static void runSysError() {
  // Fehlerbild bleibt stehen (displayShowError zeichnet nur bei
  // Aenderung neu); Kurzdruck startet das Kit neu
  displayShowError(error);
  if (readButtonGesture() == ButtonGesture::SHORT_PRESS) ESP.restart();
}

// =====================================================================
// Private Helper Functions
// =====================================================================

// Waehlt den naechsten Hintergrund-State oder bleibt in IDLE
static bool takeBackgroundState(SystemState& next) {
  // Reihenfolge: manueller Refresh vor periodischen Takten vor Schlaf
  if (ctx.refreshRequested) {         // SHORT auf Board: manueller Daten-Refresh
    ctx.refreshRequested = false;
    next = wifiIsConnected() ? SystemState::FETCH_DISPLAY
                             : SystemState::CONNECTING;
    return true;
  }
  if (!wifiIsConnected()) {           // WLAN verloren -> neu verbinden
    next = SystemState::CONNECTING;
    return true;
  }
  if (takeOtaDueFlag()) {             // 24h-Takt: OTA-Check
    next = SystemState::CHECK_OTA;
    return true;
  }
  if (takeFetchDueFlag()) {           // 40s-Takt: EFA-Abruf
    next = SystemState::FETCH_DISPLAY;
    return true;
  }
  // Referenz ergaenzt hier: shouldEnterLightSleep(ctx) -> LIGHT_SLEEP
  return false; // nichts faellig -> in IDLE bleiben
}
```

Was jetzt auf dem Board passiert - und warum die Reihenfolge stimmt:

- **`setup()` macht fast nichts** - die Hardware-Init läuft im State `INIT`,
  damit Fehler (Bitmaske!) sauber zu `SYS_ERROR` führen und die Checkliste
  (Referenz) anzeigen kann.
- **`audioUpdate()` oben in `loop()`**, vor dem `switch` - der Ton läuft in
  jedem State weiter; nur die blockierenden Phasen pausieren ihn explizit
  (`audioPauseTone()`).
- **Taktung über Ticker-Flags:** `timersInit()` startet die 40-s-/24-h-Ticker;
  `takeBackgroundState()` fragt die Flags ab - die Priorität ist dokumentiert:
  manueller Refresh → WLAN-Check → OTA → Fetch → (Referenz: Schlaf).
- **Fehler werden verODERt** (`error |= …`) und bei Erfolg gezielt entwertet
  (`error &= ~EFA_ERR`) - so weiß `SYS_ERROR` immer, was wirklich kaputt ist.

**7.6 Ausblick: die Referenz-Module (Level 3/4)**

Der Automat oben läuft komplett. Die Referenz (`solution`-Branch) ergänzt
sechs Module - die Verdrahtungspunkte sind genau markiert:

| Modul | Funktionen | Verdrahtung im Automat |
| :--- | :--- | :--- |
| `boot_check` | `bootCheckRun()` | `runInit()`: prüft Display/GPIO/Audio/Dateisystem/WLAN/Zeit und rendert dabei die Checkliste aus Schritt 4 |
| `settings` | `settingsInit()` / `settingsSave(ctx)` / `settingsResetDefaults(ctx)` | `runInit()`: Einstellungen laden; Speichern nach Menü-Änderungen (LittleFS, Version+Checksumme) |
| `ui_controller` | `pollButtonGesture()` / `handleUiInput(gesture, ctx)` / `checkUiTimeout(ctx)` / `uiIsBusy(ctx)` | `runIdle()`: Gesten → Seiten (Menü, Param-Edit, Firmware-Info), 5-min-Auto-Rückkehr, `uiIsBusy` als Gate vor Hintergrund-Tasks |
| `alarm` | `alarmCheck(ctx)` / `alarmUpdate(ctx)` / `alarmSnooze(ctx)` | `runIdle()`: `alarmCheck`; `loop()`: `alarmUpdate(ctx)` neben `audioUpdate()`; Snooze per Gesten (Bediensprache: `docs/gui.md`) |
| `sleep_manager` | `shouldEnterLightSleep(ctx)` / `enterLightSleep()` | `takeBackgroundState()`: letzte Priorität; `runLightSleep()`: `enterLightSleep()` + `ctx.lastInteractionMs = millis()` |
| `menu_item` | `menuItemInfo(item)` | Metadaten-Tabelle (Label/Wert/Schritt) für Menü-Renderer, Eingabe und Persistenz - eine Änderung an einem Parameter = eine Stelle |

Damit sind die Gesten-Level komplett: **SHORT** = Board-Refresh/Scrollen,
**DOUBLE** = auswählen bzw. Alarm an/aus auf dem Board, **LONG** = Menü
auf/zu, **LONG_REPEAT** = Wert-Ramp im Param-Edit.

**7.7 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: Kombinieren - Zustandsautomat (Skelett -> echte Funktionen)"
git tag T07_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] Werkzeugkasten (7.1) gelesen - alle Funktionen zugeordnet
- [ ] Zustände diskutiert (7.2) & `SystemState` in `types.h` ergänzt
- [ ] Skelett-Automat (7.4) lief: State-Meldungen im Monitor, SHORT löst Fetch-State aus
- [ ] Echter Automat (7.5): Boot → WLAN → OTA-Check → Board mit Abfahrten
- [ ] SHORT im IDLE löst einen manuellen Refresh aus (mit Klick-Ton)
- [ ] Fehlerpfad: WLAN aus → „fehlgeschlagen (n)" → Automat versucht erneut
- [ ] Ausblick (7.6): Referenz-Module + Verdrahtungspunkte bekannt
- [ ] Commit + Tag `T07_01` gesetzt und gepusht
