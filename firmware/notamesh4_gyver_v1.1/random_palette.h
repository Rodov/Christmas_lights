#ifndef RANDOM_PALETTE_H
#define RANDOM_PALETTE_H

/* Случайные палитры: программа сама придумывает цвета. Два вида, поровну:
 *    разноцветная - три заметно разных цвета;
 *    в одном тоне - близкие оттенки одного цвета, ярче и темнее.
 *
 * Цвета всегда насыщенные, белого нет. Последний цвет равен первому, поэтому на стыке нет резкой границы.
 * По make_palettes.h из notamesh2 (Andrew Tuline). Как часто они появляются - настройка RANDOM_PALETTE.
 */
void random_palette() {
  uint8_t hue = random8();
  CHSV c1, c2, c3;

  if (random8() & 1) {                                        // разноцветная
    c1 = CHSV(hue, 255, random8(160, 255));
    hue += random8(48, 112);
    c2 = CHSV(hue, 255, random8(128, 255));
    hue += random8(48, 112);
    c3 = CHSV(hue, 255, random8(128, 255));
  } else {                                                    // в одном тоне
    c1 = CHSV(hue, 255, 255);
    c2 = CHSV(hue + random8(6, 20), 255, random8(120, 170));
    c3 = CHSV(hue - random8(6, 20), 255, random8(150, 255));
  }
  gTargetPalette = CRGBPalette16(c1, c2, c3, c1);
} // random_palette()


// Включить палитру: готовую с номером gCurrentPaletteNumber или случайную
void set_palette() {
  #if RANDOM_PALETTE > 0
    if (random8(100) < RANDOM_PALETTE) {
      random_palette();
      #if LOG_ON == 1
        Serial.println(F("New Palette: random"));
      #endif
      return;
    }
  #endif
  gTargetPalette = gGradientPalettes[gCurrentPaletteNumber];
  #if LOG_ON == 1
    Serial.print(F("New Palette: "));  Serial.println(gCurrentPaletteNumber);
  #endif
} // set_palette()

#endif
