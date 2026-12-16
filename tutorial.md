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
- USB-C-Breakout mit 5,1-kΩ-Widerständen auf CC1/CC2
- Schrauben-Set für das 3D-Druck-Gehäuse

**Werkzeug**
- Lötkolben + Lötzinn (ggf. Entlötlitze)
- Heißklebepistole
- Seitenschneider / Abisolierzange
- Schraubendreher (passende Größe)
- optional: Multimeter für Durchgangsprüfung

> 📸 **Bilder folgen später:** Fotos bzw. die IPT-Datei (3D-Modell) werden
> nachgereicht und hier an den markierten Stellen eingebaut.

1. **Pin-Leisten auf den ESP löten** - zuerst die Stiftleisten auf den
   NodeMCU v1.0 löten; erleichtert das spätere Stecken/Service. _(Bild folgt)_
2. **Verdrahtung legen** - Leitungen gemäß Schaltplan sortieren und auf Länge
   bringen (Display, Buzzer, Taster, LDR, USB-C-Port). _(Bild folgt)_
3. **Bauteile ins Gehäuse einkleben** - USB-Port, Taster, LDR und
   Lautsprecher (Piezo) in ihre Aussparungen einkleben. _(Bild folgt)_
4. **Leitungen kürzen** - überstehende Drahtenden auf die nötige Länge kürzen
   (vermeidet Kabelsalat im Gehäuse). _(Bild folgt)_
5. **Display-Leitungen durch den Mast führen** - die Kabel des Displays vor dem
   Verlöten durch den Mast (pole) fädeln; das Display selbst kommt zuletzt.
   _(Bild folgt)_
6. **Komponenten verlöten** - alle Anschlüsse (ESP, Display, Buzzer, Taster,
   LDR, USB-C) verlöten; Polung und LDR-Teiler laut Schaltplan prüfen.
   _(Bild folgt)_
7. **Erster Einschalt-Test** - Board mit Strom versorgen; die Test-Firmware ist
   schon aufgespielt. Stromquelle: Micro-USB genügt für den Test (im Gehäuse
   läuft das Kit später über die externe USB-C-Buchse an `VIN`/`GND`).
   - **Check vor dem Einschalten:** `3V3`/`GND` nirgends vertauscht, Taster
     (`GPIO0`) beim Einschalten nicht gedrückt halten, Display nur mit 3,3 V
     versorgen, LDR-Teiler auf ≤ 1 V (Peak), USB-C-Breakout mit 5,1 kΩ auf
     CC1/CC2.
   - **Bestanden, wenn:** Display ein Testbild zeigt, der Buzzer einen Ton
     ausgibt, der Taster eine sichtbare Reaktion auslöst (LED/Seriell) und
     der LDR-Wert sich mit dem Licht ändert (Seriell-Monitor). _(Bild folgt)_
8. **Bei Erfolg: ausschalten, Display einkleben** - Spannung weg, dann das
   Display in seinen Halter einkleben. _(Bild folgt)_
9. **Display-Halter an den Mast schrauben, Hut aufsetzen** - Oberteil
   zusammensetzen (Mast + Hut). _(Bild folgt)_
10. **Mast in den Sockel schrauben, ESP am Sockel festschrauben** - unteres
    Gehäuseteil montieren. _(Bild folgt)_
11. **Erneut einschalten (Endkontrolle)** - finaler Funktionstest im fertigen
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

### 3. HW-Test - GPIO-, Audio-Modul, LDR & Button-Interrupt

**Ziel:** erste eigene Module (`.h`/`.cpp`) bauen - GPIO-Handling (get/set),
Audio mit abstrakt benannter Ton-Sequenz - und LDR + Button über `main.cpp`
verdrahten. Interrupt statt Polling!

**Voraussetzungen**
- Schritt 2 abgeschlossen (`config.h` mit Pins ausgefüllt)
- Button an `GPIO0` (INPUT_PULLUP), Buzzer an `GPIO4`, LDR an `A0`

**3.1 GPIO-Modul: `include/gpio.h` + `src/gpio.cpp`**

`gpio.h`:

```cpp
#pragma once
#include <Arduino.h>

void gpioInit();
bool gpioReadButton(); // true = gedrückt
int  gpioReadLdr();    // 0..1023
void gpioSetLed(bool on); // Beispiel für „set“ (Onboard-LED, GPIO2)
```

`gpio.cpp`:

```cpp
#include "gpio.h"
#include "config.h"

void gpioInit() {
  pinMode(PIN_BUTTON, INPUT_PULLUP); // GPIO0 gegen GND
  pinMode(PIN_LED, OUTPUT);          // GPIO2 = Onboard-LED
}

bool gpioReadButton() {
  return digitalRead(PIN_BUTTON) == LOW; // Pull-up: gedrückt = LOW
}

int gpioReadLdr() {
  return analogRead(PIN_LDR); // A0, 0..1023
}

void gpioSetLed(bool on) {
  digitalWrite(PIN_LED, on ? HIGH : LOW);
}
```

> Das GPIO-Modul bündelt alles ein/aus-Lesen und -Setzen. „get“ =
> Zustände lesen, „set“ = Ausgänge schreiben. Dafür braucht es in
> `config.h` noch `PIN_LED` (GPIO2/D4, Onboard-LED - siehe Schritt 2.4).

**3.2 Audio-Modul: `include/audio.h` + `src/audio.cpp`**

Hier leben `tone()`-Wrapper **und** die Ton-Sequenzen. Hauptsache: Der Aufrufer
nutzt nur den abstrakten Namen, nicht die Noten.

`audio.h`:

```cpp
#pragma once
#include <Arduino.h>

void audioInit();
void audioPlayTone(int frequency, int durationMs);
void audioPlayButtonTone(); // abstrakter Name
```

`audio.cpp`:

```cpp
#include "audio.h"
#include "config.h"

void audioInit() {
  pinMode(PIN_BUZZER, OUTPUT);
}

void audioPlayTone(int frequency, int durationMs) {
  tone(PIN_BUZZER, frequency, durationMs);
  delay(durationMs + 10);
  noTone(PIN_BUZZER);
}

// Abstrakter Name - die eigentliche Melodie liegt NUR hier.
void audioPlayButtonTone() {
  audioPlayTone(880, 80);   // Bestätigungston
  delay(60);
  audioPlayTone(1175, 120); // zweiter Ton
}
```

**3.3 LDR in `main.cpp` - Seriell-Ausgabe**

```cpp
#include <Arduino.h>
#include "gpio.h"

void setup() {
  Serial.begin(115200);
  gpioInit();
}

void loop() {
  int ldr = gpioReadLdr();
  Serial.printf("LDR: %d\n", ldr); // ändert sich mit dem Licht
  delay(500);
}
```

