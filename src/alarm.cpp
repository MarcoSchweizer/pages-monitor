#include "alarm.h"
#include <Arduino.h>
#include <time.h>
#include "audio.h"      // audioPlaySound(SOUND_ALARM), audioStop
#include "efa_client.h" // efaDepartures - Alarm gegen die naechste Abfahrt

// =====================================================================
// Alarm-Policy: entscheidet anhand der Abfahrtsliste, wann der
// Klingelton laeuft - der Ton selbst gehoert dem audio-Modul.
// =====================================================================

// Nach Snooze ruhig bleiben, bis keine Abfahrt mehr im Vorlauffenster ist
// (sonst springt der Alarm sofort auf die naechste Verbindung um)
static bool snoozeWindowActive = false;

// Abfahrt, fuer die zuletzt alarmiert wurde (0 = keine); verhindert den
// Sofort-Neustart fuer dieselbe Verbindung
static time_t alarmEpoch = 0;

static void alarmStop(AppContext& ctx, bool dismissed) {
  audioStop();
  if (ctx.buzzerRinging) {
    ctx.buzzerRinging = false;
    ctx.buzzerSnoozed = dismissed;
  }
  if (dismissed) {
    snoozeWindowActive = true; // Ruhe, bis das Vorlauffenster frei ist
  }
}

void alarmCheck(AppContext& ctx) {
  if (!ctx.alertEnabled || ctx.buzzerRinging) return;

  const time_t now = time(nullptr);

  // Snooze-Ruhe: solange noch IRGENDEINE Abfahrt im Vorlauffenster steht,
  // nicht erneut alarmieren (der Abflug der snoozed-Verbindung allein
  // reicht nicht - die naechste steht ja oft schon im Fenster).
  if (snoozeWindowActive) {
    for (const Departure& d : efaDepartures()) {
      const long sec = static_cast<long>(d.departureEpoch - now);
      if (sec > static_cast<long>(ctx.alertOffsetMin) * 60L) break;
      if (sec < 0) continue; // bereits abgefahren
      return; // Fenster noch belegt -> still bleiben
    }
    snoozeWindowActive = false; // Fenster frei -> Alarm wieder scharf
  }

  // Naechste (frueheste) Abfahrt innerhalb des Vorlaufs suchen; die Liste
  // ist nach Abfahrtszeit sortiert, deshalb genuegt der erste Treffer.
  for (const Departure& d : efaDepartures()) {
    const long sec = static_cast<long>(d.departureEpoch - now);
    if (sec > static_cast<long>(ctx.alertOffsetMin) * 60L) break;
    if (sec < 0) continue; // bereits abgefahren
    if (d.departureEpoch == alarmEpoch) continue; // schon gelaufen

    // Alarm starten: Muster loopt bis Snooze oder Abfahrt erreicht ist
    alarmEpoch        = d.departureEpoch;
    ctx.buzzerSnoozed = false;
    ctx.buzzerRinging = true;
    audioPlaySound(SOUND_ALARM);
    return;
  }
}

void alarmUpdate(AppContext& ctx) {
  if (ctx.buzzerRinging && time(nullptr) >= alarmEpoch) {
    alarmStop(ctx, false);
  }
}

void alarmSnooze(AppContext& ctx) {
  // Snooze = Dismiss: der Alarm fuer DIESE Abfahrt ist beendet (alarmEpoch
  // bleibt als Merker gesetzt, kein erneutes Anspringen)
  alarmStop(ctx, true);
}
