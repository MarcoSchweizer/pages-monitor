#include <Arduino.h>
#define LGFX_USE_V1
#include <LovyanGFX.hpp>
#include <time.h>
#include "config.h"
#include "display_manager.h"
#include "display_figures.h"
#include "efa_client.h"
#include "net_manager.h" // wifiGetLocalIp (Firmware-Seite)

// =====================================================================
// Display Manager (ST7789 170x320 via LovyanGFX)
// =====================================================================

// Panel-Konfiguration (ST7789 170x320) - Werte aus config.h
class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel;
  lgfx::Bus_SPI      _bus;
public:
  LGFX() {
    auto b = _bus.config();      // SPI-Bus
    b.pin_sclk   = PIN_SCK;
    b.pin_mosi   = PIN_MOSI;
    b.pin_miso   = PIN_MISO;
    b.pin_dc     = PIN_DC;
    b.freq_write = TFT_SPI_FREQ;
    _bus.config(b);
    _panel.setBus(&_bus);

    auto p = _panel.config();    // Panel
    p.pin_cs        = PIN_CS;
    p.pin_rst       = PIN_RST;
    p.memory_width  = TFT_MEM_WIDTH;
    p.memory_height = TFT_MEM_HEIGHT;
    p.panel_width   = TFT_WIDTH;
    p.panel_height  = TFT_HEIGHT;
    p.offset_x      = TFT_OFFSET_X;
    p.offset_y      = TFT_OFFSET_Y;
    p.invert        = TFT_INVERT;
    p.rgb_order     = TFT_RGB_ORDER;
    _panel.config(p);
    setPanel(&_panel);
  }
};
LGFX tft;

bool displayInit() {
  analogWriteRange(BL_PWM_MAX);       // Duty-Skala fixieren (core-abhaengiger Default)
  analogWrite(PIN_BL, BL_PWM_MAX);    // Backlight an (Splash hell)

  tft.init();
  pinMode(PIN_GPIO12_FREE, OUTPUT);   // GPIO12 nach SPI-Init freigeben (HW-MISO)
  tft.setRotation(TFT_ROTATION);

  // Startbildschirm (wird vom ersten Render ueberschrieben)
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(2);
  tft.drawString("catch-it", tft.width() / 2, tft.height() / 2);
  return true;
}

// =====================================================================
// Backlight & Dimmen (PIN_BL/GPIO5: PWM via analogWrite)
// =====================================================================
static bool blPower    = true;       // displaySetPower-Zustand (LIGHT_SLEEP schaltet ab)
static int  wantedDuty = BL_PWM_MAX; // Ziel-Duty aus displayApplyBrightness

static void blApply() { analogWrite(PIN_BL, blPower ? wantedDuty : 0); }

void displaySetPower(bool powerOn) {
  if (blPower == powerOn) return;
  blPower = powerOn;
  blApply();
}

void displayApplyBrightness(int ldrRaw, float factor) {
  // Sanfte Rampe: unter DARK aus, oberhalb LIGHT voll, dazwischen linear.
  // Der Nutzer-Faktor skaliert das Ergebnis (0.0 = aus, 1.0 = volle Rampe).
  int duty = 0;
  if (ldrRaw >= LDR_LIGHT_THRESHOLD) {
    duty = BL_PWM_MAX;
  } else if (ldrRaw > LDR_DARK_THRESHOLD) {
    duty = (ldrRaw - LDR_DARK_THRESHOLD) * BL_PWM_MAX /
           (LDR_LIGHT_THRESHOLD - LDR_DARK_THRESHOLD);
  }
  duty = static_cast<int>(duty * factor);

  if (duty != wantedDuty) {  // nur bei Aenderung schreiben (jede Loop-Iteration)
    wantedDuty = duty;
    blApply();
  }
}

