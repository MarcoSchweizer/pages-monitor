---
name: Write ADR
description: Erstellen eines Architecture Decision Record (ADR) als docs/adr/adrXXX_kurz-slug.md für jede dokumentierte Architektur-/Konfigurations- oder Hardware-Entscheidung im catch-it-Projekt. Nutze diesen Skill, wenn der Nutzer eine Entscheidung festhalten will.
---

# Write ADR

Dokumentiere jede wesentliche Architektur-, Konfigurations-, API- oder
Hardware-Entscheidung im Projekt **catch-it** als eigenes, kurzes
**ADR-Dokument**. Jeder Entscheidungspunkt bekommt **eine eigene Datei**.

## Namensschema

Jede Datei im Verzeichnis `docs/adr/` folgt diesem Muster:

```
adr<NUM>_<kurz-slug>.md
```

- `<NUM>`: fortlaufend (001, 002, …). `adr001` ist der erste, `adr002` der
  nächste usw.
- `<kurz-slug>`: kurzer, kebab-case Titel (z. B. `vvs-anbindung`,
  `richtung-verbleibende-zeit`, `pinout-d1-d2`).
- Beispiele: `adr001_vvs-anbindung.md`, `adr002_button-debounce.md`.

Bevor du eine neue ADR anlegst: prüfe die höchste vorhandene Nummer in
`docs/adr/` und erhöhe sie um 1.

## Ziel

Jedes ADR ist **ein Entscheidungspunkt** = eine Datei. Keine Sammel-Dateien.

## Struktur einer ADR-Datei

Verwende die Vorlage `templates/ADR_TEMPLATE.md` (relativ zu diesem Skill). Die
Vorlage inkludiert Frontmatter (`status`, `date`) und die Abschnitte
`Kontext` / `Entscheidung` / `Konsequenzen`.

## Inhaltliche Mindestangaben

| Feld      | Pflicht? | Beschreibung                                                      |
| :-------- | :------- | :---------------------------------------------------------------- |
| Titel     | ja       | Eindeutiger Name, passt zur Datei                                 |
| `status`  | ja       | meist `accepted`                                                  |
| `date`    | ja       | `YYYY-MM-DD`                                                      |
| Kontext   | ja       | Problem/Ausgangslage, Optionen kurz                               |
| Entscheidung | ja   | Was wurde gewählt und warum                                       |
| Konsequenzen | empfohlen | Vor-/Nachteile, Auswirkungen |

## Ablauf

1. Frag bei Unklarheit die Eckwerte ab (z. B. Ablage, Schema), wenn sie nicht
   bereits definiert sind.
2. Bestimme die nächste freie `<NUM>`.
3. Lege die Datei `docs/adr/adr<NUM>_<slug>.md` aus der Vorlage an.
4. Fülle alle Pflichtfelder präzise, kompakt (kein Kommentarflut).
5. Verweise im Dokument auf verwandte ADRs/Code, falls sinnvoll.

## Bedingung zur Nutzung

Erstelle nur dann eine ADR, wenn eine Entscheidung tatsächlich dokumentiert
werden soll. Für reine Implementierungs-Details ohne Entscheidung ist keine ADR
nötig.
