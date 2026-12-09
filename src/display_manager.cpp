#include "config.h"

#if defined(COMPONENT_DISPLAY) && COMPONENT_DISPLAY

#include "display_manager.h"

#include <LovyanGFX.hpp>
#include <time.h>

namespace {

// ---------------------------------------------------------------------
// Farbpalette (RGB565)
// ---------------------------------------------------------------------
constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
  return static_cast<uint16_t>(((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3));
}

constexpr uint16_t COL_BG        = rgb565(8, 12, 18);
constexpr uint16_t COL_ROW_ALT   = rgb565(14, 20, 30);
constexpr uint16_t COL_HEADER    = rgb565(18, 26, 38);
constexpr uint16_t COL_TEXT      = rgb565(235, 238, 242);
constexpr uint16_t COL_MUTED     = rgb565(145, 155, 170);
constexpr uint16_t COL_ACCENT    = rgb565(255, 150, 0);
constexpr uint16_t COL_GREEN     = rgb565(0, 210, 120);
constexpr uint16_t COL_RED       = rgb565(235, 55, 70);
constexpr uint16_t COL_SEP       = rgb565(40, 50, 65);

constexpr int ROW_TOP    = 28;
constexpr int ROW_HEIGHT = (TFT_HEIGHT - ROW_TOP) / MAX_DEPARTURES;

class LGFX : public lgfx::LGFX_Device {
  lgfx::Panel_ST7789 _panel_instance;
  lgfx::Bus_SPI _bus_instance;

public:
  LGFX() {
    {
      // ESP8266: feste HW-SPI-Pins SCK=14, MOSI=13. Es gibt kein spi_host
      // und kein Light_PWM. CS/DC frei belegbar, RST liegt auf Board-RST (-1).
      auto cfg = _bus_instance.config();
      cfg.spi_mode = TFT_SPI_MODE;
      cfg.freq_write = TFT_SPI_FREQ_WRITE;
      cfg.freq_read = 10000000;
      cfg.pin_sclk = PIN_SCK;
      cfg.pin_mosi = PIN_MOSI;
      cfg.pin_miso = -1;
      cfg.pin_dc = PIN_DC;
      cfg.spi_3wire = false;
      _bus_instance.config(cfg);
      _panel_instance.setBus(&_bus_instance);
    }
    {
      auto cfg = _panel_instance.config();
      cfg.pin_cs = PIN_CS;
      cfg.pin_rst = PIN_RST;
      cfg.panel_width = 170;
      cfg.panel_height = 320;
      cfg.offset_x = TFT_OFFSET_X;
      cfg.offset_y = TFT_OFFSET_Y;
      cfg.invert = TFT_INVERT;
      cfg.rgb_order = TFT_RGB_ORDER;
      cfg.readable = false;
      _panel_instance.config(cfg);
    }
    setPanel(&_panel_instance);
  }
};

LGFX tft;

uint16_t lineColor(const String& line) {
  if (line.startsWith("S")) return rgb565(0, 150, 80); // S-Bahn
  switch (line.toInt()) {
    case 1:  return rgb565(220, 30, 45);
    case 2:  return rgb565(0, 100, 190);
    case 3:  return rgb565(130, 60, 150);
    case 4:  return rgb565(240, 150, 0);
    case 5:  return rgb565(150, 85, 40);
    case 6:  return rgb565(0, 150, 160);
    case 7:  return rgb565(200, 80, 0);
    case 8:  return rgb565(110, 115, 125);
    case 9:  return rgb565(100, 60, 140);
    default: return rgb565(70, 80, 95);
  }
}

uint16_t contrastText(uint16_t background) {
  const int r = (background >> 11) & 0x1F;
  const int g = (background >> 5) & 0x3F;
  const int b = background & 0x1F;
  return (r * 3 + g * 6 + b) > 260 ? COL_BG : TFT_WHITE;
}

String foldUmlauts(String text) {
  text.replace("ä", "ae");
  text.replace("ö", "oe");
  text.replace("ü", "ue");
  text.replace("Ä", "Ae");
  text.replace("Ö", "Oe");
  text.replace("Ü", "Ue");
  text.replace("ß", "ss");
  return text;
}

String fitText(const String& text, int maxWidth) {
  if (tft.textWidth(text.c_str()) <= maxWidth) return text;

  String cut = text;
  const char* dots = "...";
  while (cut.length() > 0 && tft.textWidth((cut + dots).c_str()) > maxWidth) {
    cut.remove(cut.length() - 1);
  }
  return cut + dots;
}

} // namespace

void DisplayManager::init() {
  // ESP8266: Hintergrundbeleuchtung ist ein eigener GPIO (ON/OFF), da
  // LovyanGFX auf ESP8266 kein Light_PWM bereitstellt.
  pinMode(PIN_BL, OUTPUT);
  digitalWrite(PIN_BL, HIGH);

  tft.init();
  tft.setRotation(TFT_ROTATION); // 320 x 170 Querformat
  tft.setColorDepth(16);
  tft.fillScreen(COL_BG);
  _initialized = true;
}

void DisplayManager::showStatus(const String& title, const String& subtitle,
                                uint16_t accent) {
  if (!_initialized) return;
  if (accent == 0) accent = COL_ACCENT;

  tft.startWrite();
  tft.fillScreen(COL_BG);
  tft.fillRect(0, 0, TFT_WIDTH, 6, accent);
  tft.fillRect(0, TFT_HEIGHT - 6, TFT_WIDTH, 6, accent);

  tft.setTextDatum(lgfx::textdatum_t::middle_center);
  tft.setFont(&lgfx::fonts::FreeSansBold12pt7b);
  tft.setTextColor(COL_TEXT, COL_BG);
  tft.drawString(fitText(foldUmlauts(title), 300).c_str(), TFT_WIDTH / 2, 64);

  if (subtitle.length() > 0) {
    tft.setFont(&lgfx::fonts::FreeSans9pt7b);
    tft.setTextColor(COL_MUTED, COL_BG);
    tft.drawString(fitText(foldUmlauts(subtitle), 290).c_str(), TFT_WIDTH / 2, 96);
  }
  tft.endWrite();
}