// =====================================================================
// Seiten (Pages) - Abfahrts-Board & Einstellungs-Menue
// =====================================================================
namespace {

constexpr int BOARD_ROW_Y0  = 26;   // erste Abfahrtszeile unter der Kopfzeile
constexpr int BOARD_ROW_H   = 34;   // bis zu 4 Zeilen: 26 + 4*34 = 162 <= 170
constexpr int BOARD_ICON_X  = 58;
constexpr int BOARD_DEST_X  = 80;   // Ziel, 13 Zeichen breit (Default-Font)

bool isSbahn(const String& line) {
  return line.length() > 0 && (line[0] == 'S' || line[0] == 's');
}

void drawDestTruncated(const String& dest, int x, int y) {
  // Default-Font: 6 px Vorschub pro Zeichen * TextSize 2 -> 13 Zeichen passen
  String shown = dest;
  if (shown.length() > 13) {
    shown.remove(11);
    shown += "..";
  }
  tft.drawString(shown, x, y);
}

void renderBoardPage(const AppContext& ctx) {
  tft.fillScreen(COL_BLACK);

  // Kopfzeile: WLAN-/Alarm-Status links, Uhrzeit rechts
  drawWifiIcon(tft, 8, 4, COL_BLACK);
  // Alarm-Status immer sichtbar: AN = weisse Wellen, AUS = grau + Strike
  // (sonst ist der DOUBLE-Toggle auf alertEnabled unsichtbar)
  drawBuzzerIcon(tft, 28, 3, COL_BLACK, ctx.alertEnabled ? COL_WHITE : COL_GREY);
  if (!ctx.alertEnabled) {
    tft.fillTriangle(28, 16, 31, 16, 41, 4, COL_GREY);
    tft.fillTriangle(28, 16, 38, 4, 41, 4, COL_GREY);
  }
  const time_t now = time(nullptr);
  char clock[6] = "";
  strftime(clock, sizeof(clock), "%H:%M", localtime(&now));
  tft.setTextSize(2);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::top_right);
  tft.drawString(clock, tft.width() - 8, 2);

  const std::vector<Departure>& deps = efaDepartures();
  if (deps.empty()) {
    tft.setTextDatum(lgfx::textdatum::middle_center);
    tft.setTextColor(COL_RED);
    tft.drawString("Keine Abfahrten", tft.width() / 2, tft.height() / 2 + 10);
    return;
  }

  tft.setTextDatum(lgfx::textdatum::top_left);
  const uint8_t count =
      deps.size() > MAX_DEPARTURES ? MAX_DEPARTURES : deps.size();
  for (uint8_t i = 0; i < count; ++i) {
    const Departure& d = deps[i];
    const int y = BOARD_ROW_Y0 + i * BOARD_ROW_H;

    // 1) Linien-Badge + Fahrzeug-Icon (S-Bahn = rot/Zug, Bus = blau/Bus)
    const uint16_t badgeCol = isSbahn(d.line) ? COL_RED : COL_BLUE;
    tft.setTextColor(badgeCol);
    tft.drawString(d.line, 8, y);
    if (isSbahn(d.line)) drawTrainIcon(tft, BOARD_ICON_X, y + 2, COL_BLACK, badgeCol);
    else                 drawBusIcon(tft, BOARD_ICON_X, y + 2, COL_BLACK, badgeCol);

    // 2) Ziel
    tft.setTextColor(COL_WHITE);
    drawDestTruncated(d.destination, BOARD_DEST_X, y);

    // 3) Minuten rechtsbuendig; Farbe codiert die Verspaetung:
    //    rot/orange ab Schwelle, gelb = Echtzeit puenktlich, weiss = Fahrplan
    long minutes = static_cast<long>(d.departureEpoch - now) / 60;
    if (minutes < 0) minutes = 0;
    tft.setTextDatum(lgfx::textdatum::top_right);
    uint16_t minuteCol = COL_WHITE;
    if (d.isRealtime) {
      if      (d.delayMin >= DELAY_RED_MIN)    minuteCol = COL_RED;
      else if (d.delayMin >= DELAY_ORANGE_MIN) minuteCol = COL_ORANGE;
      else                                     minuteCol = COL_YELLOW;
    }
    tft.setTextColor(minuteCol);
    tft.drawString(String(minutes), tft.width() - 8, y);
    tft.setTextDatum(lgfx::textdatum::top_left);
  }
}

