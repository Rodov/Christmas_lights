//
#ifndef RIPPLE_H
#define RIPPLE_H

// Круги на воде: в случайном месте падает капля, от нее в обе стороны расходятся затухающие волны.
// Идея - эффект Ripple из WLED (лицензия MIT, см. папку licenses)

void ripple() {
  led_t radius = KolLed / 6 + 4;                              // как далеко расходятся круги

  fadeToBlackBy(leds, KolLed, 30);
  for (uint8_t n = 0; n < FX_RIPPLES; n++) {
    uint8_t age = fx.ripple[n].age;
    if (age == 0) {                                           // свободно: ждем новую каплю
      if (random8() >= 6) continue;
      fx.ripple[n].center = random16(KolLed);
      fx.ripple[n].color = random8();
    }
    CRGB c = vivid(fx.ripple[n].color);
    c.nscale8_video(255 - age);
    int16_t r = ((uint32_t)radius * age) >> 8;
    dot((int16_t)fx.ripple[n].center + r, c, false);
    dot((int16_t)fx.ripple[n].center - r, c, false);
    fx.ripple[n].age = (age > 251) ? 0 : age + 4;
  }
} // ripple()

#endif
