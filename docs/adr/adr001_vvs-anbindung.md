---
title: VVS-Abfahrtsdaten einbinden (Sielmingen Kantstraße)
status: accepted
date: 2026-12-10
---

# VVS-Abfahrtsdaten einbinden

## Kontext

Der Abfahrtsmonitor soll echte Echtzeit-Abfahrten des VVS anzeigen. Ziel ist
die Haltestelle **Sielmingen, Kantstraße**. Die Haltestellen-ID war nicht
bekannt und die JSON-Antwort der EFA-Schnittstelle ist groß (>36 KB), was auf
dem ESP8266 (nur ~40 KB nutzbarer SRAM) wegen der dokumentierten
`IncompleteInput`-Abbrüche bei TLS-Antworten riskant ist.

### Ermittelte Daten (live abgefragt, 2026-12-10)

| Feld | Wert |
| :--- | :--- |
| Haltestelle | Sielmingen, Kantstraße |
| `stopId` (Dev-Haltestellen-ID) | `5002033` |
| globale ID (DHID) | `de:08116:2033` |
| Linie | **74** (einzige Linie an dieser Haltestelle) |

Die `XML_DM_REQUEST`-Abfrage liefert an dieser Haltestelle nur drei Ziele:

- **74 → Bernhausen** (deine Richtung)
- **74 → Degerloch ZOB** (deine Richtung, Verlängerung derselben Fahrt)
- **74 → Nürtingen ZOB** (Gegenrichtung, **soll ausgeblendet werden**)

## Entscheidung

1. **Mehrere Optionen gewogen**:
   - **A – Clientseitig filtern:** ESP lädt die komplette Antwort (~36 KB) und
     sortiert selbst. Flexibel, aber hohe RAM-Last → `IncompleteInput`-Risiko.
   - **B – Wenig holen, minimal filtern:** Haltestelle-only, kleines `limit`,
     nur Linie/Ziel/Abfahrtszeit(plan+Echtzeit) auslesen → **gewählt** wegen
     weniger Last am ESP.

2. **Anzeige:** Linie **und** Ziel werden gezeigt.

3. **Richtungsfilter:** Nur Abfahrten, deren **Ziel** `Bernhausen` **oder**
   `Degerloch ZOB` ist. **Nürtingen ZOB wird ausgeblendet.**

4. **Zeitfelder:** `departureTimeEstimated` (Echtzeit) verwenden, sonst auf
   `departureTimePlanned` zurückfallen. Beides liegt als UTC vor.

## Konsequenzen

- **Stabiler auf dem ESP8266:** Antwort bleibt durch kleines `limit` + minimales
  Auslesen klein; das `IncompleteInput`-Fehlerbild wird umgangen.
- **Richtung sauber:** `destination`-Whitelist (Bernhausen/Degerloch) trifft
  exakt die gewünschte Fahrt und blendet die Gegenrichtung Nürtingen aus.
- **Einfach haltbar:** Da nur Linie 74 fährt, lässt sich die Auswahl über den
  Ziel-Filter realisieren (das Kit filtert lokal, weil die EFA-Schnittstelle
  `direction_dm` ignoriert).
- **To-do:** `config.h` (Haltestellen/`stopId`/`lineFilter`/`destinationContains`)
  und der EFA-Client (`efa_client.*`) müssen noch gemäß dieser Entscheidung
  umgesetzt werden; dieser Punkt wird über einen separaten Eintrag/ADR-Ausbau
  geführt.