**3.4 Button-Interrupt - mit Flag statt Seriell in der ISR**

Ein Interrupt ruft eine Funktion bei *Änderung* auf (kein Polling). Wichtig:
**Die ISR muss kurz sein** - kein `Serial` darin! Stattdessen setzt sie nur ein
Flag, das in `loop()` abgearbeitet wird.

**3.5 Ton bei Tastendruck über `main.cpp`**

```cpp
#include <Arduino.h>
#include "config.h"
#include "gpio.h"
#include "audio.h"

volatile bool buttonHit = false; // wird in der ISR gesetzt

void ICACHE_RAM_ATTR onButtonPressed() { // ISR: nur Flag setzen!
  buttonHit = true;
}

void setup() {
  Serial.begin(115200);
  gpioInit();
  audioInit();
  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON), onButtonPressed, FALLING);
}

void loop() {
  int ldr = gpioReadLdr();
  Serial.printf("LDR: %d\n", ldr);

  if (buttonHit) {          // Flag im Hauptprogramm abarbeiten
    buttonHit = false;
    Serial.println("Button gedrückt!");
    audioPlayButtonTone();  // abstrakter Name aus audio.cpp
  }

  delay(50);
}
```

> **Warum Flag statt Seriell in der ISR?** Die ISR unterbricht den normalen
> Ablauf; teure Aufrufe (`Serial`, `delay`) können dort stören. Flag setzen →
> im `loop()` reagieren ist die saubere Lösung.
>
> **Entprellen (Debouncing):** Ein Taster „prellt" beim Ein-/Ausschalten. Für
> den Anfang genügt das Flag; sauberes Entprellen kommt in Schritt 7/Level 4.

**3.6 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: HW-Test - GPIO/Audio-Modul, LDR, Button-Interrupt"
git tag T03_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] `gpio.h`/`gpio.cpp` mit get-Funktionen (Button, LDR) angelegt
- [ ] `audio.h`/`audio.cpp` mit Ton-Funktion + Sequenz (abstrakter Name) angelegt
- [ ] LDR-Wert erscheint im Seriell-Monitor und ändert sich mit dem Licht
- [ ] Button-Druck setzt ein Flag (ISR bleibt kurz)
- [ ] Button-Druck spielt die Ton-Sequenz aus `audio.cpp` ab
- [ ] Commit + Tag `T03_01` gesetzt und gepusht

### 4. Display - LovyanGFX, Grundfunktionen & statisches Design

**Ziel:** das ST7789-Display (170×320) zum Laufen bringen - Bibliothek
einbinden, eigenes Display-Modul bauen, Farbtest, Text + Verkehrsmittel-
Symbole und am Ende eine statische Abfahrtsanzeige.

