//
#ifndef SPOTS_H
#define SPOTS_H

// Пятна: гирлянда разбита на участки, в середине каждого разгорается пятно своего цвета, растет и снова сжимается.
// Идея - эффект Spots Fade из WLED (лицензия MIT, см. папку licenses)

void spots() {
  uint16_t now = millis();
  uint8_t size = ease8InOutQuad(triwave8(now >> 4));          // размер пятен, полный цикл - 4 секунды
  uint8_t cycle = now >> 12;                                  // в каждом цикле цвета новые
  uint8_t zone = 12 + (fxseed & 7);                           // длина участка
  uint8_t step = 510 / zone;

  uint8_t pos = 0;
  uint8_t color = fxseed + cycle * 29;
  CRGB c = vivid(color);
  for (led_t i = 0; i < KolLed; i++) {
    uint8_t wave = triwave8(pos * step / 2);                  // 0 на краях участка, максимум в середине
    uint8_t bright = qsub8(wave, 255 - size);
    leds[i] = c;
    leds[i].nscale8(qadd8(bright, bright));
    if (++pos >= zone) {
      pos = 0;
      color += 47;
      c = vivid(color);
    }
  }
} // spots()

#endif
