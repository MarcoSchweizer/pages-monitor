#include "menu_item.h"

// =====================================================================
// Menue-Metadaten (Tabelle): Label, Werttext und Schrittweite je Eintrag
// =====================================================================

namespace {

// --- Werttexte (Menue-Zeile rechts & Param-Editor gross) --------------

String valueBrightness(const AppContext& ctx) {
  // Zehntel-Integer -> Prozent (vermeidet Float-Drift bei 0.999...)
  const int tenth = static_cast<int>(ctx.brightnessFactor * 10.0f + 0.5f);
  return String(tenth * 10) + "%";
}

String valueAlertOffset(const AppContext& ctx) {
  return String(ctx.alertOffsetMin) + " min";
}

String valueVolume(const AppContext& ctx) {
  return String(ctx.volume) + " %";
}

String valueStandby(const AppContext& ctx) {
  return String(ctx.standbyTimeoutMin) + " min";
}

// --- Schritte (immer nur aufwaerts, am Max wrap) ----------------------

void adjustBrightness(AppContext& ctx) {
  int tenth = static_cast<int>(ctx.brightnessFactor * 10.0f + 0.5f);
  tenth = (tenth >= 10) ? 0 : tenth + 1;
  ctx.brightnessFactor = tenth * 0.1f;
}

void adjustAlertOffset(AppContext& ctx) {
  ctx.alertOffsetMin = (ctx.alertOffsetMin >= MENU_ALERT_OFFSET_MAX)
                           ? MENU_ALERT_OFFSET_MIN
                           : ctx.alertOffsetMin + 1;
}

void adjustVolume(AppContext& ctx) {
  ctx.volume = (ctx.volume >= AUDIO_VOLUME_MAX) ? 0 : ctx.volume + 5;
}

void adjustStandby(AppContext& ctx) {
  ctx.standbyTimeoutMin = (ctx.standbyTimeoutMin >= MENU_STANDBY_MAX)
                              ? MENU_STANDBY_MIN
                              : ctx.standbyTimeoutMin + 1;
}

// Die Tabelle: Index = MenuItem-Reihenfolge in types.h
const MenuItemInfo INFO[] = {
  /* EXIT              */ { "Zurueck",      nullptr,           nullptr            },
  /* BRIGHTNESS_FACTOR */ { "Helligkeit",   valueBrightness,   adjustBrightness   },
  /* ALERT_OFFSET      */ { "Alarmvorlauf", valueAlertOffset,  adjustAlertOffset  },
  /* VOLUME            */ { "Lautstaerke", valueVolume,       adjustVolume       },
  /* STANDBY_TIMEOUT   */ { "Standby",      valueStandby,      adjustStandby      },
  /* FIRMWARE_INFO     */ { "Firmware",     nullptr,           nullptr            },
};

constexpr size_t INFO_COUNT = sizeof(INFO) / sizeof(INFO[0]);

} // namespace

const MenuItemInfo& menuItemInfo(MenuItem item) {
  const uint8_t idx = static_cast<uint8_t>(item);
  return INFO[idx < INFO_COUNT ? idx : 0]; // out-of-range -> EXIT (sicher)
}
