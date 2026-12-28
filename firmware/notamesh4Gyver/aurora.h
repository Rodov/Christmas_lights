//
#ifndef AURORA_H
#define AURORA_H

// Северное сияние: широкие зеленые, бирюзовые и фиолетовые полосы света появляются, плывут и тают.
// Идея - эффект Aurora из WLED (лицензия MIT, см. папку licenses)

void aurora(bool start) {
  for (uint8_t n = 0; n < FX_WAVES; n++) {
    if (fx.wave[n].age == 0) {                                // новая полоса
      fx.wave[n].center = random16(KolLed) * 16;              // положение в 1/16 светодиода
      fx.wave[n].speed = (int8_t)random8(0, 17) - 8;
      fx.wave[n].width = random8(10, 20) + min(KolLed / 5, 80);
      fx.wave[n].hue = (random8() < 130) ? random8(88, 118) : random8(125, 200);
      fx.wave[n].rate = random8(1, 3);
      if (start) fx.wave[n].age = n * 40;                     // чтобы полосы не гасли все разом
    }
    fx.wave[n].center += fx.wave[n].speed;
    fx.wave[n].age = (fx.wave[n].age > 255 - fx.wave[n].rate) ? 0 : fx.wave[n].age + fx.wave[n].rate;
  }

  uint8_t env[FX_WAVES];                                      // общая яркость полосы сейчас
  uint16_t slope[FX_WAVES];                                   // как быстро она слабеет к краям
  for (uint8_t n = 0; n < FX_WAVES; n++) {
    env[n] = quadwave8(fx.wave[n].age);
    slope[n] = 65280U / fx.wave[n].width;
  }

  for (led_t i = 0; i < KolLed; i++) {
    uint16_t sum = 0, hue = 0;
    for (uint8_t n = 0; n < FX_WAVES; n++) {
      int16_t d = (int16_t)i - (fx.wave[n].center >> 4);
      if (d < 0) d = -d;
      if (d >= fx.wave[n].width) continue;
      uint8_t b = scale8(env[n], ease8InOutQuad(255 - ((d * slope[n]) >> 8))) >> 2;
      sum += b;
      hue += b * fx.wave[n].hue;                              // оттенки усредняем: зеленый с фиолетовым не дают белый
    }
    leds[i] = sum ? CRGB(CHSV(hue / sum, 255, sum > 63 ? 255 : sum << 2)) : CRGB(CRGB::Black);
  }
} // aurora()

#endif
