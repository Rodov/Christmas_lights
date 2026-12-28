//
#ifndef WIPE_H
#define WIPE_H

// Заливка: новый цвет накрывает гирлянду то с одного конца, то с другого.
// Идея - эффект Color Wipe Random из WLED и WS2812FX (лицензии MIT, см. папку licenses)

void wipe(bool start) {
  if (start) {
    fx.wipe.oldc = fxseed;
    fx.wipe.newc = fxseed + 100;
  }
  CRGB c1 = vivid(fx.wipe.oldc), c2 = vivid(fx.wipe.newc);
  for (led_t i = 0; i < KolLed; i++)
    leds[i] = ((fx.wipe.back ? KolLed - 1 - i : i) < fx.wipe.pos) ? c2 : c1;

  if (fx.wipe.pos < KolLed) {
    led_t step = 1 + KolLed / 100;
    fx.wipe.pos = (fx.wipe.pos + step < KolLed) ? fx.wipe.pos + step : KolLed;
  } else if (++fx.wipe.wait > 25) {                           // полсекунды держим цвет и выбираем следующий
    fx.wipe.oldc = fx.wipe.newc;
    fx.wipe.newc += random8(60, 196);
    fx.wipe.pos = fx.wipe.wait = 0;
    fx.wipe.back = random8() & 1;
  }
} // wipe()

#endif
