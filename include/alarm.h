// alarm.h
#pragma once
#include "types.h"

// =====================================================================
// Alarm-Modul: Policy (WANN klingelt), getrennt vom Audio-Output
// (WIE klingelt - audio.*)
//
// alarmCheck waehlt anhand der EFA-Abfahrten die naechste Verbindung im
// Vorlauffenster und startet den Klingelton; alarmUpdate beendet ihn,
// wenn die Abfahrt erreicht ist; alarmSnooze dismissed ihn mit
// Ruhefenster. Der Klingel-Zustand lebt im AppContext (buzzerRinging/
// buzzerSnoozed), der Ton im Audio-Modul.
// =====================================================================

/**
 * Check whether an alarm should sound based on current departures
 * - Targets the soonest departure within ctx.alertOffsetMin minutes
 * - Fires once per departure (marker); the tone loops until
 *   alarmSnooze() or the departure time is reached
 * - Sets ctx.buzzerRinging on start
 * - Non-blocking; call every loop iteration (IDLE)
 */
void alarmCheck(AppContext& ctx);

/**
 * Auto-stop: end the alarm once its departure is reached
 * - Clears ctx.buzzerRinging (buzzerSnoozed stays false)
 * - Call every loop iteration (also outside IDLE)
 */
void alarmUpdate(AppContext& ctx);

/**
 * Stop the alarm for the current departure (dismiss)
 * - Marks the departure as alarmed (no re-trigger)
 * - Sets ctx.buzzerSnoozed and keeps quiet until the offset window is
 *   free of any departure again
 */
void alarmSnooze(AppContext& ctx);