**Voraussetzungen**
- Schritt 3 abgeschlossen; `config.h` um die Display-Pins erweitert (s. 4.2)
- Display verdrahtet laut README („Verdrahtung") - SCK/D5, CS/D8, DC/D0, BL/D1 …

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

> **Warum LovyanGFX?** Schneller SPI-Treiber für ST7789, gute Fonts,
> Sprites und Software-Backlight - die Referenz-Firmware nutzt dieselbe
> Bibliothek, der Lerncode bleibt kompatibel.

**4.2 Display-Abschnitt in `config.h` ergänzen**

CS/DC/BL hast du in 2.4 schon eingetragen - hier kommen SPI, Reset und die
Panel-Geometrie dazu:

```cpp
// ===== Display (ST7789 170x320, SPI) =====
// SPI-Bus (HW-SPI, fest)
constexpr int PIN_SCK  = 14; // D5 (fest)
constexpr int PIN_MOSI = 13; // D7 (fest)
constexpr int PIN_MISO = -1; // kein MISO nötig
// Steuerleitungen (aus 2.4 übernehmen!)
constexpr int PIN_DC   = ; // ?? D/C - Lösung: 16 (D0)
constexpr int PIN_CS   = ; // ?? Chip Select - Lösung: 15 (D8)
constexpr int PIN_RST  = -1; // RES am HW-RST
constexpr int PIN_BL   = ; // ?? Backlight - Lösung: 5 (D1, PWM-fähig)
// GPIO12 nach SPI-Init freigeben (für spätere Nutzung)
constexpr int PIN_GPIO12_FREE = 12;

// SPI-Takt (8 MHz stabil für Dupont-Verdrahtung)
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
constexpr int  TFT_ROTATION  = 1; // Querformat
```

**4.3 Display-Modul: `include/display_manager.h` + `src/display_manager.cpp`**

`display_manager.h`:

```cpp
#pragma once
#include <Arduino.h>
#include <stdint.h>
#include "config.h"

class DisplayManager {
public:
  void init();
  void clear(uint16_t color = COL_BLACK);
  void fill(uint16_t color);   // Vollbild (Test)
  void drawString(const char* text, int x, int y,
                  uint8_t size = 2, uint16_t color = COL_WHITE);
  void setRotation(int rotation);
  int width() const;
  int height() const;
private:
  bool _initialized = false;
};
```

`display_manager.cpp`:

```cpp
#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include "config.h"
#include "display_manager.h"

// Panel-Konfiguration (ST7789 170x320) - Werte aus config.h
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  LGFX() {
    auto b = _bus.config();      // SPI-Bus
    b.pin_sclk    = PIN_SCK;
    b.pin_mosi    = PIN_MOSI;
    b.pin_miso    = PIN_MISO;
    b.pin_dc      = PIN_DC;
    b.freq_write  = TFT_SPI_FREQ;
    _bus.config(b);
    _panel.setBus(&_bus);

    auto p = _panel.config();    // Panel
    p.pin_cs       = PIN_CS;
    p.pin_rst      = PIN_RST;
    p.memory_width = TFT_MEM_WIDTH;
    p.memory_height= TFT_MEM_HEIGHT;
    p.panel_width  = TFT_WIDTH;
    p.panel_height = TFT_HEIGHT;
    p.offset_x     = TFT_OFFSET_X;
    p.offset_y     = TFT_OFFSET_Y;
    p.invert       = TFT_INVERT;
    p.rgb_order    = TFT_RGB_ORDER;
    _panel.config(p);
    setPanel(&_panel);
  }
};
LGFX tft;

void DisplayManager::init() {
  pinMode(PIN_BL, OUTPUT);   // Backlight an
  digitalWrite(PIN_BL, HIGH);

  tft.init();
  pinMode(PIN_GPIO12_FREE, OUTPUT); // GPIO12 nach SPI-Init freigeben
  tft.setRotation(TFT_ROTATION);
  tft.fillScreen(COL_BLACK);
  _initialized = true;
}

void DisplayManager::clear(uint16_t color) {
  if (_initialized) tft.fillScreen(color);
}

void DisplayManager::fill(uint16_t color) {
  if (_initialized) tft.fillScreen(color);
}

void DisplayManager::drawString(const char* text, int x, int y,
                                uint8_t size, uint16_t color) {
  if (!_initialized) return;
  tft.setTextSize(size);
  tft.setTextColor(color);
  tft.setCursor(x, y);
  tft.println(text);
}

void DisplayManager::setRotation(int rotation) {
  if (_initialized) tft.setRotation(rotation);
}

int DisplayManager::width()  const { return tft.width();  }
int DisplayManager::height() const { return tft.height(); }
```

**4.4 Farbtest in `src/main.cpp` - Farbe wechselt alle 5 s**

```cpp
#include <Arduino.h>
#include "config.h"
#include "display_manager.h"

DisplayManager display;

void setup() {
  Serial.begin(115200);
  display.init();
}

void loop() {
  display.fill(COL_RED);
  delay(5000);
  display.fill(COL_BLUE);
  delay(5000);
}
```

> Bestanden, wenn das Display abwechselnd rot und blau zeigt (alle 5 s).
> Anschließend weiter mit Text + Symbolen.

**4.5 Text & Verkehrsmittel-Symbole: `display_figures.h` + `display_figures.cpp`**

Damit `main.cpp` schlank bleibt, kommen die Zeichen-Helfer (Bus, Bahn) in ein
eigenes Modul. Die Funktionen zeichnen auf eine beliebige Zeichenfläche
(`lgfx::LGFX_Base&`) - so funktionieren sie später auch mit dem
Zeilen-Sprite der Referenz.

`display_figures.h`:

```cpp
#pragma once
#include <LovyanGFX.hpp>

void drawBusIcon(lgfx::LGFX_Base& g, int x, int y, uint16_t bgCol);
void drawTrainIcon(lgfx::LGFX_Base& g, int x, int y, uint16_t bgCol);
```

`display_figures.cpp`:

```cpp
#include "display_figures.h"

void drawBusIcon(lgfx::LGFX_Base& g, int x, int y, uint16_t bgCol) {
  g.fillRoundRect(x, y, 13, 14, 2, COL_WHITE);  // Bus-Karosserie
  g.fillRect(x + 2, y + 3, 9, 5, bgCol);        // Fenster
  g.fillCircle(x + 3, y + 11, 1, bgCol);        // Räder
  g.fillCircle(x + 9, y + 11, 1, bgCol);
}

void drawTrainIcon(lgfx::LGFX_Base& g, int x, int y, uint16_t bgCol) {
  g.fillRoundRect(x, y, 15, 10, 2, COL_WHITE);  // Wagenkasten
  g.fillRect(x + 2, y + 2, 11, 3, bgCol);       // Fensterband
  g.fillCircle(x + 3, y + 11, 2, bgCol);        // Räder
  g.fillCircle(x + 11, y + 11, 2, bgCol);
}
```

Damit `main.cpp` auf die Zeichenfläche kommt, braucht `display_manager.h` einen
Zugriff auf das Panel - zusätzlich `#include <LovyanGFX.hpp>` oben ergänzen:

```cpp
#include <LovyanGFX.hpp>   // oben in display_manager.h ergänzen

lgfx::LGFX_Base& displayPanel(); // Zugriff für display_figures
```

`display_manager.cpp` (ergänzen):

```cpp
lgfx::LGFX_Base& displayPanel() { return tft; }
```

**4.6 Statische Abfahrtsanzeige in `main.cpp`**

Jetzt Badge (Linie), Ziel und Minuten als statisches Layout - drei Zeilen:

```cpp
#include <Arduino.h>
#include "config.h"
#include "display_manager.h"
#include "display_figures.h"

DisplayManager display;

struct Row {
  const char* line; const char* dest; int minutes; bool isTrain;
};

void drawRow(int y, const Row& r) {
  // 1) Linien-Badge links
  const uint16_t badgeCol = r.isTrain ? COL_RED : COL_BLUE;
  display.drawString(r.line, 10, y, 2, badgeCol);
  if (r.isTrain) drawTrainIcon(displayPanel(), 58, y + 2, badgeCol);
  else           drawBusIcon(displayPanel(), 58, y + 2, badgeCol);
  // 2) Ziel + 3) Minuten
  display.drawString(r.dest,    80, y, 2, COL_WHITE);
  display.drawString(String(r.minutes).c_str(), 260, y, 2, COL_WHITE);
}

void setup() {
  Serial.begin(115200);
  display.init();
  display.clear();

  const Row rows[] = {
    { "74", "Bernhausen", 3,  false },
    { "S2", "Schorndorf", 12, true  },
    { "74", "Degerloch",  25, false },
  };
  for (int i = 0; i < 3; ++i) drawRow(i * 50, rows[i]);
}

void loop() {
  // statisches Bild - später kommt hier die EFA-Aktualisierung hin
}
```

> **Design-Tipp:** Ein komplettes Layout (Badge + Ziel + Minuten) rendert die
> Referenz in ein Zeilen-Sprite (`renderBoardPage`/`renderActivePage` in
> `include/display_manager.h`) - das ergibt flackerarmes Scrollen. Das
> gestalten wir in Schritt 7.

**4.7 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: Display - LovyanGFX, Farbtest, Symbole, statisches Board"
git tag T04_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] LovyanGFX in `platformio.ini` eingebunden
- [ ] Display-Abschnitt in `config.h` ergänzt, Pins selbst eingetragen
- [ ] `display_manager.h/.cpp` mit Grundfunktionen compiliert und läuft
- [ ] Farbtest: Display wechselt alle 5 s die Farbe
- [ ] Text + Bus-/Bahn-Symbole sichtbar (`display_figures`)
- [ ] Statische Abfahrtsanzeige (Badge/Ziel/Minuten) sichtbar
- [ ] Commit + Tag `T04_01` gesetzt und gepusht

### 5. EFA - Echte Abfahrten abrufen

**Ziel:** WLAN-Zugang einrichten (`secrets.h`), die Haltestellen-IDs am PC
ermitteln, per HTTPS echte Abfahrten holen, lokal filtern und im
Seriell-Monitor ausgeben.

**Voraussetzungen**
- Schritt 4 abgeschlossen; Board hat WLAN in der Nähe
- Zugangsdaten für dein WLAN liegen bereit

**5.1 `secrets.h` anlegen & `.gitignore` prüfen**

Die Zugangsdaten (WLAN, später OTA-Token) kommen in eine **ignorierte** Datei:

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

**5.3 Gemeinsames WLAN-Modul: `include/net_manager.h` + `src/net_manager.cpp`**

