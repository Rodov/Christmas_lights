//
#ifndef PACIFICA_H
#define PACIFICA_H

/* Океан: четыре слоя синих и бирюзовых волн медленно накатывают друг на друга.
 *
 * Pacifica (Mark Kriegsman, Mary Corey March, FastLED, лицензия MIT, см. папку licenses).
 * Белые гребни волн убраны, палитры перенесены во флеш-память, волны сделаны ярче.
 */

const TProgmemRGBPalette16 pacifica_palette_1 FL_PROGMEM =
    { 0x000507, 0x000409, 0x00030B, 0x00030D, 0x000210, 0x000212, 0x000114, 0x000117,
      0x000019, 0x00001C, 0x000026, 0x000031, 0x00003B, 0x000046, 0x14554B, 0x28AA50 };
const TProgmemRGBPalette16 pacifica_palette_2 FL_PROGMEM =
    { 0x000507, 0x000409, 0x00030B, 0x00030D, 0x000210, 0x000212, 0x000114, 0x000117,
      0x000019, 0x00001C, 0x000026, 0x000031, 0x00003B, 0x000046, 0x0C5F52, 0x19BE5F };
const TProgmemRGBPalette16 pacifica_palette_3 FL_PROGMEM =
    { 0x000208, 0x00030E, 0x000514, 0x00061A, 0x000820, 0x000927, 0x000B2D, 0x000C33,
      0x000E39, 0x001040, 0x001450, 0x001860, 0x001C70, 0x002080, 0x1040BF, 0x2060FF };

void pacifica_layer(const TProgmemRGBPalette16 &p, uint16_t ci, uint16_t wavescale, uint8_t bri, uint16_t angle) {
  uint16_t half = (wavescale / 2) + 20;
  for (led_t i = 0; i < KolLed; i++) {
    angle += 250;
    ci += scale16(sin16(angle) + 32768, half) + half;
    leds[i] += ColorFromPalette(p, scale16(sin16(ci) + 32768, 240), bri);
  }
}

void pacifica() {
  uint16_t ms = millis();
  uint16_t delta = ms - fx.ocean.last;
  fx.ocean.last = ms;
  if (delta > 200) delta = 200;                               // первый кадр
  uint16_t delta1 = (uint32_t)delta * beatsin16(3, 179, 269) / 256;
  uint16_t delta2 = (uint32_t)delta * beatsin16(4, 179, 269) / 256;
  fx.ocean.start[0] += delta1 * beatsin88(1011, 10, 13);
  fx.ocean.start[1] -= (delta1 + delta2) / 2 * beatsin88(777, 8, 11);
  fx.ocean.start[2] -= delta1 * beatsin88(501, 5, 7);
  fx.ocean.start[3] -= delta2 * beatsin88(257, 4, 6);

  fill_solid(leds, KolLed, CRGB(0, 6, 10));
  pacifica_layer(pacifica_palette_1, fx.ocean.start[0], beatsin16(3, 11 * 256, 14 * 256), beatsin8(10, 140, 220), 0 - beat16(301));
  pacifica_layer(pacifica_palette_2, fx.ocean.start[1], beatsin16(4,  6 * 256,  9 * 256), beatsin8(17,  80, 160), beat16(401));
  pacifica_layer(pacifica_palette_3, fx.ocean.start[2], 6 * 256, beatsin8(9, 40, 90), 0 - beat16(503));
  pacifica_layer(pacifica_palette_3, fx.ocean.start[3], 5 * 256, beatsin8(8, 40, 70), beat16(601));
} // pacifica()

#endif
