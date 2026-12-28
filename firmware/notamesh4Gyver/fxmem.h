//
#ifndef FXMEM_H
#define FXMEM_H

/* Общая память эффектов.
 *
 * Одновременно работает только один эффект, поэтому память у всех одна (union), а не своя у каждого:
 * на Arduino Nano всего 2 кБ, из них 600 байт занимают сами светодиоды.
 * При запуске эффекта память обнуляется, а fxseed и fxback получают новые случайные значения.
 */

#define FX_DOTS     5                                         // Жонглер: сколько огоньков
#define FX_BALLS    6                                         // Мячики: сколько мячей
#define FX_ROCKETS  3                                         // Фейерверк: сколько ракет одновременно
#define FX_RIPPLES  6                                         // Круги на воде: сколько кругов одновременно
#define FX_WAVES    6                                         // Северное сияние: сколько полос света
#define FX_BRICKS   12                                        // Тетрис: сколько кубиков до верха

union {
  struct { uint8_t index; }                                                   rainbow;  // радуга
  struct { uint16_t hue; }                                                    blend;    // переливы
  struct { uint8_t color, bright; }                                           drops;    // матрица
  struct { led_t last[FX_DOTS]; }                                             juggle;   // жонглер
  struct { int16_t phase1, phase2; uint8_t hue1, hue2; }                      sin2;     // встречные волны
  struct { int16_t phase; uint8_t start; }                                    sin1;     // бегущие полосы
  struct { uint16_t dist; }                                                   noise;    // цветной шум
  struct { uint16_t time, last, hue; }                                        cwave;    // цветные волны
  struct { uint16_t start[4]; uint16_t last; }                                ocean;    // океан
  struct { uint16_t pos; uint8_t color; }                                     meteor;   // метеорит
  struct { int16_t h, v; uint8_t color; }                                     ball[FX_BALLS];
  struct { led_t apex, last; uint8_t state, life, color; }                    rocket[FX_ROCKETS];
  struct { led_t center; uint8_t age, color; }                                ripple[FX_RIPPLES];
  struct { int16_t center; int8_t speed; uint8_t width, hue, age, rate; }     wave[FX_WAVES];
  struct { led_t drop; uint8_t count, fade; uint8_t color[FX_BRICKS]; }       tetris;
  struct { led_t pos; uint8_t oldc, newc, wait; bool back; }                  wipe;
  struct { uint16_t left; uint8_t color; }                                    dissolve;
  struct { uint16_t last; uint8_t color; }                                    heart;
} fx;

uint8_t fxseed = 0;                                           // случайное число, своё у каждого запуска эффекта
bool    fxback = false;                                       // случайное направление, своё у каждого запуска эффекта

// Яркий цвет из текущей палитры. В палитрах есть темные места: точку такого цвета на гирлянде не видно,
// поэтому яркость поднимаем до максимума, а вместо черного берем цвет радуги.
CRGB vivid(uint8_t index) {
  CRGB c = ColorFromPalette(gCurrentPalette, index);
  if (c.r < 16 && c.g < 16 && c.b < 16) return CHSV(index, 255, 255);
  c.maximizeBrightness();
  return c;
}

// Поставить точку, если она попадает на работающую часть гирлянды. back - отсчет с другого конца
void dot(int16_t pos, const CRGB &c, bool back) {
  if (pos < 0 || pos >= (int16_t)KolLed) return;
  leds[back ? KolLed - 1 - pos : pos] = c;
}

// То же для быстрых точек: закрасить весь путь от прошлого места до нового, чтобы след был без разрывов
void streak(int16_t from, int16_t to, const CRGB &c, bool back) {
  int8_t step = (to > from) ? 1 : -1;
  while (from != to) { from += step; dot(from, c, back); }
  dot(to, c, back);
}

#endif
