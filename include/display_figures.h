// display_figures.h
#pragma once
#include <LovyanGFX.hpp>
#include "display_manager.h" // COL_* Display-Palette (Default-Argument fgCol)

// =====================================================================
// Display Figures Module
//
// Vektorbasierte Symbole (keine Bitmaps) für das ST7789-Display.
// Die Funktionen zeichnen auf eine übergebene Zeichenfläche
// (lgfx::LGFXBase&) - so funktionieren sie auf dem Panel und später
// auf dem Zeilen-Sprite der Referenz.
//
// fgCol = Vordergrundfarbe (Default COL_WHITE), bgCol = Hintergrund-
// farbe für Aussparungen (Fenster, Räder, Loescher).
// =====================================================================

/**
 * Draw bus icon (13x14 px)
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param bgCol Hintergrundfarbe (Fenster/Räder werden ausgespart)
 * @param fgCol Vordergrundfarbe der Karosserie (Default COL_WHITE)
 */
void drawBusIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);

/**
 * Draw train icon (15x13 px)
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param bgCol Hintergrundfarbe (Fensterband/Räder werden ausgespart)
 * @param fgCol Vordergrundfarbe des Wagenkastens (Default COL_WHITE)
 */
void drawTrainIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);

/**
 * Draw settings icon - Zahnrad (15x15 px)
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param bgCol Hintergrundfarbe (Zahnrad-Bohrung)
 * @param fgCol Vordergrundfarbe (Default COL_WHITE)
 */
void drawSettingsIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);

/**
 * Draw wifi icon (15x9 px, Bogen nach oben)
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param bgCol Hintergrundfarbe (unbenutzt, Einheitlichkeit)
 * @param fgCol Vordergrundfarbe (Default COL_WHITE)
 */
void drawWifiIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);

/**
 * Draw buzzer icon - Lautsprecher mit Schallwellen (13x11 px)
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param bgCol Hintergrundfarbe (unbenutzt, Einheitlichkeit)
 * @param fgCol Vordergrundfarbe (Default COL_WHITE)
 */
void drawBuzzerIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);

/**
 * Draw easter icon (12x16 px) - surprise, surprise.
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param bgCol Hintergrundfarbe (Augen/Nase werden ausgespart)
 * @param fgCol Vordergrundfarbe (Default COL_WHITE)
 */
void drawFirmwareIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);
void drawBackArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t bgCol, uint16_t fgCol = COL_WHITE);

/**
 * Draw submenu arrow (8x10 px, gefuelltes Dreieck nach rechts)
 * - Default-Font hat kein "►"-Glyph
 *
 * @param g     Ziel-Zeichenfläche (Panel oder Sprite)
 * @param x     X-Position oben links
 * @param y     Y-Position oben links
 * @param fgCol Vordergrundfarbe
 */
void drawSubmenuArrowIcon(lgfx::LGFXBase& g, int x, int y, uint16_t fgCol);