// Untermenü-Pfeil als gefuelltes Dreieck (Default-Font hat kein "►"-Glyph)
static void drawSubmenuArrow(lgfx::LGFXBase& g, int x, int y, uint16_t col) {
  g.fillTriangle(x, y, x, y + 10, x + 8, y + 5, col);
}

void renderMenuPage(const AppContext& ctx) {
  tft.fillScreen(COL_BLACK);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);

  // Kopf: Zahnrad-Icon zentriert, Titel darunter (Icon + Titel passen
  // nicht in eine 170-px-Zeile)
  drawSettingsIcon(tft, tft.width() / 2 - 7, 2, COL_BLACK, COL_WHITE);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.drawString("Einstellungen", tft.width() / 2, 26);
  tft.setTextDatum(lgfx::textdatum::top_left);

  // Reihenfolge wie MenuItem-Enum. Auswahl = gelbe Zeile (Label + Wert),
  // "Zurueck" mit Rueck-Pfeil, "Firmware" oeffnet ein Untermenue (Dreieck)
  static const char* LABELS[] =
      { "Zurueck", "Helligkeit", "Alarmvorlauf", "Lautstaerke", "Standby", "Firmware" };
  for (uint8_t i = 0; i < static_cast<uint8_t>(MenuItem::COUNT); ++i) {
    const int  y        = 52 + i * 26;
    const bool selected = (static_cast<uint8_t>(ctx.selectedMenuItem) == i);
    const uint16_t rowCol = selected ? COL_YELLOW : COL_WHITE;
    tft.setTextColor(rowCol);
    tft.drawString(LABELS[i], 8, y);

    switch (static_cast<MenuItem>(i)) {
      case MenuItem::EXIT:
        drawBackArrowIcon(tft, tft.width() - 22, y + 3, COL_BLACK, rowCol);
        break;
      case MenuItem::BRIGHTNESS_FACTOR:
        tft.setTextDatum(lgfx::textdatum::top_right);
        tft.drawString(String(static_cast<int>(ctx.brightnessFactor * 100)) + "%",
                       tft.width() - 8, y);
        tft.setTextDatum(lgfx::textdatum::top_left);
        break;
      case MenuItem::ALERT_OFFSET:
        tft.setTextDatum(lgfx::textdatum::top_right);
        tft.drawString(String(ctx.alertOffsetMin) + " min", tft.width() - 8, y);
        tft.setTextDatum(lgfx::textdatum::top_left);
        break;
      case MenuItem::VOLUME:
        tft.setTextDatum(lgfx::textdatum::top_right);
        tft.drawString(String(ctx.volume) + " %", tft.width() - 8, y);
        tft.setTextDatum(lgfx::textdatum::top_left);
        break;
      case MenuItem::STANDBY_TIMEOUT:
        tft.setTextDatum(lgfx::textdatum::top_right);
        tft.drawString(String(ctx.standbyTimeoutMin) + " min", tft.width() - 8, y);
        tft.setTextDatum(lgfx::textdatum::top_left);
        break;
      case MenuItem::FIRMWARE_INFO:
        drawSubmenuArrow(tft, tft.width() - 16, y + 3, rowCol);
        break;
      default:
        break;
    }
  }
}

