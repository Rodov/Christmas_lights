//
#ifndef DISSOLVE_H
#define DISSOLVE_H

// Растворение: один цвет гирлянды точка за точкой превращается в другой.
// Идея - эффект Dissolve из WLED (лицензия MIT, см. папку licenses)

void dissolve() {
  if (fx.dissolve.left == 0) {
    fx.dissolve.left = KolLed * 4;                            // после 4 проходов старого цвета почти не остается
    fx.dissolve.color += random8(60, 196);
  }
  for (uint8_t n = 0; n < 1 + KolLed / 64 && fx.dissolve.left; n++) {
    leds[random16(KolLed)] = vivid(fx.dissolve.color + random8(24));
    fx.dissolve.left--;
  }
} // dissolve()

#endif
