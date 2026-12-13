# Grafiken & Bilder

Alle Bilder der Website liegen in diesem Ordner **`docs/assets/`** - GitLab
Pages veröffentlicht `docs/` komplett nach `public/` (siehe `.gitlab-ci.yml`,
Job `pages`). Relative Pfade wie `assets/…` in den Seiten-Fragmenten greifen
also hier.

## Konventionen

- **Dateinamen:** `{Seite}-{Index}-beschreibung.{format}` - `M` = Catch-It-
  Übersicht (Index 00 = Titelbild, 01-07 = Stationen), `T01…T08` =
  Tutorial-Modul (Index = Modulnummer). Beschreibung sprechend, kebab-case,
  ohne Umlaute/Leerzeichen.
- **Format:** Fotos als `.jpg` mit moderater Komprimierung (unter ~300 KB);
  Schaltplan/Pinout als **`.svg`** (Vektor, verlustfrei skalierbar).
- **Maße:** Fotos im Seitenverhältnis **16:9** aufnehmen/croppen - so füllt das
  Bild das Showcase auf der Catch-It-Übersicht aus.

## Dateien (Catch-It Übersicht)

Die Stationen der Übersicht lesen die Bilder automatisch - **einfach die Datei
mit dem passenden Namen hier einlegen**, der Platzhalter verschwindet dann
(kein Code-Ändern nötig):

| Datei | Station / Verwendung |
| :--- | :--- |
| `M-00-catchit.jpg` | Titelbild (Startseite „Catch-It“) |
| `M-01-einzelteile.jpg` | Einzelteile - Bausatz in Stücken (T01) |
| `M-02-montiert.jpg` | Montiert - Gehäuse zu, Peripherie aus (T03) |
| `M-03-buzzer.jpg` | Buzzer aktiv - Audio-/GPIO-Test (T04) |
| `M-04-display.jpg` | Display aktiv - erstes Bild auf dem Panel (T05) |
| `M-05-eta.jpg` | Live-Abfahrten - VVS-EFA-API (T06) |
| `M-06-ota.jpg` | OTA - Funk-Updates über GitLab-CI (T07) |
| `M-07-komplett.jpg` | Komplett - fertiger Abfahrtsmonitor (T08) |

Die Zuordnung Station → Etappe steht im Dashboard-Code
(`docs/app.js`, `buildStages`).

## Dateien (T01 - Bau-Anleitung)

`schematic`/Pinout und die 11 Bauschritte greifen ebenfalls automatisch auf
diese Namen zu (Platzhalter verschwindet, sobald die Datei liegt):

| Datei | Inhalt |
| :--- | :--- |
| `T-01-schaltplan.svg` | Schaltplan (Verdrahtung aller Komponenten) |
| `T-01-step-01-pinleisten.jpg` | Stiftleisten auf den ESP löten |
| `T-01-step-02-verdrahtung.jpg` | Kabel sortieren/vorbereiten |
| `T-01-step-03-einkleben.jpg` | USB-Port, Taster, LDR, Piezo einkleben |
| `T-01-step-04-kuerzen.jpg` | Leitungen auf Länge kürzen |
| `T-01-step-05-mast-faden.jpg` | Display-Kabel durch den Mast führen |
| `T-01-step-06-verloeten.jpg` | Komponenten verlöten |
| `T-01-step-07-einschalt-test.jpg` | Erster Einschalt-Test (Micro-USB) |
| `T-01-step-08-display-einkleben.jpg` | Display in den Halter kleben |
| `T-01-step-09-oberteil.jpg` | Display-Halter am Mast, Hut aufsetzen |
| `T-01-step-10-sockel.jpg` | Mast in Sockel, ESP festschrauben |
| `T-01-step-11-endkontrolle.jpg` | Endkontrolle im fertigen Gehäuse |

## Dateien (T02 - Git & Repo)

Screenshots der GitLab-UI (Fork, Clone-URL, Merge Request); Terminal-Schritte
kommen ohne Bild aus:

| Datei | Inhalt |
| :--- | :--- |
| `T-02-step-01-fork.jpg` | Fork-Button im Vorlagen-Repo (GitLab-UI) |
| `T-02-step-02-clone.jpg` | Clone-URL kopieren (GitLab-UI) |
| `T-02-step-08-merge-request.jpg` | Merge Request `tutorial` → `main` (GitLab-UI) |

## Dateien (T03 - PlatformIO & Struktur)

Screenshots der Entwicklungsumgebung und der ersten Programmläufe:

| Datei | Inhalt |
| :--- | :--- |
| `T-03-step-01-vscode-pio.jpg` | PlatformIO-IDE im VS-Code-Marketplace |
| `T-03-step-02-treiber.jpg` | Geräte-Manager bzw. `pio device list` (Port) |
| `T-03-step-03-struktur.jpg` | Ordnerstruktur im VS-Code-Explorer |
| `T-03-step-04-hello-world.jpg` | „Hello World!“ im Seriell-Monitor |

## Dateien (T04 - Hardware-Tests)

Screenshots aus dem Seriell-Monitor (Terminal), keine Hardware-Fotos:

| Datei | Inhalt |
| :--- | :--- |
| `T-04-step-03-ldr.jpg` | LDR-Werte ändern sich mit dem Licht |
| `T-04-step-05-button-ton.jpg` | „Button gedrückt!“ + LDR im Monitor |

## Dateien (T05 - Display & Design)

Fotos vom Display-Panel (abfotografiert, hell & scharf):

| Datei | Inhalt |
| :--- | :--- |
| `T-05-step-04-farbtest.jpg` | Farbtest - Display wechselt rot/blau |
| `T-05-step-05-symbole.jpg` | Text + Bus-/Bahn-Symbole sichtbar |
| `T-05-step-06-board.jpg` | Statische Abfahrtsanzeige (Badge/Ziel/Minuten) |

## Dateien (T06 - VVS EFA-API)

Screenshots aus Terminal/Seriell-Monitor:

| Datei | Inhalt |
| :--- | :--- |
| `T-06-step-04-wlan.jpg` | „WLAN verbunden: 192.168…“ im Monitor |
| `T-06-step-05-stopfinder.jpg` | PowerShell-Ausgabe: `stopId` ermitteln |
| `T-06-step-09-abfahrten.jpg` | „Geladen: n Abfahrten“ + gefilterte Zeilen |

## Dateien (T07 - GitLab CI & OTA)

Screenshots aus der GitLab-UI und vom Seriell-Monitor:

| Datei | Inhalt |
| :--- | :--- |
| `T-07-step-01-deploy-token.jpg` | Deploy-Token erstellen (Settings → Repository) |
| `T-07-step-02-ci-variablen.jpg` | CI/CD-Variablen (Settings → CI/CD) |
| `T-07-step-03-pipeline.jpg` | Pipeline-Lauf grün (Build → Pipelines) |
| `T-07-step-04-branch-protection.jpg` | Protected branches (Settings → Repository) |
| `T-07-step-07-ota-update.jpg` | Seriell-Monitor: „[OTA] Update …“ + neue Version |

## Dateien (T08 - Alles kombinieren)

Fotos vom fertigen Gerät + ein Diagramm:

| Datei | Inhalt |
| :--- | :--- |
| `T-08-step-01-state-diagramm.jpg` | Zustandsautomat: State-Diagramm | 
| `T-08-step-03-board.jpg` | Live-Board mit Minuten auf dem Display |
| `T-08-step-05-nachtmodus.jpg` | Gedimmtes Display (Nachtmodus) |
