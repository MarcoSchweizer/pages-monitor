# 3D-Druck - Quell- & Druckdateien (Gehäuse)

Hier liegt das **Archiv** der 3D-Druck-Teile des Gehäuses (Quelldatei + export).
Diese Dateien sind für die **Website nicht direkt anzeigbar** - die Bilder für
die Seiten liegen in `docs/assets/` (siehe dessen `README.md`). Dieser Ordner
ist die druck-/versionssichere Quelle.

## Layout

```
hardware/
├── README.md
└── gehaeuse/
    ├── mast.ipt            # Inventor-Quelldatei
    ├── mast.stl            # STL-Export (Druck + ggf. Browser-Viewer)
    ├── hut.ipt / hut.stl
    ├── sockel.ipt / sockel.stl
    └── display-halter.ipt / display-halter.stl
```

| Teil | Funktion im Kit | Liegt geliefert als |
| :--- | :--- | :--- |
| `mast` (pole) | hält das Display, führt die Kabel nach unten | `.ipt` + `.stl` |
| `hut` | Oberteil über dem Display | `.ipt` + `.stl` |
| `sockel` | Standfuß inkl. ESP-Halter | `.ipt` + `.stl` |
| `display-halter` | Halterung für das ST7789-Panel | `.ipt` + `.stl` |

## Konventionen

- Pro Teil immer **Quelle (`.ipt`)** **und** Druckexport (`.stl`) ablegen.
- Druckempfehlungen (Material, Auflösung, Support) als kurze Notiz im selben
  Ordner (z. B. `DRUCK-EMPFEHLUNG.md`), nicht in den Dateinamen packen.
- **Rendervorlagen für die Website:** gerenderte/abfotografierte Bilder der
  Gehäuseteile gehören nach `docs/assets/` (Datei `step-…-*.jpg` je Bauschritt).

## Warum nicht `.ipt` direkt auf der Website?

`.ipt` ist ein proprietäres Autodesk-Inventor-Format - Browser können es nicht
anzeigen. Für die Seiten nutzen wir deshalb gerenderte Bilder (`.jpg`), für
Download-Zwecke bei Bedarf die `.stl` (z. B. per `model-viewer`).
