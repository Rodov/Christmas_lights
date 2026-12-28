//
#ifndef TWINKLE_H
#define TWINKLE_H

/* Мерцание: каждый огонек медленно разгорается и гаснет в своем ритме и своим цветом.
 *
 * TwinkleFOX (Mark Kriegsman, FastLED, лицензия MIT, см. папку licenses):
 * https://gist.github.com/kriegsman/756ea6dcae8e30845b5a
 */

#define TWINKLE_SPEED    4                                    // скорость 0..8
#define TWINKLE_DENSITY  5                                    // сколько огоньков горит сразу 0..8

void twinkle() {
  uint16_t rnd = 11337;                                       // у каждого огонька свои, но постоянные "случайные" числа
  uint32_t clock32 = millis();

  for (led_t i = 0; i < KolLed; i++) {
    rnd = rnd * 2053 + 1384;
    uint16_t offset = rnd;
    rnd = rnd * 2053 + 1384;
    uint8_t speed = ((((rnd & 0xFF) >> 4) + (rnd & 0x0F)) & 0x0F) + 0x08;   // от 1 до 2,9 раза
    uint8_t salt = rnd >> 8;

    uint16_t ticks = (uint32_t)(((clock32 * speed) >> 3) + offset) >> (8 - TWINKLE_SPEED);
    uint8_t fast = ticks;                                     // внутри одной вспышки
    uint16_t slow = (ticks >> 8) + salt;                      // номер вспышки
    slow += sin8(slow);
    slow = slow * 2053 + 1384;
    uint8_t slow8 = (slow & 0xFF) + (slow >> 8);

    CRGB c = CRGB::Black;
    if (((slow8 & 0x0E) / 2) < TWINKLE_DENSITY) {
      uint8_t bright = (fast < 86) ? fast * 3 : 255 - ((fast - 86) + (fast - 86) / 2);
      c = ColorFromPalette(gCurrentPalette, slow8 - salt, bright, NOBLEND);
      if (fast >= 128) {                                      // гаснет, краснея, как лампочка накаливания
        uint8_t cooling = (fast - 128) >> 4;
        c.g = qsub8(c.g, cooling);
        c.b = qsub8(c.b, cooling * 2);
      }
    }
    leds[i] = c;
  }
} // twinkle()

#endif
