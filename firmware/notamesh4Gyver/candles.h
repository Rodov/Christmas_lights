//
#ifndef CANDLES_H
#define CANDLES_H

// Свечи: каждый огонек теплый и живой - то притухает и краснеет, то снова разгорается

void candles() {
  for (led_t i = 0; i < KolLed; i++) {
    uint8_t v = leds[i].r;                                    // яркость огонька хранится в его красном цвете
    if (random8() < 10) v = scale8(v, random8(90, 220));      // порыв ветра
    else                v = qadd8(v, 1 + v / 32);             // пламя разгорается
    if (v < 50) v = 50;
    leds[i] = CRGB(v, scale8(scale8(v, v), 120), 0);
  }
} // candles()

#endif
