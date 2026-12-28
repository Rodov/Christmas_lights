//
#ifndef JUGGLE_PAL_H
#define JUGGLE_PAL_H

/* This is adapted from a routine created by Mark Kriegsman */

// Несколько цветных огоньков с хвостами качаются от края до края, каждый в своем ритме

void juggle_pal(bool start) {
  fadeToBlackBy(leds, KolLed, 24);
  for (uint8_t i = 0; i < FX_DOTS; i++) {
    led_t pos = beatsin16(9 + 2 * i, 0, KolLed - 1);
    if (start) fx.juggle.last[i] = pos;
    streak(fx.juggle.last[i], pos, vivid(fxseed + i * (256 / FX_DOTS)), false);
    fx.juggle.last[i] = pos;
  }
} // juggle_pal()

#endif