void DisplayManager::drawHeader(bool online, bool stale) {
  tft.fillRect(0, 0, TFT_WIDTH, 26, COL_HEADER);
  tft.fillRect(0, 0, 4, 26, COL_ACCENT);

  const uint16_t statusColor =
      !online ? COL_RED : (stale ? COL_ACCENT : COL_GREEN);
  tft.fillCircle(14, 13, 4, statusColor);

  tft.setFont(&lgfx::fonts::FreeSansBold9pt7b);
  tft.setTextDatum(lgfx::textdatum_t::middle_left);
  tft.setTextColor(COL_TEXT, COL_HEADER);
  tft.drawString("ABFAHRTEN", 24, 13);

  time_t now = 0;
  time(&now);
  struct tm localTime = {};
  localtime_r(&now, &localTime);
  char clock[6];
  snprintf(clock, sizeof(clock), "%02d:%02d", localTime.tm_hour, localTime.tm_min);

  tft.setTextDatum(lgfx::textdatum_t::middle_right);
  tft.setTextColor(!online ? COL_RED : (stale ? COL_ACCENT : COL_TEXT), COL_HEADER);
  tft.drawString(clock, TFT_WIDTH - 8, 13);

  tft.drawFastHLine(0, 26, TFT_WIDTH, COL_SEP);
}

void DisplayManager::drawRow(int index, const Departure& departure, int minutes) {
  const int y = ROW_TOP + index * ROW_HEIGHT;
  const int centerY = y + ROW_HEIGHT / 2;
  const uint16_t background = (index % 2 == 0) ? COL_BG : COL_ROW_ALT;
  const uint16_t badgeColor = lineColor(departure.line);

  // Linien-Badge
  tft.fillRoundRect(4, y + 2, 42, ROW_HEIGHT - 4, 5, badgeColor);
  tft.setTextDatum(lgfx::textdatum_t::middle_center);
  tft.setFont(&lgfx::fonts::FreeSansBold9pt7b);
  tft.setTextColor(contrastText(badgeColor), badgeColor);
  String line = departure.line.substring(0, 3);
  tft.drawString(line.c_str(), 25, centerY);

  // Ziel
  tft.setTextDatum(lgfx::textdatum_t::middle_left);
  tft.setFont(&lgfx::fonts::FreeSans9pt7b);
  tft.setTextColor(COL_TEXT, background);
  String destination = fitText(foldUmlauts(departure.destination), 180);
  tft.drawString(destination.c_str(), 52, centerY);

  // Haltestellen-Kürzel
  tft.setTextColor(COL_MUTED, background);
  tft.drawString(departure.stationCode.c_str(), 238, centerY);

  // Echtzeit-Punkt
  tft.fillCircle(260, centerY, 3,
                 departure.isRealtime ? COL_GREEN : COL_SEP);

  // Minuten rechtsbündig
  String minuteText = (minutes <= 0) ? "jetzt" : String(minutes) + " min";
  tft.setTextDatum(lgfx::textdatum_t::middle_right);
  tft.setFont(&lgfx::fonts::FreeSansBold9pt7b);
  tft.setTextColor(departure.isRealtime ? COL_GREEN : COL_MUTED, background);
  tft.drawString(minuteText.c_str(), TFT_WIDTH - 6, centerY);

  tft.drawFastHLine(4, y + ROW_HEIGHT - 1, TFT_WIDTH - 8, COL_SEP);
}

void DisplayManager::renderDepartures(const std::vector<Departure>& departures,
                                      bool online, bool stale) {
  if (!_initialized) return;

  tft.startWrite();
  drawHeader(online, stale);

  time_t now = 0;
  time(&now);

  for (int i = 0; i < MAX_DEPARTURES; ++i) {
    const int rowY = ROW_TOP + i * ROW_HEIGHT;
    const uint16_t background = (i % 2 == 0) ? COL_BG : COL_ROW_ALT;
    tft.fillRect(0, rowY, TFT_WIDTH, ROW_HEIGHT, background);

    if (i >= static_cast<int>(departures.size())) continue;

    const long diffSeconds =
        static_cast<long>(departures[i].departureEpoch - now);
    if (diffSeconds < -30) continue; // in der Zwischenzeit abgefahren

    const int minutes = diffSeconds <= 0 ? 0 : static_cast<int>(diffSeconds / 60);
    drawRow(i, departures[i], minutes);
  }

  if (departures.empty()) {
    tft.fillRect(20, 74, TFT_WIDTH - 40, 60, COL_BG);

    tft.setTextDatum(lgfx::textdatum_t::middle_center);
    tft.setFont(&lgfx::fonts::FreeSansBold12pt7b);
    tft.setTextColor(stale ? COL_MUTED : COL_TEXT);
    tft.drawString(stale ? "Keine Daten" : "Keine Abfahrten", TFT_WIDTH / 2, 92);

    tft.setFont(&lgfx::fonts::FreeSans9pt7b);
    tft.setTextColor(COL_MUTED);
    tft.drawString(stale ? "Verbindung wird wiederhergestellt"
                         : "in den naechsten 90 Minuten",
                   TFT_WIDTH / 2, 120);
  }

  tft.endWrite();
}

#endif // COMPONENT_DISPLAY
