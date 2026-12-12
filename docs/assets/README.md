# Grafiken & Bilder

Alle Bilder der Website liegen in diesem Ordner **`docs/assets/`** – GitLab
Pages veröffentlicht `docs/` komplett nach `public/` (siehe `.gitlab-ci.yml`,
Job `pages`). Relative Pfade wie `assets/…` in den Seiten-Fragmenten greifen
also hier.

## Konventionen

- **Dateinamen:** kebab-case, ohne Umlaute/Leerzeichen, sprechender Name.
- **Format:** Fotos als `.jpg` mit moderater Komprimierung (unter ~300 KB);
  Schaltplan/Pinout als **`.svg`** (Vektor, verlustfrei skalierbar).
- **Maße:** Fotos im Seitenverhältnis **16:9** aufnehmen/croppen – so füllt das
  Bild das Showcase auf der Catch-It-Übersicht aus.

## Dateien (Catch-It Übersicht)

Die Stationen der Übersicht lesen die Bilder automatisch – **einfach die Datei
mit dem passenden Namen hier einlegen**, der Platzhalter verschwindet dann
(kein Code-Ändern nötig):

| Datei | Station / Verwendung |
| :--- | :--- |
| `catchit.jpg` | Titelbild (Startseite „Catch-It“) |
| `stage-00-einzelteile.jpg` | Einzelteile – Bausatz in Stücken (T00) |
| `stage-01-montiert.jpg` | Montiert – Gehäuse zu, Peripherie aus (T02) |
| `stage-02-buzzer.jpg` | Buzzer aktiv – Audio-/GPIO-Test (T03) |
| `stage-03-display.jpg` | Display aktiv – erstes Bild auf dem Panel (T04) |
| `stage-04-eta.jpg` | Live-Abfahrten – VVS-EFA-API (T05) |
| `stage-05-ota.jpg` | OTA – Funk-Updates über GitLab-CI (T06) |
| `stage-06-komplett.jpg` | Komplett – fertiger Abfahrtsmonitor (T07) |

Die Zuordnung Station → Etappe steht im Dashboard-Code
(`docs/app.js`, `buildStages`).

## Dateien (T00 – Bau-Anleitung)

`schematic`/Pinout und die 11 Bauschritte greifen ebenfalls automatisch auf
diese Namen zu (Platzhalter verschwindet, sobald die Datei liegt):

| Datei | Inhalt |
| :--- | :--- |
| `schaltplan.svg` | Schaltplan (Verdrahtung aller Komponenten) |
| `step-01-pinleisten.jpg` | Stiftleisten auf den ESP löten |
| `step-02-verdrahtung.jpg` | Kabel sortieren/vorbereiten |
| `step-03-einkleben.jpg` | USB-Port, Taster, LDR, Piezo einkleben |
| `step-04-kuerzen.jpg` | Leitungen auf Länge kürzen |
| `step-05-mast-faden.jpg` | Display-Kabel durch den Mast führen |
| `step-06-verloeten.jpg` | Komponenten verlöten |
| `step-07-einschalt-test.jpg` | Erster Einschalt-Test (Micro-USB) |
| `step-08-display-einkleben.jpg` | Display in den Halter kleben |
| `step-09-oberteil.jpg` | Display-Halter am Mast, Hut aufsetzen |
| `step-10-sockel.jpg` | Mast in Sockel, ESP festschrauben |
| `step-11-endkontrolle.jpg` | Endkontrolle im fertigen Gehäuse |

## Dateien (T01 – Git & Repo)

Screenshots der GitLab-UI (Fork, Clone-URL, Merge Request); Terminal-Schritte
kommen ohne Bild aus:

| Datei | Inhalt |
| :--- | :--- |
| `step-01-fork.jpg` | Fork-Button im Vorlagen-Repo (GitLab-UI) |
| `step-02-clone.jpg` | Clone-URL kopieren (GitLab-UI) |
| `step-08-merge-request.jpg` | Merge Request `tutorial` → `main` (GitLab-UI) |

## Dateien (T02 – PlatformIO & Struktur)

Screenshots der Entwicklungsumgebung und der ersten Programmläufe:

| Datei | Inhalt |
| :--- | :--- |
| `step-01-vscode-pio.jpg` | PlatformIO-IDE im VS-Code-Marketplace |
| `step-02-treiber.jpg` | Geräte-Manager bzw. `pio device list` (Port) |
| `step-03-struktur.jpg` | Ordnerstruktur im VS-Code-Explorer |
| `step-04-hello-world.jpg` | „Hello World!“ im Seriell-Monitor |

## Dateien (T03 – Hardware-Tests)

Screenshots aus dem Seriell-Monitor (Terminal), keine Hardware-Fotos:

| Datei | Inhalt |
| :--- | :--- |
| `step-03-ldr.jpg` | LDR-Werte ändern sich mit dem Licht |
| `step-05-button-ton.jpg` | „Button gedrückt!“ + LDR im Monitor |

## Dateien (T04 – Display & Design)

Fotos vom Display-Panel (abfotografiert, hell & scharf):

| Datei | Inhalt |
| :--- | :--- |
| `step-04-farbtest.jpg` | Farbtest – Display wechselt rot/blau |
| `step-05-symbole.jpg` | Text + Bus-/Bahn-Symbole sichtbar |
| `step-06-board.jpg` | Statische Abfahrtsanzeige (Badge/Ziel/Minuten) |

## Dateien (T05 – VVS EFA-API)

Screenshots aus Terminal/Seriell-Monitor:

| Datei | Inhalt |
| :--- | :--- |
| `step-04-wlan.jpg` | „WLAN verbunden: 192.168…“ im Monitor |
| `step-05-stopfinder.jpg` | PowerShell-Ausgabe: `stopId` ermitteln |
| `step-09-abfahrten.jpg` | „Geladen: n Abfahrten“ + gefilterte Zeilen |

## Dateien (T06 – GitLab CI & OTA)

Screenshots aus der GitLab-UI und vom Seriell-Monitor:

| Datei | Inhalt |
| :--- | :--- |
| `step-01-deploy-token.jpg` | Deploy-Token erstellen (Settings → Repository) |
| `step-02-ci-variablen.jpg` | CI/CD-Variablen (Settings → CI/CD) |
| `step-03-pipeline.jpg` | Pipeline-Lauf grün (Build → Pipelines) |
| `step-04-branch-protection.jpg` | Protected branches (Settings → Repository) |
| `step-07-ota-update.jpg` | Seriell-Monitor: „[OTA] Update …“ + neue Version |

## Dateien (T07 – Alles kombinieren)

Fotos vom fertigen Gerät + ein Diagramm:

| Datei | Inhalt |
| :--- | :--- |
| `step-01-state-diagramm.jpg` | Zustandsautomat: State-Diagramm | 
| `step-03-board.jpg` | Live-Board mit Minuten auf dem Display |
| `step-05-nachtmodus.jpg` | Gedimmtes Display (Nachtmodus) |
