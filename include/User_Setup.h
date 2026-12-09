// TFT_eSPI User_Setup.h – catch-it
// 1,9" ST7789 170x320 am ESP8266 NodeMCU v1.0 (HW-SPI)
// Liegt im Lib-Ordner TFT_eSPI/ (siehe build_lib loader); Referenz in include/.

#define ST7789_DRIVER
#define TFT_WIDTH  170
#define TFT_HEIGHT 320

// ESP8266 feste HW-SPI-Pins: SCK=14(D5), MOSI=13(D7)
#define TFT_MOSI 13
#define TFT_SCLK 14
#define TFT_CS   15
#define TFT_DC   12
#define TFT_RST  -1
#define TFT_BL   16

// Gut fuer Dupont-Verdrahtung
#define SPI_FREQUENCY 8000000

// Optional: damit fillScreen 16-bit nutzt
#define LOAD_GLCD
#define LOAD_FONT2
#define LOAD_FONT4
