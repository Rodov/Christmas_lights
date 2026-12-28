//
#ifndef TETRIS_H
#define TETRIS_H

// Тетрис: цветные кубики падают и складываются, пока не заполнят всю гирлянду.
// Идея - эффект Tetrix из WLED (лицензия MIT, см. папку licenses)

void tetris() {
  led_t len = NUM_LEDS - TOP_LENGTH;
  led_t size = len / FX_BRICKS;                               // размер кубика
  if (size == 0) size = 1;
  uint8_t gap = (size > 4) ? 1 : 0;                           // темная щель между кубиками

  if (fx.tetris.count >= FX_BRICKS) {                         // все заполнено: плавно гасим и начинаем сначала
    fadeToBlackBy(leds, KolLed, 10);
    if (++fx.tetris.fade > 100) fx.tetris.count = fx.tetris.fade = 0;
    return;
  }

  led_t bottom = fx.tetris.count * size;                      // куда падает кубик
  if (fx.tetris.drop == 0) {                                  // новый кубик
    uint8_t prev = fx.tetris.count ? fx.tetris.color[fx.tetris.count - 1] : random8();
    fx.tetris.color[fx.tetris.count] = prev + random8(50, 120);
    fx.tetris.drop = len - bottom;                            // сколько осталось лететь
  }
  led_t speed = 1 + len / 70;
  fx.tetris.drop = (fx.tetris.drop > speed) ? fx.tetris.drop - speed : 0;

  fill_solid(leds, KolLed, CRGB::Black);
  for (uint8_t n = 0; n <= fx.tetris.count; n++) {
    CRGB c = vivid(fx.tetris.color[n]);
    int16_t start = n * size + (n == fx.tetris.count ? fx.tetris.drop : 0);
    for (led_t i = gap; i < size; i++) dot(start + i, c, fxback);
  }
  if (fx.tetris.drop == 0) fx.tetris.count++;                 // долетел
} // tetris()

#endif
