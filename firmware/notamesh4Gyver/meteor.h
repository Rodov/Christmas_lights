//
#ifndef METEOR_H
#define METEOR_H

// Метеорит: яркая голова пролетает гирлянду, хвост гаснет неровно, рассыпаясь на искры.
// Идея - эффект Meteor из WLED и WS2812FX (лицензии MIT, см. папку licenses)

void meteor() {
  led_t size = 2 + KolLed / 50;                               // длина головы
  uint16_t pos = fx.meteor.pos >> 4;                          // положение хранится в 1/16 светодиода

  for (led_t i = 0; i < KolLed; i++)
    if (random8() < 60) leds[i].nscale8(random8(150, 220));   // хвост гаснет случайными кусочками

  if (fx.meteor.pos == 0) fx.meteor.color += random8(40, 100);
  CRGB c = vivid(fx.meteor.color + fxseed);
  for (led_t i = 0; i < size; i++) dot((int16_t)pos - i, c, fxback);

  fx.meteor.pos += 8 + KolLed / 7;                            // вся гирлянда - примерно за 2 секунды
  if (pos > KolLed + KolLed / 6) fx.meteor.pos = 0;           // улетел - ждем немного и пускаем следующий
} // meteor()

#endif
