//
#ifndef TWO_SIN_H
#define TWO_SIN_H

// Две цветные волны бегут навстречу друг другу и проходят насквозь.
// На пересечении светит та волна, которая ярче: если цвета складывать, получается белый.

void two_sin() {
  uint8_t freq = 8 + (fxseed & 3);                            // ширина волн

  fx.sin2.phase1 += thisdir;
  fx.sin2.phase2 -= 2 * thisdir;
  fx.sin2.hue1++;                                             // цвета волн медленно меняются
  fx.sin2.hue2--;

  for (led_t k = 0; k < KolLed; k++) {
    uint8_t a = qsub8(cubicwave8(k * freq + fx.sin2.phase1), 96);
    uint8_t b = qsub8(cubicwave8(k * freq + 128 + fx.sin2.phase2), 96);
    if (a >= b) leds[k] = ColorFromPalette(gCurrentPalette, fx.sin2.hue1 + fxseed, qadd8(a, a / 2));
    else        leds[k] = ColorFromPalette(gCurrentPalette, fx.sin2.hue2 + fxseed + 128, qadd8(b, b / 2));
  }
} // two_sin()

#endif