void renderParamEditorPage(const AppContext& ctx) {
  tft.fillScreen(COL_BLACK);
  tft.setTextSize(2);
  tft.setTextColor(COL_WHITE);
  tft.setTextDatum(lgfx::textdatum::top_left);

  // Titel = Parametername; der Cursor ist hier der Menue-Eintrag selbst
  static const char* NAMES[] =
      { "", "Helligkeit", "Alarmvorlauf", "Lautstaerke", "Standby", "" };
  const MenuItem param = ctx.selectedMenuItem;
  tft.drawString(NAMES[static_cast<uint8_t>(param)], 8, 4);

  // Wert gross + gelb, mittig
  String value;
  switch (param) {
    case MenuItem::BRIGHTNESS_FACTOR: value = String(static_cast<int>(ctx.brightnessFactor * 100)) + "%"; break;
    case MenuItem::ALERT_OFFSET:      value = String(ctx.alertOffsetMin) + " min";    break;
    case MenuItem::VOLUME:            value = String(ctx.volume) + " %";             break;
    case MenuItem::STANDBY_TIMEOUT:   value = String(ctx.standbyTimeoutMin) + " min"; break;
    default:                          value = "-"; break;
  }
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextSize(4);
  tft.setTextColor(COL_YELLOW);
  tft.drawString(value, tft.width() / 2, tft.height() / 2 - 10);

  // Bedienhinweise klein + grau
  tft.setTextSize(1);
  tft.setTextColor(COL_GREY);
  tft.drawString("Kurz: +1   Halten: schnell", tft.width() / 2, 280);
  tft.drawString("Doppel: zurueck", tft.width() / 2, 294);
  tft.setTextDatum(lgfx::textdatum::top_left);
}

void renderFirmwarePage(const AppContext& ctx) {
  tft.fillScreen(COL_BLACK);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);

  // Cursor 0: Zurueck (ganz oben, mit Rueck-Pfeil)
  const bool selBack = (ctx.firmwareCursor == 0);
  tft.setTextColor(selBack ? COL_YELLOW : COL_WHITE);
  tft.drawString("Zurueck", 8, 4);
  drawBackArrowIcon(tft, tft.width() - 22, 7, COL_BLACK, selBack ? COL_YELLOW : COL_WHITE);

  // Version: Label weiss, Wert grau darunter
  tft.setTextColor(COL_WHITE);
  tft.drawString("Version", 8, 48);
  tft.setTextColor(COL_GREY);
  tft.drawString(FIRMWARE_VERSION, 24, 70);

  // IP: Label weiss, Wert grau darunter (volle Breite fuer lange IPs)
  tft.setTextColor(COL_WHITE);
  tft.drawString("IP", 8, 104);
  const String ip = wifiGetLocalIp().toString(); // binden, nicht temporaer verketten
  tft.setTextColor(COL_GREY);
  tft.drawString(ip, 24, 126);

  // Cursor 1: Software (Oster-Ei) + Untermenue-Pfeil
  const bool sel = (ctx.firmwareCursor == 1);
  tft.setTextColor(sel ? COL_YELLOW : COL_WHITE);
  tft.drawString("Software", 8, 170);
  drawSubmenuArrow(tft, tft.width() - 16, 173, sel ? COL_YELLOW : COL_WHITE);
}

void renderSoftwareInfoPage() {
  tft.fillScreen(COL_BLACK);

  // Easter Egg: die Firmware-Figur zentriert, Caption darunter
  drawFirmwareIcon(tft, tft.width() / 2 - 6, tft.height() / 2 - 28, COL_BLACK, COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.setTextColor(COL_GREY);
  tft.drawString("catch it", tft.width() / 2, tft.height() / 2 + 12);
  tft.setTextDatum(lgfx::textdatum::top_left);
}

} // namespace

void displayRenderActivePage(const AppContext& ctx) {
  switch (ctx.currentPage) {
    case UiPage::MAIN_BOARD:    renderBoardPage(ctx);       break;
    case UiPage::SETTINGS_MENU: renderMenuPage(ctx);        break;
    case UiPage::PARAM_EDIT:    renderParamEditorPage(ctx); break;
    case UiPage::FIRMWARE_INFO: renderFirmwarePage(ctx);    break;
    case UiPage::SOFTWARE_INFO: renderSoftwareInfoPage();   break;
    default:                    renderBoardPage(ctx);       break;
  }
}

void displayShowStatus(const char* title, const char* sub) {
  // Lade-/Statusbild: Titel oben, optionale Info-Zeile darunter
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::middle_center);
  tft.drawString(title, tft.width() / 2, tft.height() / 2 - 16);
  if (sub && sub[0]) {
    tft.drawString(sub, tft.width() / 2, tft.height() / 2 + 16);
  }
}

