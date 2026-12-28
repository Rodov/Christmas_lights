//
#ifndef BALLS_H
#define BALLS_H

// Мячики: цветные мячи подпрыгивают, с каждым ударом все ниже, а потом их подбрасывают снова.
// Идея - эффект Bouncing Balls из WLED и WS2812FX (лицензии MIT, см. папку licenses)

void balls() {
  fadeToBlackBy(leds, KolLed, 90);
  for (uint8_t n = 0; n < FX_BALLS; n++) {
    int16_t h = fx.ball[n].h, v = fx.ball[n].v;               // высота 0..32000 и скорость
    int16_t last = ((uint32_t)h * (KolLed - 1)) / 32000;
    if (h == 0 && v < 120) {                                  // мяч остановился: подбрасываем
      v = random16(500, 800);
      fx.ball[n].color += random8(40, 100) + n * 43;
    }
    v -= 10;                                                  // притяжение
    h += v;
    if (h <= 0) {                                             // удар о землю
      h = 0;
      v = ((int32_t)v * -(200 + n * 6)) >> 8;                 // у каждого мяча своя упругость
    }
    fx.ball[n].h = h;
    fx.ball[n].v = v;
    int16_t pos = ((uint32_t)h * (KolLed - 1)) / 32000;
    CRGB c = vivid(fx.ball[n].color);
    streak(last, pos, c, fxback);
    dot(pos + 1, c, fxback);
  }
} // balls()

#endif
