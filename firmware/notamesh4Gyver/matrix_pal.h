//
#ifndef MATRIX_PAL_H
#define MATRIX_PAL_H

// Цветные капли с короткими хвостами одна за другой бегут по гирлянде, как в "Матрице"

void matrix_pal() {
  if (random8() < 20) {                                       // новая капля
    fx.drops.color += 7;
    fx.drops.bright = 255;
  } else fx.drops.bright = scale8(fx.drops.bright, 120);      // ее хвост

  CRGB c = vivid(fx.drops.color + fxseed);
  c.nscale8(fx.drops.bright);

  if (thisdir == 1) {
    for (led_t i = 0; i < KolLed - 1; i++) leds[i] = leds[i + 1];
    leds[KolLed - 1] = c;
  } else {
    for (led_t i = KolLed - 1; i > 0; i--) leds[i] = leds[i - 1];
    leds[0] = c;
  }
} // matrix_pal()

#endif