WLAN braucht auch OTA (Schritt 6) - deshalb legen wir den Verbindungs-Code in
ein **eigenes Modul** statt in `main.cpp`. Der Name `NetManager` ist
absichtlich gewählt (Namenskonflikt-Vermeidung mit Arduino-Core, s. AGENTS.md).

`net_manager.h`:

```cpp
#pragma once
#include <Arduino.h>

class NetManager {
public:
  bool connectWifi(unsigned long timeoutMs = 15000);
  bool isConnected() const;
};
```

`net_manager.cpp`:

```cpp
#include "net_manager.h"
#include "secrets.h"
#include <ESP8266WiFi.h>

bool NetManager::connectWifi(unsigned long timeoutMs) {
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  const unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && (millis() - start) < timeoutMs) {
    delay(250);
  }
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WLAN: keine Verbindung");
    return false;
  }
  Serial.println("WLAN verbunden: " + WiFi.localIP().toString());
  return true;
}

bool NetManager::isConnected() const {
  return WiFi.status() == WL_CONNECTED;
}
```

**5.3b Vorabtest in `main.cpp`**

```cpp
#include <Arduino.h>
#include "net_manager.h"

NetManager net;

void setup() {
  Serial.begin(115200);
  net.connectWifi();
}

void loop() {
  delay(1000);
}
```

Bestanden, wenn „WLAN verbunden: 192.168.…" im Monitor erscheint.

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

`STATIONS[]` in `include/config.h` (z. B. eine Haltestelle):

```cpp
const StationConfig STATIONS[] = {
  // stopId     Kurz  Linie  Ziel(e)                Plattform
  { "5002033",  "SI", "74", DIR_DEGERLOCH, "" }, // Sielmingen, Kantstraße
};
```

**5.4b Abfahrt-Endpunkt & Fair Use**

- Der Such-Endpunkt oben heißt `XML_STOPFINDER_REQUEST` (Haltestelle **finden**).
  Abfahrten holt der **`XML_DM_REQUEST`** - der steht in `config.h` schon als
  `EFA_BASE_URL` (z. B. VVS: `https://www3.vvs.de/mngvvs/XML_DM_REQUEST`).
- Der Client (5.5) setzt `limit=FETCH_LIMIT` und `name_dm=<stopId>`. Die
  **Richtung filtert er lokal** über `STATIONS[].lineFilter` und
  `destinationAny` - EFA liefert die Haltestellen-Richtung oft unzuverlässig
  (siehe ADR001), die lokale Prüfung ist deshalb verlässlicher.
- `FETCH_LIMIT` klein halten (Projektwert `6`): Die Antwort muss unter ~30 KB
  bleiben (der ESP8266 hat nur ~40 KB nutzbaren SRAM). Angezeigt werden
  maximal `MAX_DEPARTURES` (`4`) Abfahrten.
- **Fair Use:** Die EFA-Schnittstelle ist inoffiziell. Das Abfrage-Intervall
  von **40 s** (`FETCH_PERIOD_MS`) nicht unterbieten, den User-Agent im Code
  setzen und nur die nötigen Haltestellen abfragen - nicht die API mit
  Requests überfluten.

**5.4c Systemzeit per NTP (für Minuten)**

Der ESP8266 hat **keine Uhr** - die Systemzeit muss nach dem WLAN-Verbinden
per NTP geholt werden. Für die Seriell-Ausgabe in 5.5 noch nicht zwingend,
aber Schritt 7 (Minuten im Board) braucht sie. Also jetzt schon einbauen:

```cpp
// Nach erfolgreichem WLAN (im setup bzw. nach net.connectWifi()):
configTime(0, 0, "pool.ntp.org", "time.nist.gov");

// Optional: bis zu 10 s auf eine gültige Systemzeit warten:
const unsigned long start = millis();
while (time(nullptr) < 1700000000 && (millis() - start) < 10000) {
  delay(250);
}
const time_t now = time(nullptr);
Serial.printf("Systemzeit: %s", ctime(&now));
```

> `configTime()` ist im ESP8266-Kern enthalten - keine Bibliothek nötig.
> Im Seriell-Monitor sollte die aktuelle Uhrzeit erscheinen.

**5.5 EFA-Client (vereinfacht): `include/efa_client.h` + `src/efa_client.cpp`**

`efa_client.h`:

```cpp
#pragma once
#include <Arduino.h>
#include <vector>
#include "config.h"

struct Departure {
  String line;        // z. B. "74"
  String destination; // z. B. "Bernhausen Bahnhof"
  String stationCode; // z. B. "SI"
  String platform;    // z. B. "Gleis 1" oder ""
};

class EfaClient {
public:
  bool fetchDepartures(std::vector<Departure>& out);
  const String& lastError() const { return _lastError; }
private:
  String _lastError;
};
```

`efa_client.cpp`:

```cpp
#include "efa_client.h"
#include <ArduinoJson.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClientSecure.h>

static bool lineMatches(const String& line, const char* filter) {
  if (!filter || !*filter) return true;
  return line.equalsIgnoreCase(filter);
}

static bool destinationMatches(const String& dest, const char* const* any) {
  if (!any || !any[0]) return true;
  String d = dest; d.toLowerCase();
  for (const char* const* p = any; *p; ++p) {
    if (d.indexOf(String(*p).toLowerCase()) >= 0) return true;
  }
  return false;
}

bool EfaClient::fetchDepartures(std::vector<Departure>& out) {
  out.clear();
  WiFiClientSecure client;
  client.setInsecure();               // kein CA-Pinning (Hinweis: s. README)
  client.setBufferSizes(2048, 512);   // spart Heap

  String url = String(EFA_BASE_URL);
  url += "?outputFormat=rapidJSON&type_dm=stop&mode=direct&useRealtime=1";
  url += "&limit=" + String(FETCH_LIMIT);
  url += "&name_dm=" + String(STATIONS[0].stopId);

  HTTPClient http;
  http.setTimeout(9000);
  http.setUserAgent("catch-it-esp8266/1.2");
  if (!http.begin(client, url)) { _lastError = "HTTP begin fehlgeschlagen"; return false; }

  const int code = http.GET();
  if (code != HTTP_CODE_OK) { _lastError = "HTTP " + String(code); http.end(); return false; }

  // WICHTIG: kein getString()/getStream() über TLS (bricht auf dem ESP8266 ab,
  // siehe AGENTS.md) - Antwort chunked über readBytes() lesen. Die Referenz-
  // Firmware nutzt stattdessen writeToStream() mit einem eigenen StringSink-
  // Stream (siehe src/efa_client.cpp) - Hauptsache: nie getString() über TLS.
  String body;
  body.reserve(http.getSize() > 0 ? http.getSize() + 1 : 4096);
  WiFiClient* stream = http.getStreamPtr();
  stream->setTimeout(1500);
  uint8_t buf[512];
  while (stream->available() || client.connected()) {
    const size_t n = stream->readBytes(buf, sizeof(buf));
    if (n > 0) body.concat(reinterpret_cast<const char*>(buf), n);
    else if (!client.connected()) break;
    yield();
  }
  http.end();

  if (body.length() == 0) { _lastError = "Leere Antwort"; return false; }

  JsonDocument filter;                       // nur benötigte Felder einlesen
  filter["stopEvents"][0]["transportation"]["number"] = true;
  filter["stopEvents"][0]["transportation"]["destination"]["name"] = true;
  filter["stopEvents"][0]["location"]["properties"]["platformName"] = true;

  JsonDocument doc;
  const DeserializationError err =
      deserializeJson(doc, body, DeserializationOption::Filter(filter));
  body = String();                           // RAM sofort freigeben
  if (err) { _lastError = String("JSON: ") + err.c_str(); return false; }

  int taken = 0;
  for (JsonObject event : doc["stopEvents"].as<JsonArray>()) {
    if (taken >= MAX_DEPARTURES) break;

    String line = event["transportation"]["number"] | "?";
    String destination = event["transportation"]["destination"]["name"] | "?";
    String platform = event["location"]["properties"]["platformName"] | "";

    // lokaler Filter: Linie + Ziel (EFA ignoriert direction_dm, s. ADR001)
    if (!lineMatches(line, STATIONS[0].lineFilter)) continue;
    if (!destinationMatches(destination, STATIONS[0].destinationAny)) continue;

    out.push_back({ line, destination, STATIONS[0].shortCode, platform });
    ++taken;
  }
  return true;
}
```

