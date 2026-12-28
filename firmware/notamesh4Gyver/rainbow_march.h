//
#ifndef RAINBOW_MARCH_H
#define RAINBOW_MARCH_H

// Радуга бежит по гирлянде. Ширина радуги при каждом запуске новая

void rainbow_march() {
  fx.rainbow.index += 2 * thisdir;
  fill_rainbow(leds, KolLed, fx.rainbow.index, 2 + (fxseed & 7));
} // rainbow_march()

#endif
