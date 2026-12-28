//
#ifndef BLENDWAVE_H
#define BLENDWAVE_H

// Вся гирлянда плавно перетекает из цвета в цвет, граница двух переливов качается туда-сюда.
// Цвета идут по кругу радуги, поэтому между ними не бывает серого и белого

void blendwave() {
  uint16_t hue = fx.blend.hue += 40;                          // начальный цвет, в 1/256
  led_t loc = beatsin16(10, 1, KolLed - 2);                   // граница переливов
  int16_t step1 = ((int16_t)beatsin8(3, 0, 200) - 100) * 128L / loc;               // насколько меняется цвет
  int16_t step2 = ((int16_t)beatsin8(4, 0, 200) - 100) * 128L / (KolLed - loc);    // на каждом светодиоде

  for (led_t i = 0; i < KolLed; i++) {
    leds[i] = CHSV(hue >> 8, 255, 255);
    hue += (i < loc) ? step1 * 2 : step2 * 2;
  }
} // blendwave()

#endif