// =====================================================================
// Checklisten-Glyphen (Haken / X / Spinner / offener Kreis)
// =====================================================================
static void drawCheckGlyph(lgfx::LGFXBase& g, int cx, int cy, CheckState state) {
  switch (state) {
    case CheckState::PASS:
      g.fillCircle(cx, cy, 6, COL_GREEN);
      g.drawLine(cx - 3, cy,     cx - 1, cy + 3, COL_WHITE);  // Haken
      g.drawLine(cx - 1, cy + 3, cx + 4, cy - 3, COL_WHITE);
      g.drawLine(cx - 3, cy + 1, cx - 1, cy + 4, COL_WHITE);
      g.drawLine(cx - 1, cy + 4, cx + 4, cy - 2, COL_WHITE);
      break;
    case CheckState::FAIL:
      g.fillCircle(cx, cy, 6, COL_RED);
      g.drawLine(cx - 3, cy - 3, cx + 3, cy + 3, COL_WHITE);  // X
      g.drawLine(cx - 3, cy + 3, cx + 3, cy - 3, COL_WHITE);
      g.drawLine(cx - 4, cy - 3, cx + 2, cy + 3, COL_WHITE);
      g.drawLine(cx - 4, cy + 3, cx + 2, cy - 3, COL_WHITE);
      break;
    case CheckState::RUNNING:
      for (int a = 0; a < 360; a += 90) {                     // 4 Bogen mit Luecken
        g.drawArc(cx, cy, 6, 5, a + 10, a + 70, COL_CYAN);
      }
      break;
    case CheckState::PENDING:
    default:
      g.drawCircle(cx, cy, 6, COL_BLUE);
      break;
  }
}

void displayRenderChecklist(const char* title, const CheckItem* items,
                            uint8_t count, uint8_t activeIndex) {
  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);

  tft.drawString(title, 8, 4);

  // bis zu 7 Zeilen * 20 px + Titel <= 170 px (Rotation 1: 320x170)
  for (uint8_t i = 0; i < count; ++i) {
    const int y = 24 + i * 20;
    if (i == activeIndex) {
      tft.fillRect(0, y, tft.width(), 20, COL_HIGHLIGHT);
    }
    drawCheckGlyph(tft, 16, y + 10, items[i].state);
    tft.drawString(items[i].label, 30, y + 2);
  }
}

void displayShowError(ErrorCode error) {
  // Zeichnet nur bei geaenderter Fehlermaske neu (SYS_ERROR ruft jede
  // Loop-Iteration auf); aeussert sich als "steht das Fehlerbild"
  static ErrorCode lastShown = 0xFFFF;
  if (error == lastShown) return;
  lastShown = error;

  struct FlagText {
    ErrorCode   flag;
    const char* text;
  };
  static const FlagText FLAGS[] = {
    { GPIO_ERR,    "GPIO"    },
    { DISPLAY_ERR, "Display" },
    { WIFI_ERR,    "WLAN"    },
    { TIME_ERR,    "Time"    },
    { OTA_ERR,     "OTA"     },
    { EFA_ERR,     "EFA"     },
    { AUDIO_ERR,   "Audio"   },
    { SYS_ERR,     "System"  },
  };

  tft.fillScreen(COL_BLACK);
  tft.setTextColor(COL_WHITE);
  tft.setTextSize(2);
  tft.setTextDatum(lgfx::textdatum::top_left);
  tft.drawString("System Error", 8, 4);

  // Eine Zeile pro gesetztem Flag, rotes X wie in der Boot-Checkliste
  int y = 30;
  for (auto& f : FLAGS) {
    if (!(error & f.flag)) continue;
    if (y + 22 > tft.height() - 16) break;  // Platz fuer Hinweiszeile
    drawCheckGlyph(tft, 16, y + 11, CheckState::FAIL);
    tft.drawString(f.text, 30, y + 3);
    y += 22;
  }

  tft.setTextSize(1);
  tft.drawString("Press button to restart", 8, tft.height() - 12);
}

lgfx::LGFXBase& displayPanel() { return tft; }
