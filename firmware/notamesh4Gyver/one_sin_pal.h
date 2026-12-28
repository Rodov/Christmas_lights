//
#ifndef ONE_SIN_PAL_H
#define ONE_SIN_PAL_H

// Широкие полосы с переливом внутри и темными промежутками плывут по гирлянде

void one_sin_pal() {
  uint8_t freq = 4 + (fxseed & 3);                            // ширина полос

  fx.sin1.start += 2;
  fx.sin1.phase += thisdir;

  for (led_t k = 0; k < KolLed; k++) {
    if (cubicwave8(k * freq + fx.sin1.phase) > 128) leds[k] = ColorFromPalette(gCurrentPalette, fx.sin1.start + k * 3);
    else                                            leds[k] = CRGB::Black;
  }
} // one_sin_pal()

#endif
