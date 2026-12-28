//
#ifndef FIRE_H
#define FIRE_H

/* Огонь: языки пламени поднимаются, остывают и гаснут.
 *
 * По эффекту Fire2012 (Mark Kriegsman, FastLED). Чтобы не занимать память под отдельный массив,
 * температура каждой точки хранится прямо в ее цвете: 0..63 - красный, 64..127 - от красного к желтому.
 * До белого пламя не доходит.
 */

#if TOP_POSITION == 1                                         // где низ елки (откуда растет пламя)
  #define FIRE_LED(i)  (KolLed - 1 - (i))
#elif TOP_POSITION == 2
  #define FIRE_LED(i)  (i)
#else
  #define FIRE_LED(i)  (fxback ? KolLed - 1 - (i) : (i))
#endif

uint8_t fire_get(led_t i) {
  const CRGB &c = leds[FIRE_LED(i)];
  return (c.r == 255) ? 64 + (c.g >> 2) : (c.r >> 2);
}

void fire_set(led_t i, uint8_t heat) {
  leds[FIRE_LED(i)] = (heat < 64) ? CRGB(heat << 2, 0, 0) : CRGB(255, (heat - 64) << 2, 0);
}

void fire() {
  uint8_t cooling = 270 / KolLed + 2;

  for (led_t i = 0; i < KolLed; i++)                          // 1. все понемногу остывает
    fire_set(i, qsub8(fire_get(i), random8(cooling)));
  for (led_t i = KolLed - 1; i >= 2; i--)                     // 2. жар поднимается вверх и рассеивается
    fire_set(i, (fire_get(i - 1) + fire_get(i - 2) * 2) / 3);
  if (random8() < 130) {                                      // 3. внизу вспыхивают новые искры
    uint8_t y = random8(7);
    uint8_t heat = fire_get(y) + random8(80, 127);
    fire_set(y, heat > 127 ? 127 : heat);
  }
} // fire()

#endif
