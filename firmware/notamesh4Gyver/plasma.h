//
#ifndef PLASMA_H
#define PLASMA_H

// Плазма: плавно извивающиеся цветные полосы с темными прожилками

void plasma() {
  uint8_t phase1 = beatsin8(9);                               // две волны качаются в разном ритме
  uint8_t phase2 = beatsin8(13);
  uint8_t cut = beatsin8(7, 0, 96);                           // ширина темных прожилок тоже меняется

  for (led_t k = 0; k < KolLed; k++) {
    uint8_t index = cubicwave8(k * 8 + phase1) / 2 + cos8(k * 7 + phase2) / 2;
    leds[k] = ColorFromPalette(gCurrentPalette, index, index > cut ? index - cut : 0);
  }
} // plasma()

#endif
