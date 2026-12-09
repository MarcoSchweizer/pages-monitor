#include <Arduino.h>
#include <SPI.h>
#include <TFT_eSPI.h>

// ---------------------------------------------------------------------
// Display-Test (TFT_eSPI): 1,9" ST7789 170x320 am ESP8266 NodeMCU.
// Durchläuft zyklisch Farben, Formen und Text, um Orientation/Offset
// und Farbreihenfolge des Panels isoliert zu prüfen (kein Netz/API/HW).
// ---------------------------------------------------------------------

TFT_eSPI tft = TFT_eSPI();

namespace {

// Positionen auf Basis der tatsächlichen (rotierten) Panelgröße.
const int P_W = 320; // nach setRotation(1): 320 Breite, 170 Höhe
const int P_H = 170;

void testColors() {
  tft.fillScreen(TFT_BLACK);
  const int w = P_W / 6;
  const uint16_t cols[] = {TFT_RED, TFT_GREEN, TFT_BLUE,
                           TFT_YELLOW, TFT_CYAN, TFT_MAGENTA};
  for (int i = 0; i < 6; ++i) {
    tft.fillRect(i * w, 0, w, P_H, cols[i]);
  }
  Serial.println("Test: 6 Farbbalken gezeichnet");
}

void testShapes() {
  tft.fillScreen(TFT_BLACK);
  const int cx = P_W / 2, cy = P_H / 2;

  // Rahmen und Rasterlinien
  tft.drawRect(4, 4, P_W - 8, P_H - 8, TFT_WHITE);
  tft.drawFastHLine(0, cy, P_W, TFT_GREEN);
  tft.drawFastVLine(cx, 0, P_H, TFT_RED);

  // Gefüllte Formen in die Quadranten
  tft.fillCircle(50, cy / 2, 22, TFT_CYAN);
  tft.fillTriangle(P_W - 8, cy / 2, P_W - 42, cy / 2 - 34,
                   P_W - 42, cy / 2 + 34, TFT_MAGENTA);
  tft.fillRoundRect(cx - 40, cy + 40, 80, 40, 10, TFT_YELLOW);

  Serial.println("Test: Formen + Raster gezeichnet");
}

void testText() {
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE, TFT_BLACK);

  tft.setTextSize(2);
  tft.setCursor(10, 10);
  tft.println("170x320");

  tft.setTextColor(TFT_GREEN, TFT_BLACK);
  tft.setTextSize(1);
  tft.println("ST7789 Display Test");

  tft.setTextColor(TFT_YELLOW, TFT_BLACK);
  tft.println("Rot/Gruen/Blau = OK");

  Serial.println("Test: Text gezeichnet");
}

} // namespace

void setup() {
  Serial.begin(115200);
  delay(100);
  Serial.println("\ncatch-it Display-Test (TFT_eSPI) startet...");

  tft.init();
  tft.setRotation(1);
  tft.fillScreen(TFT_BLACK);

  Serial.printf("Panel %dx%d\n", tft.width(), tft.height());
}

void loop() {
  testColors();
  delay(2500);
  testShapes();
  delay(2500);
  testText();
  delay(2500);
}
