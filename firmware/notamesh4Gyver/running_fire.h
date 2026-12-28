//
#ifndef RUNNING_FIRE_H
#define RUNNING_FIRE_H

/* Бегущие огни, как в гирляндах 80-90 годов: лампочки стоят на месте, у каждой свой цвет,
 * а загораются они по очереди - по программе. Программы задаются в PROG_RUN_FIRE (файл настроек)
 * и сменяют друг друга каждые 8 секунд.
 */

const PROGMEM uint8_t prog_run_fire[] = { PROG_RUN_FIRE };    // массив программ

#define RUN_BYTE(n)  pgm_read_byte(prog_run_fire + (n))

void running_fire() {
  uint16_t now = millis() >> 7;                               // шаг программы - 128 мс
  uint16_t index = 0;                                         // где начинается нужная программа
  uint8_t count = 0;

  while (index < sizeof(prog_run_fire)) {                     // сколько всего программ
    count++;
    index += RUN_BYTE(index) + 2;
  }
  index = 0;
  for (uint8_t n = (uint8_t)((now >> 6) + fxseed) % count; n > 0; n--) index += RUN_BYTE(index) + 2;

  uint8_t steps = RUN_BYTE(index);                            // сколько шагов в программе
  uint8_t bulbs = RUN_BYTE(index + 1);                        // сколько лампочек в программе
  uint8_t step = now % steps;
  if (thisdir == -1) step = steps - 1 - step;
  uint8_t on = RUN_BYTE(index + 2 + step);                    // какие лампочки горят на этом шаге

  CRGB color[8];
  for (uint8_t n = 0; n < bulbs; n++) color[n] = vivid(fxseed + n * (256 / bulbs));

  fadeToBlackBy(leds, KolLed, 40);                            // погасшая лампочка остывает не сразу
  uint8_t n = 0;
  for (led_t i = 0; i < KolLed; i++) {
    if (on & (1 << n)) leds[i] = color[n];
    if (++n >= bulbs) n = 0;
  }
} // running_fire()

#endif
