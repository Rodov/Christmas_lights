//
#ifndef FIREWORKS_H
#define FIREWORKS_H

// Фейерверк: ракета взлетает, взрывается, цветные искры разлетаются, падают и гаснут.
// Идея - эффект Fireworks 1D из WLED (лицензия MIT, см. папку licenses)

void fireworks() {
  led_t radius = KolLed / 8 + 3;                              // размах взрыва

  fadeToBlackBy(leds, KolLed, 45);
  for (uint8_t n = 0; n < FX_ROCKETS; n++) {
    uint8_t life = fx.rocket[n].life;
    uint8_t slow = 255 - scale8(255 - life, 255 - life);      // движение с торможением
    led_t apex = fx.rocket[n].apex;                           // высота взрыва
    int16_t r;

    switch (fx.rocket[n].state) {
      case 0:                                                 // ждем
        if (random8() < 6) {
          fx.rocket[n].state = 1;
          fx.rocket[n].life = 0;
          fx.rocket[n].color = random8();
          fx.rocket[n].apex = KolLed / 4 + random16(KolLed - KolLed / 4 - radius / 2);
        }
        break;
      case 1:                                                 // взлет: оранжевый огонек
        r = ((uint32_t)apex * slow) >> 8;
        streak(life ? fx.rocket[n].last : 0, r, CRGB(255, 70, 0), fxback);
        fx.rocket[n].last = r;
        if (life > 249) { fx.rocket[n].state = 2; fx.rocket[n].life = 0; }
        else            fx.rocket[n].life += 5;
        break;
      default: {                                              // взрыв: искры в обе стороны и вниз
        int16_t center = apex - (((uint32_t)radius * scale8(life, life)) >> 9);
        for (uint8_t j = 1; j <= 8; j++) {
          if (random8() < life / 2) continue;                 // к концу искры мигают
          r = ((uint32_t)radius * j * slow) >> 11;
          CRGB c = vivid(fx.rocket[n].color + j * 6);
          c.nscale8_video(255 - life);
          dot(center + r, c, fxback);
          dot(center - r, c, fxback);
        }
        if (life > 251) fx.rocket[n].state = 0;
        else            fx.rocket[n].life += 3;
      }
    }
  }
} // fireworks()

#endif
