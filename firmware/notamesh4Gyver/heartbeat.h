//
#ifndef HEARTBEAT_H
#define HEARTBEAT_H

// Сердцебиение: вся гирлянда вспыхивает двойным ударом "тук-тук" и гаснет, с каждым ударом цвет новый.
// Идея - эффект Heartbeat из WLED (лицензия MIT, см. папку licenses)

void heartbeat() {
  uint16_t t = (uint16_t)millis() - fx.heart.last;            // время от начала удара
  if (t >= 1300) {
    fx.heart.last = millis();
    fx.heart.color += random8(30, 90);
    t = 0;
  }
  uint8_t v;
  if (t < 60)        v = 60 + t * 3;                          // первый удар
  else if (t < 280)  v = 240 - (t - 60) * 3 / 4;
  else if (t < 340)  v = 75 + (t - 280) * 3;                  // второй, сильнее
  else               v = 255 - (t - 340) / 5;
  v = scale8(v, v);
  if (v < 12) v = 12;
  fill_palette(leds, KolLed, fx.heart.color, 1, gCurrentPalette, v, LINEARBLEND);
} // heartbeat()

#endif
