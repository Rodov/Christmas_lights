//
#ifndef NOISE8_PAL_H
#define NOISE8_PAL_H

/* This is adapted from a routine created by Mark Kriegsman */

// Цветные пятна непрерывно перетекают друг в друга

void noise8_pal() {
  const uint8_t scale = 30;                                   // размер пятен

  for (led_t i = 0; i < KolLed; i++)
    leds[i] = ColorFromPalette(gCurrentPalette, inoise8(i * scale, fx.noise.dist + i * scale));
  fx.noise.dist += beatsin8(10, 1, 4) * thisdir;
} // noise8_pal()

#endif
