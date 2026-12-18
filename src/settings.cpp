#include "settings.h"
#include "menu_item.h" // MENU_* Wertebereiche (eine Wahrheitsquelle mit dem Menue)
#include <LittleFS.h>
#include <math.h>
#include <string.h>

// Referenz auf den globalen AppContext in main.cpp
extern AppContext ctx;

namespace {

constexpr char     SETTINGS_PATH[]  = "/settings.bin";
constexpr char     SETTINGS_TMP_PATH[] = "/settings.tmp";
constexpr uint32_t SETTINGS_MAGIC   = 0xCA7C1701UL;
constexpr uint16_t SETTINGS_VERSION = 4; // v4: Alert default AUS; v3: + volume; v2: + standby

struct PersistedSettings {
  uint32_t magic;
  uint16_t version;
  float    brightnessFactor;  // 0.00 .. 1.00
  int16_t  alertOffsetMin;    // 0 .. 60 min
  uint8_t  alertEnabled;      // 0 oder 1
  uint8_t  standbyTimeoutMin; // 1 .. 60 min
  uint8_t  volume;            // 0 .. AUDIO_VOLUME_MAX (aeltere Stände bis 100 werden beim Laden geklemmt)
  uint32_t checksum;
};

uint32_t calcChecksum(const PersistedSettings& s) {
  uint32_t hash = s.magic ^ s.version ^ static_cast<uint32_t>(s.alertOffsetMin) ^
                  s.alertEnabled ^ s.standbyTimeoutMin ^ s.volume;
  uint32_t brightBits = 0;
  memcpy(&brightBits, &s.brightnessFactor, sizeof(float));
  return hash ^ brightBits;
}

bool isValid(const PersistedSettings& s) {
  if (s.magic != SETTINGS_MAGIC) return false;
  if (s.version != SETTINGS_VERSION) return false;
  if (isnan(s.brightnessFactor) || s.brightnessFactor < MENU_BRIGHTNESS_MIN ||
      s.brightnessFactor > MENU_BRIGHTNESS_MAX) return false;
  if (s.alertOffsetMin < MENU_ALERT_OFFSET_MIN || s.alertOffsetMin > MENU_ALERT_OFFSET_MAX) return false;
  if (s.standbyTimeoutMin < MENU_STANDBY_MIN || s.standbyTimeoutMin > MENU_STANDBY_MAX) return false;
  // Bis 100 tolerant: als v4 gespeicherte Stände durften bis 100 % gehen;
  // hoehere Werte werden beim Laden auf AUDIO_VOLUME_MAX geklemmt
  if (s.volume > 100) return false;
  if (s.checksum != calcChecksum(s)) return false;
  return true;
}

} // namespace

void settingsResetDefaults(AppContext& targetCtx) {
  targetCtx.brightnessFactor    = 1.00f;
  targetCtx.volume              = 50;
  targetCtx.alertOffsetMin      = 4;
  targetCtx.alertEnabled        = false;
  targetCtx.standbyTimeoutMin   = 5;
}

bool settingsInit() {
  settingsResetDefaults(ctx);

  if (!LittleFS.begin()) {
    // Frisch geflashtes Board: Dateisystem einmalig anlegen
    Serial.println("[CFG] LittleFS mount fehlgeschlagen -> formatiere");
    if (!LittleFS.format() || !LittleFS.begin()) {
      Serial.println("[CFG] LittleFS nicht nutzbar -> nutze Defaults");
      return false;
    }
  }

  if (!LittleFS.exists(SETTINGS_PATH)) {
    Serial.println("[CFG] Erste Einrichtung -> schreibe Defaults");
    settingsSave(ctx);
    return true;
  }

  File f = LittleFS.open(SETTINGS_PATH, "r");
  if (!f || f.size() != sizeof(PersistedSettings)) {
    if (f) f.close();
    Serial.println("[CFG] Ungueltige Dateigroesse -> resette Defaults");
    settingsSave(ctx);
    return true;
  }

  PersistedSettings stored{};
  const size_t n = f.read(reinterpret_cast<uint8_t*>(&stored), sizeof(stored));
  f.close();

  if (n != sizeof(stored) || !isValid(stored)) {
    Serial.println("[CFG] Pruefsumme/Version ungueltig -> resette Defaults");
    settingsSave(ctx);
    return true;
  }

  ctx.brightnessFactor   = stored.brightnessFactor;
  ctx.volume             = stored.volume > AUDIO_VOLUME_MAX ? AUDIO_VOLUME_MAX
                                                            : stored.volume;
  ctx.alertOffsetMin     = stored.alertOffsetMin;
  ctx.alertEnabled       = (stored.alertEnabled != 0);
  ctx.standbyTimeoutMin  = stored.standbyTimeoutMin;

  Serial.printf("[CFG] Geladen: bright=%.2f, vol=%d%%, offset=%dmin, alert=%d, standby=%dmin\n",
                ctx.brightnessFactor, ctx.volume, ctx.alertOffsetMin, ctx.alertEnabled,
                ctx.standbyTimeoutMin);
  return true;
}

void settingsSave(const AppContext& srcCtx) {
  PersistedSettings out{};
  out.magic             = SETTINGS_MAGIC;
  out.version           = SETTINGS_VERSION;
  out.brightnessFactor  = constrain(srcCtx.brightnessFactor, MENU_BRIGHTNESS_MIN, MENU_BRIGHTNESS_MAX);
  out.alertOffsetMin    = constrain(srcCtx.alertOffsetMin, MENU_ALERT_OFFSET_MIN, MENU_ALERT_OFFSET_MAX);
  out.alertEnabled      = srcCtx.alertEnabled ? 1 : 0;
  out.standbyTimeoutMin = constrain(srcCtx.standbyTimeoutMin, MENU_STANDBY_MIN, MENU_STANDBY_MAX);
  out.volume            = constrain(srcCtx.volume, 0, AUDIO_VOLUME_MAX);
  out.checksum          = calcChecksum(out);

  // Atomares Schreiben via Temp-Datei schützt vor Datenverlust bei Stromausfall
  File f = LittleFS.open(SETTINGS_TMP_PATH, "w");
  if (!f) {
    Serial.println("[CFG] Speichern fehlgeschlagen (open)");
    return;
  }

  const size_t written = f.write(reinterpret_cast<const uint8_t*>(&out), sizeof(out));
  f.close();

  if (written != sizeof(out)) {
    LittleFS.remove(SETTINGS_TMP_PATH);
    Serial.println("[CFG] Speichern unvollstaendig");
    return;
  }

  LittleFS.remove(SETTINGS_PATH);
  if (!LittleFS.rename(SETTINGS_TMP_PATH, SETTINGS_PATH)) {
    Serial.println("[CFG] Speichern fehlgeschlagen (rename)");
  }
}