**5.6 `main.cpp`: Abruf, Erfolgsmeldung, Filter & Seriell-Ausgabe**

```cpp
#include <Arduino.h>
#include <vector>
#include "net_manager.h"
#include "efa_client.h"

NetManager net;
EfaClient efa;

void setup() {
  Serial.begin(115200);
  net.connectWifi();
}

void loop() {
  if (!net.isConnected()) {
    Serial.println("Kein WLAN");
    delay(5000);
    return;
  }

  std::vector<Departure> deps;
  if (efa.fetchDepartures(deps)) {                       // JSON geladen?
    Serial.printf("Geladen: %zu Abfahrten\n", deps.size());
    for (const Departure& d : deps) {                    // gefilterte Zeilen
      Serial.printf("  [%s] Linie %s -> %s (%s)\n",
                    d.stationCode.c_str(), d.line.c_str(),
                    d.destination.c_str(), d.platform.c_str());
    }
  } else {
    Serial.println("Fehler: " + efa.lastError());
  }
  delay(FETCH_PERIOD_MS);
}
```

**5.7 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: EFA - secrets, Stopfinder, JSON-Fetch & Filter"
git tag T05_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] `secrets.h` aus Vorlage erstellt, WLAN eingetragen, nicht committet
- [ ] ArduinoJson in `platformio.ini` ergänzt
- [ ] WLAN-Modul `net_manager.h/.cpp` angelegt; WLAN verbindet („WLAN verbunden: …")
- [ ] Haltestellen-ID per PowerShell ermittelt und in `config.h` eingetragen
- [ ] Systemzeit per NTP synchronisiert („Systemzeit: …")
- [ ] JSON wird geladen („Geladen: n Abfahrten") und gefilterte Zeilen erscheinen
- [ ] Commit + Tag `T05_01` gesetzt und gepusht

### 6. OTA - Automatische Updates (GitHub Actions + Over-the-Air)

**Ziel:** die Firmware **ohne USB-Kabel** aktualisieren. GitHub baut bei jedem
Push eine neue Firmware (Actions-Workflow) und veröffentlicht sie als Release.
Der ESP prüft regelmäßig auf eine neue Version und aktualisiert sich selbst.

> OTA steht bewusst **vor** Schritt 7: Sobald der Workflow läuft, bleibt das
> Gehäuse zu - alle weiteren Änderungen (auch aus Schritt 7) landen per
> Pull Request + Pipeline auf dem Board und nie wieder per USB-Kabel.

> **Hinweis (Prototyp):** Der aktuelle Prototyp läuft noch auf dem KIT-GitLab
> (`.gitlab-ci.yml`, GitLab-Package-Registry). Diese Anleitung beschreibt den
> Zielstand für das Kit: **GitHub Actions** bauen, **GitHub Releases** liefern
> die Firmware. Für ein öffentliches Repo braucht der ESP für den
> OTA-Download **keine** Zugangsdaten - `DEPLOY_USER`/`DEPLOY_TOKEN` entfallen.

**Voraussetzungen**
- Schritt 5 abgeschlossen (`net_manager.h/.cpp`, WLAN läuft)
- GitHub-Repo mit `main`-Branch im Zugriff
- `secrets.h` hat Platz für die WLAN-Zugangsdaten (s. u.)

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
`Pull-Request`-Tor kommen nur geprüfte Änderungen durch. Für öffentliche
Repos ist der Branch-Schutz kostenlos; auf dem Free-Plan privater Repos fehlt
er - dann die Disziplin „nie direkt auf `main` pushen" beibehalten.

> Ab jetzt läuft der normale Workflow: eigenen Branch anlegen, Änderungen
> committen, **Pull Request** auf `main` erstellen, erst nach Review mergen.

**6.4 OTA-Handler: `include/ota_manager.h` + `src/ota_manager.cpp`**

`ota_manager.h`:

```cpp
#pragma once
#include <Arduino.h>

class OtaManager {
public:
  // Ein Check: Remote-Version laden, vergleichen, ggf. per WiFi flashen.
  bool checkAndApply();
  const String& lastError() const { return _lastError; }
private:
  String registryUrl(const char* file) const;
  bool remoteVersionIsNewer(const String& remote) const;
  String _lastError;
};
```

`ota_manager.cpp`:

```cpp
#include "ota_manager.h"
#include "config.h"

#include <ESP8266HTTPClient.h>
#include <ESP8266httpUpdate.h>
#include <WiFiClientSecure.h>

// Stabile URL ins aktuelle GitHub Release: releases/latest/download/<datei>
String OtaManager::registryUrl(const char* file) const {
  return "https://github.com/" + String(OTA_REPO) +
         "/releases/latest/download/" + file;
}

bool OtaManager::remoteVersionIsNewer(const String& remote) const {
  int rMaj = 0, rMin = 0, rPat = 0;
  int mMaj = 0, mMin = 0, mPat = 0;
  sscanf(remote.c_str(), "%d.%d.%d", &rMaj, &rMin, &rPat);
  sscanf(FIRMWARE_VERSION, "%d.%d.%d", &mMaj, &mMin, &mPat);
  if (rMaj != mMaj) return rMaj > mMaj;
  if (rMin != mMin) return rMin > mMin;
  return rPat > mPat;
}

bool OtaManager::checkAndApply() {
  _lastError = "";

  WiFiClientSecure client;
  client.setBufferSizes(2048, 512);
  client.setInsecure();

  // 1) kleine version.txt holen und vergleichen
  // "latest/download" leitet weiter -> Redirects strikt folgen
  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.setTimeout(9000);
  if (!http.begin(client, registryUrl("version.txt"))) {
    _lastError = "HTTP begin fehlgeschlagen"; return false;
  }
  const int code = http.GET();
  if (code != HTTP_CODE_OK) {
    _lastError = "Versionscheck HTTP " + String(code);
    http.end(); return false;
  }
  String remote = http.getString();
  http.end();
  remote.trim();

  if (!remoteVersionIsNewer(remote)) {
    Serial.printf("[OTA] aktuell (%s = %s)\n", FIRMWARE_VERSION, remote.c_str());
    return false;
  }

  Serial.printf("[OTA] Update %s -> %s\n", FIRMWARE_VERSION, remote.c_str());

  // 2) neue Firmware herunterladen und flashen
  WiFiClientSecure binClient;
  binClient.setBufferSizes(2048, 512);
  binClient.setInsecure();

  HTTPClient httpBin;
  httpBin.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  httpBin.setTimeout(30000);
  if (!httpBin.begin(binClient, registryUrl("firmware.bin"))) {
    _lastError = "Firmware-Download nicht moeglich"; return false;
  }

  ESP8266HTTPUpdate updater;
  updater.rebootOnUpdate(true); // Reboot nach Erfolg
  const HTTPUpdateResult result = updater.update(httpBin);
  httpBin.end();

  if (result == HTTP_UPDATE_FAILED) {
    _lastError = updater.getLastErrorString();
    Serial.printf("[OTA] fehlgeschlagen: %s\n", _lastError.c_str());
    return false;
  }
  return true;
}
```

**6.5 `main.cpp`: alle 5 min prüfen (später 24 h)**

```cpp
#include <Arduino.h>
#include "net_manager.h"
#include "ota_manager.h"

NetManager net;
OtaManager ota;

unsigned long lastOtaCheck = 0;

void setup() {
  Serial.begin(115200);
  net.connectWifi();
  Serial.printf("Firmware-Version: %s\n", FIRMWARE_VERSION);
}

void loop() {
  // Start mit 5 min (Testen!), später auf 24 h erhöhen (s. config.h)
  if (millis() - lastOtaCheck >= OTA_CHECK_PERIOD_MS) {
    lastOtaCheck = millis();
    if (net.isConnected()) {
      Serial.println("[OTA] Pruefe auf Update …");
      ota.checkAndApply();
    }
  }
  delay(1000);
}
```

In `include/config.h` anlegen - **erst kurz zum Testen, dann der finale Takt**:

```cpp
// ── OTA (GitHub Releases) ────────────────────────────────────
constexpr const char* OTA_REPO = "DEIN-NAME/catch-it";   // owner/repo

// ── Testphase: alle 5 Minuten prüfen (siehe 6.6) …
constexpr unsigned long OTA_CHECK_PERIOD_MS = 5UL * 60UL * 1000UL;
```

Final (so steht es auch in der Referenz-Firmware - drei Konstanten):

```cpp
constexpr unsigned long OTA_INITIAL_DELAY_MS  = 60UL * 1000UL;                 // nach Boot warten
constexpr unsigned long OTA_CHECK_PERIOD_MS = 24UL * 60UL * 60UL * 1000UL;   // danach täglich
constexpr unsigned long OTA_RETRY_MS          = 5UL * 60UL * 1000UL;           // nach Fehlversuch
```

> `OTA_REPO` ersetzt im Zielstand `GITLAB_HOST`/`PROJECT_ID`/`OTA_PACKAGE` -
> der Prototyp-Code nutzt dafür noch die GitLab-Package-Registry. Der Wert muss
> zur Repo-URL passen (`owner/repo`), sonst findet der ESP kein Release.
> So bleibt der ESP im 24-h-Rhythmus, versucht es nach einem Fehlschlag aber
> `OTA_RETRY_MS` (5 min) später erneut. Solange du in 6.6 testest, reicht das
> 5-Minuten-Intervall - du musst nicht bis zum nächsten Tag warten.

**6.6 Test: Workflow + automatisches Update**

1. `FIRMWARE_VERSION` in `include/config.h` erhöhen - suche die Zeile
   `#define FIRMWARE_VERSION "0.1.0"` (im OTA-Abschnitt von `config.h`) und
   setze z. B. `"0.2.0"`. Nur eine höhere Semver-Nummer löst den OTA-Trigger
   aus!
2. Änderung über einen Pull Request auf `main` mergen (6.3!) → Workflow läuft.
3. Im **Actions**-Tab wird der Run grün; unter **Releases** erscheint
   `v0.2.0` mit `firmware.bin` + `version.txt`.
4. Auf dem Board im Seriell-Monitor beobachten:

```
[OTA] Pruefe auf Update …
[OTA] aktuell (0.1.0 = 0.1.0)      ← nichts Neues
… (Firmware erscheint als Release auf GitHub)
[OTA] Update 0.1.0 -> 0.2.0        ← lädt & flasht, Reboot
Firmware-Version: 0.2.0            ← nach dem Neustart
```

So weiß man über die Seriell-Ausgabe, ob das Update durchlief.

> **Achtung Partitionen:** Der OTA-Bereich ändert die Partitionstabelle
> **nicht**. Beim Wechsel von `default.csv` auf `min_spiffs.csv` einmalig per
> USB flashen (siehe README). Downgrades sind bewusst nicht möglich (Semver-
> Vergleich).

**6.7 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: OTA - CI (GitHub Actions), Releases, OtaManager"
git tag T06_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] WLAN-Secrets (`WIFI_SSID`, `WIFI_PASSWORD`) als Repository secrets angelegt
- [ ] `.github/workflows/build.yml` angelegt; Workflow baut + veröffentlicht Release mit `firmware.bin`/`version.txt`
- [ ] Branch-Schutz für `main` (kein Direkt-Push, nur Pull Requests)
- [ ] `ota_manager.h/.cpp` compiliert; Nutzung über `net_manager`
- [ ] Update-Test: Version erhöhen → Workflow → serielle Meldung mit neuer Versionsnummer
- [ ] Commit + Tag `T06_01` gesetzt und gepusht

### 7. Kombinieren - Zustandsautomat & Gesamtsystem

**Ziel:** alle Module in einem **nicht-blockierenden Zustandsautomat**
zusammenführen: alle 40 s Abfahrten holen und anzeigen, alle 24 h per OTA auf
neue Firmware prüfen - plus Ereignisse (Button, LDR) sauber eingebunden.

**Voraussetzungen**
- Steps 2-6 umgesetzt: `gpio`/`audio`/`net_manager`/`display_manager`/
  `display_figures`/`efa_client`/`ota_manager`
- WLAN + Haltestellen laufen (Schritt 5), OTA-Pipeline steht (Schritt 6)

**7.1 Erst nachdenken: welche Zustände?** _(Bild: State-Diagramm folgt)_

Nicht jede „Aktion" ist ein Zustand - und die Liste ist offen zum Diskutieren:

| Kandidat | State oder Aktion? | Begründung |
| :--- | :--- | :--- |
| `init` | **State** (einmalig) | Hardware, Display, Audio, NetManager vorbereiten |
| `connect_wifi` | **State** | WLAN kann dauerhaft weg sein → echte Rückkehrpfade nötig |
| `check_for_update` | **State** | nur alle 24 h; eigener Takt |
| `perform_update` (Download+Flashen) | **Aktion** | gehört zu `check_for_update`; bei Erfolg rebootet das Board |
| `check_departures` | **State** | alle 40 s; blockiert kurz (TLS-Puffer) |
| `render` | **Aktion** | nach dem Fetch, gehört zu `check_departures` |
| `idle` | **State** | Standardzustand: wartet auf Timer/Events |
| `dim_brightness` | **Aktion** | im `idle` periodisch (LDR), kein eigener State |
| `reconnect` | optionaler State | sauberer Rückweg von überall zu `connect_wifi` |

> Es gibt bewusst **keine** parallelen Zustände: EFA- und OTA-Verkehr nutzen
> beide TLS-Puffer (ESP8266 hat nur ~40 KB Heap) - nie gleichzeitig.
> Blockieren nur der Fetch/Update, die `loop()` bleibt sonst nicht-blockierend.

> **Stand im Referenz-Code:** dort sind es **acht** States (`INIT`,
> `CHECK_OTA`, `PERFORM_UPDATE`, `FETCH_DISPLAY`, `IDLE`, `LIGHT_SLEEP`,
> `CONNECTING`, `SYS_ERROR`) plus Module, die dieses Tutorial bewusst erst
> später (oder gar nicht) einbaut: `boot_check` (Fehler-Bitmaske),
> `ui_controller` (Menü/Gesten), `settings` (LittleFS-Persistenz),
> `sleep_manager` (Standby). Details:
> `docs/architecture/architecture-current.md`.

**7.2 Zustandsautomat: `src/main.cpp`**

```cpp
#include <Arduino.h>
#include <time.h>
#include <vector>

#include "config.h"
#include "net_manager.h"
#include "efa_client.h"
#include "ota_manager.h"
#include "display_manager.h"
#include "gpio.h"
#include "audio.h"

DisplayManager display;
EfaClient      efa;
OtaManager     ota;
NetManager     net;

enum class State { Init, ConnectWifi, CheckUpdate, Fetch, Idle };
State state = State::Init;

unsigned long lastFetchMs    = 0;
unsigned long lastOtaCheckMs = 0;
bool          otaInitialDone = false;

void gotoState(State s) {
  Serial.printf("[STATE] %d -> %d\n", static_cast<int>(state), static_cast<int>(s));
  state = s;
}

void setup() {
  Serial.begin(115200);
  Serial.printf("[BOOT] catch-it %s\n", FIRMWARE_VERSION);

  pinMode(PIN_BUTTON, INPUT_PULLUP);
  display.init();
  audioInit();

  gotoState(State::Init);
}

void loop() {
  const unsigned long now = millis();

  switch (state) {
    case State::Init: {
      display.clear();
      display.drawString("catch-it", 40, 60, 3, COL_CYAN);
      display.drawString("Start ...", 40, 110, 2, COL_WHITE);
      gotoState(State::ConnectWifi);
      break;
    }

    case State::ConnectWifi: {
      if (net.connectWifi(10000)) {           // 10 s Timeout
        gotoState(State::CheckUpdate);
      } else {
        display.drawString("Kein WLAN", 40, 150, 2, COL_RED);
        delay(5000);                          // später erneut versuchen
      }
      break;
    }

    case State::CheckUpdate: {
      // erster Check direkt nach Boot, danach nur alle 24 h
      const bool due = !otaInitialDone || (now - lastOtaCheckMs >= OTA_CHECK_PERIOD_MS);
      if (due) {
        lastOtaCheckMs = now;
        otaInitialDone = true;
        Serial.printf("[OTA] Pruefe auf Update … (Heap=%u)\n", ESP.getFreeHeap());
        ota.checkAndApply();                  // Aktion! rebootet bei Erfolg
      }
      gotoState(State::Fetch);
      break;
    }

    case State::Fetch: {
      if (now - lastFetchMs >= FETCH_PERIOD_MS) {  // alle 40 s
        lastFetchMs = now;
        // Departure -> DeparureItem und Board zeichnen (wie in 7.3)
      }
      gotoState(State::Idle);
      break;
    }

    case State::Idle: {
      // 1) Abfahrten fällig?
      if (now - lastFetchMs >= FETCH_PERIOD_MS) gotoState(State::Fetch);
      // 2) OTA-Check fällig (24 h)?
      if (now - lastOtaCheckMs >= OTA_CHECK_PERIOD_MS) gotoState(State::CheckUpdate);
      // 3) Ereignisse: LDR-Dimmen (7.5), Button (7.6) - nicht-blockierend
      delay(50);
      break;
    }
  }
}
```

> **Warum kein `delay(FETCH_PERIOD_MS)`?** Dann würde der Button nie
> abgefragt und das Dimmen nie laufen. Der Zustandsautomat fragt in `Idle`
> regelmäßig ab, **ob** etwas fällig ist - so bleibt alles nebenläufig.

**7.3 Abfahrten anzeigen (Departure → Board)**

Der Fetch muss die `Departure`-Liste in `DepartureItem`s umwandeln
(wie in der Referenz-`main.cpp`):

```cpp
std::vector<Departure> lastDeps;                 // bleibt global, Zeiger!
DepartureItem          items[MAX_DEPARTURES];
uint8_t                itemCount = 0;

void fetchAndRender() {
  if (!efa.fetchDepartures(lastDeps)) {
    display.drawString("Keine Abfahrten", 40, 150, 2, COL_RED);
    return;
  }
  time_t now = 0;
  time(&now);                                    // NTP-Zeit (s. u.)
  itemCount = 0;
  for (size_t i = 0; i < lastDeps.size() && itemCount < MAX_DEPARTURES; ++i) {
    const Departure& d = lastDeps[i];
    const bool sbahn = d.line.length() > 0 && (d.line[0] == 'S' || d.line[0] == 's');
    items[itemCount++] = DepartureItem{
        d.line.c_str(),
        d.destination.c_str(),
        static_cast<int>((d.departureEpoch - now) / 60), // Minuten
        d.isRealtime,
        sbahn};
  }
  display.clear();
  display.renderBoard(items, itemCount);
}
```

Damit `departureEpoch`/`isRealtime` gefüllt sind, wird in `ConnectWifi` die
**Systemzeit per NTP** synchronisiert (die Referenz nutzt den vollständigen
`efa_client.h`, der die Zeiten schon parst):

```cpp
// nach erfolgreichem WLAN, im State ConnectWifi:
configTime(0, 0, "pool.ntp.org", "time.nist.gov");
const unsigned long start = millis();
while (time(nullptr) < 1700000000 && (millis() - start) < 10000) delay(250);
```

> Wenn dein vereinfachter EFA-Client aus Schritt 5 noch keine
> `departureEpoch`/`isRealtime` liefert, übernimm für diesen Schritt den
> vollständigen Client aus `include/efa_client.h` (Referenz) - er parst die
> Zeiten bereits.

**7.4 Taktung: 40 s Abfahrten, 24 h Updates**

Finale Werte der Referenz-Firmware - die leben in `include/gpio.h` und werden
dort per `Ticker` als Flags gesetzt (der `loop()` fragt nur ab):

```cpp
constexpr uint32_t FETCH_PERIOD_MS     = 40000UL;    // Abfahrten (Ticker-Flag)
constexpr uint32_t OTA_CHECK_PERIOD_MS = 86400000UL; // 24 h (Ticker-Flag)
```

> Ablauf in der Referenz: erster OTA-Check direkt nach dem Boot (State
> `CHECK_OTA`), danach alle 24 h; ein fehlgeschlagener Check wartet bis zum
> nächsten Tages-Takt. Die Abfahrten kommen alle 40 s. Unser Lern-Automat
> oben behält die Werte in `config.h` und fragt per `millis()` ab -
> funktional gleichwertig, nur ohne Ticker.

Optional: **einmal täglich neu starten** (im `CheckUpdate`-State), um
Heap-Fragmentierung zu vermeiden:

```cpp
// nach dem OTA-Check - nur wenn kein Update nötig war:
ESP.restart();   // setzt alle Timer zurück, RAM ist frisch
```

**7.5 LDR-Dimming (Nachtmodus, Level 3)** - Konzept

BL liegt auf GPIO5 (D1) und ist PWM-fähig - `analogWrite` dimmt das
Backlight stufenlos. Im `Idle`-State periodisch (z. B. alle 5 s) den LDR
lesen und den Duty als Rampe zwischen zwei Schwellen setzen:

```cpp
constexpr int LDR_DARK_THRESHOLD  = 200;  // unterhalb → aus
constexpr int LDR_LIGHT_THRESHOLD = 350;  // oberhalb → voll
constexpr int BL_PWM_MAX          = 255;  // analogWriteRange

void updateBrightness() {
  const int ldr = analogRead(PIN_LDR);              // 0..1023
  int duty = 0;                                     // unter DARK: aus
  if (ldr >= LDR_LIGHT_THRESHOLD) {
    duty = BL_PWM_MAX;                              // oberhalb LIGHT: voll
  } else if (ldr > LDR_DARK_THRESHOLD) {
    duty = (ldr - LDR_DARK_THRESHOLD) * BL_PWM_MAX /
           (LDR_LIGHT_THRESHOLD - LDR_DARK_THRESHOLD); // dazwischen: Rampe
  }
  display.applyBrightness(duty * brightnessFactor); // Nutzer-Faktor 0.0..1.0
}
```

> **Warum eine Rampe statt Ein/Aus?** Beim binären Schalten bräuchte man
> Hysterese gegen Flackern an der Kante. Mit PWM ändert sich die Helligkeit
> kontinuierlich - ein LDR-Wert an der Kante verschiebt den Duty nur um
> wenige Stufen, kein sichtbares Flackern. Dafür liegt DC auf GPIO16 (D0):
> digital genügt dort, PWM kann der Pin ohnehin nicht.

**7.6 Button & Einstellungen (Level 4) - Ausblick, später per KI**

**Nicht-blockierendes Entprellen (`millis()` statt `delay`) - schon jetzt
relevant:** Der Zustandsautomat darf nie blockieren; das simple `delay(250)`
aus Schritt 3 ist nur für den Mini-Test okay. Skizze (wie `pollButton()` in
der Referenz-`main.cpp`):

```cpp
constexpr unsigned long DEBOUNCE_MS = 30;    // in config.h

bool lastRaw = HIGH;                 // INPUT_PULLUP: losgelassen = HIGH
unsigned long lastChangeMs = 0;

void pollButton() {                  // im Idle-State aufrufen
  const bool raw = digitalRead(PIN_BUTTON);
  const unsigned long now = millis();
  if (raw != lastRaw && (now - lastChangeMs) >= DEBOUNCE_MS) {
    lastChangeMs = now;
    lastRaw = raw;
    if (!raw) { /* kurzer Druck: sofortige Abfrage / Snooze */ }
  }
  // Doppeltipp & Long-Press (Level 4): die Zeit zwischen den Flanken mit
  // millis() messen und daraus Tastenzustände (single/double/hold) ableiten.
}
```

Der eigentliche Funktionsumfang bleibt bewusst **unscharf** (wird später mit
AI-Unterstützung umgesetzt, du implementierst ihn aktuell nicht selbst):

- **kurzer Druck:** Snooze - Piezer-Ton für X min unterdrücken
- **Doppeltipp:** Ton Ein/Aus; Anzeige nur bei Änderung auf dem Display
- **langer Druck (hold):** Einstellungen betreten/verlassen
- in den Einstellungen z. B.: **Alarmzeit vor Abfahrt** (wie viele Minuten
  vorher piepen), ggf. Helligkeit

**7.7 Commit & Tag**

```bash
git add -A
git commit -m "tutorial: Kombinieren - Zustandsautomat, 40s/24h-Takt, Dimmen"
git tag T07_01
git push
git push --tags
```

**Checkliste „geschafft“**
- [ ] Zustände diskutiert & Zustandsautomat in `main.cpp` läuft
- [ ] Abfahrten alle 40 s aktualisiert (`FETCH_PERIOD_MS`)
- [ ] OTA-Check alle 24 h (erster Check direkt nach dem Boot)
- [ ] NTP-Zeit synchron, Minuten stimmen im Board
- [ ] LDR-Dimming (Konzept) eingebaut bzw. als Level-3-Aufgabe notiert
- [ ] Button-Indikationen (Snooze/Doppeltipp/Hold) als Level-4-Ausblick notiert
- [ ] Commit + Tag `T07_01` gesetzt und gepusht
