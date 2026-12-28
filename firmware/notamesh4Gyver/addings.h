//
#ifndef ADDINGS_H
#define ADDINGS_H
    
#if CANDLE_KOL >0
    ////////////////////////////////////////////////////////////// Свечи
    DEFINE_GRADIENT_PALETTE( candle_Pal ) {   //теплый огонек, без белого
      0,   255,  0,  0,   //red
     90,   255, 90,  0,   //orange
    180,   255,170,  0,   //yellow
    255,   255, 60,  0 }; //orange
    
    uint8_t PolCandle=1;    //Положение свечи
    
    void addcandle() 
    {
      uint16_t poz=PolCandle;
      CRGBPalette16 myPal = candle_Pal;
    
      if (NUM_LEDS > CANDLE_KOL)
      {
        uint16_t kol=NUM_LEDS /CANDLE_KOL;      //Количество свечей
        
        for ( uint16_t x = 0; x<kol; x++) 
        {
          if (poz < NUM_LEDS)
            leds[ poz ] = ColorFromPalette( myPal, random8(255));
          poz +=CANDLE_KOL;
        }
      }
    }
#endif

///////////////////////////////////////////////////////////////// Черный фон
void addbackground() 
{
   for (led_t i = 0; i < NUM_LEDS ; i++ ) 
    if (  (leds[i].r < 5) &&
          (leds[i].g < 5) &&
          (leds[i].b < 5) ) {
          
        #if     BACKGR_ON == 3 
          leds[i].r +=5;  //CRGB(5,5,5);
        #elif   BACKGR_ON == 2
          leds[i].g +=5;  //CRGB(5,5,5);
        #elif   BACKGR_ON >0 
          leds[i].b +=5;  //CRGB(5,5,5);
        #endif
   }
}

////////////////////////////////////////////////////////////////// Искры
// Искра ложится поверх эффекта. Обычно ее закрашивает следующий кадр или она гаснет вместе с хвостами.
// Но есть эффекты, которые строят новый кадр из прошлого: в них искра бежала бы дальше, поджигала "Огонь"
// или оставляла дырку. Поэтому запоминаем, что было под искрой, и перед новым кадром возвращаем
#define SPARK_MAX 6                                           // сколько искр помнить, больше за один кадр не бывает
struct { led_t pos; CRGB was; } spark[SPARK_MAX];
uint8_t spark_count = 0;

void add_spark(led_t pos, const CRGB &c) {
  if (spark_count >= SPARK_MAX) return;
  spark[spark_count].pos = pos;
  spark[spark_count].was = leds[pos];
  spark_count++;
  leds[pos] = c;
}

void clear_sparks() {
  bool back = (ledMode == 14 || ledMode == 15 || ledMode == 18 || ledMode == 20);   // Огонь, Растворение, Матрица, Свечи
  while (spark_count > 0) {
    spark_count--;
    if (back) leds[spark[spark_count].pos] = spark[spark_count].was;
  }
}

////////////////////////////////////////////////////////////////// Блеск: редкие белые искры по всей гирлянде
void addglitter( fract8 chanceOfGlitter) 
{
  if( random8() < chanceOfGlitter) {
    #if TOP_GLITER_ON == 0
      add_spark(random16(NUM_LEDS - TOP_LENGTH), CRGB::White);      //вершина не блестит
    #else
      add_spark(random16(NUM_LEDS), CRGB::White);
    #endif
  }
}

////////////////////////////////////////////////////////////////// Убрать белый цвет
// В любом цвете есть белая часть - то, что поровну в красном, зеленом и синем. Почти всю ее убираем:
// чистые цвета не меняются, бледные становятся насыщенными. Чисто белая точка - это искра, пусть догорает
void remove_white()
{
  for (led_t i = 0; i < KolLed ; i++ ) {
    uint8_t w = min(leds[i].r, min(leds[i].g, leds[i].b));
    if (w > 5 && (leds[i].r != w || leds[i].g != w || leds[i].b != w)) {
      w -= w / 8;
      leds[i] -= CRGB(w, w, w);
    }
  }
}

////////////////////////////////////////////////////////////////// Граница нового эффекта при плавной смене
void sparkler(uint8_t n)
// 0 - нет эффектов
// 1 - Бенгальский огонь
// 2 - 1 яркий светодиод
// 3 - метеорит
{
  if (KolLed < 10 || KolLed >= NUM_LEDS) return;
  switch (n) {
    case 1 :  for ( uint8_t x = 0; x<3; x++) add_spark(KolLed-random8(6), CRGB::White); break;               //Бенгальский
    case 2 :  add_spark(KolLed-1, CRGB::White); break;                                                       //1 яркий
    case 3 :  add_spark(KolLed, CRGB::White); add_spark(KolLed-1, CRGB::Red); add_spark(KolLed-2, CRGB::Violet); break; //Метеорит
  }
}

#if TOP_LENGTH >0
    ////////////////////////////////////////////////////////////// Обработка конца гирлянды    
  #if TOP_SET_COLOR > 0          
    static  uint8_t top_index_pal = 0;              //Переменная для перебора палитры
  #endif
   
void top() {
  #if TOP_SET_COLOR == 0          
    CRGB top_color = TOP_COLOR;   //0 - цвет брать из TOP_COLOR
  #elif TOP_SET_COLOR == 1        //1 - Цвет брать из палитры заданной в TOP_PALETTE, 

    CRGBPalette16 gTop_Palette = gGradientPalettes[(TOP_PALETTE<gGradientPaletteCount)?TOP_PALETTE:gGradientPaletteCount-1];
    CRGB top_color = ColorFromPalette(gTop_Palette, top_index_pal, 255, currentBlending);   
  #else                           //2 - Цвет брать из общей палитры гирлянды 
    CRGB top_color = ColorFromPalette(gCurrentPalette, top_index_pal, 255, currentBlending);
  #endif  
    
  #if TOP_EFFECT == 0
    fill_solid(&leds[NUM_LEDS-TOP_LENGTH],TOP_LENGTH,TOP_COLOR);
  #else
      #if MAX_LEDS < 255  
      static  uint8_t x;
      #else
      static  uint16_t x;
      #endif

      fadeToBlackBy(&leds[NUM_LEDS-TOP_LENGTH], TOP_LENGTH, TOP_FADING);                  //Затухание к черному
      EVERY_N_MILLIS_I(toptimer, TOP_DELAY) {                                    // Sets the original delay time.
        #if TOP_EFFECT == 1
          #if TOP_LENGTH < 255  
            leds[NUM_LEDS-TOP_LENGTH+random8(0,TOP_LENGTH)] = top_color;
          #else
            leds[NUM_LEDS-TOP_LENGTH+random16(0,TOP_LENGTH)] = top_color;
          #endif 
        #elif TOP_EFFECT == 2
          if ( (x<=NUM_LEDS-TOP_LENGTH) || (x>=NUM_LEDS) ) x=NUM_LEDS-1;
          else                                             x--;
          leds[x] = top_color;
        #else
          if ( (x<NUM_LEDS-TOP_LENGTH) || (x>=NUM_LEDS-1) ) x=NUM_LEDS-TOP_LENGTH;
          else                                             x++;
          leds[x] = top_color;
        #endif        
        #if TOP_SET_COLOR > 0          
          top_index_pal ++;   //на следующий отенок палитры
        #endif
      }
  #endif
  } // top()
#endif

////////////////////////////////////////////////////////////////// Обработчик нажатий кнопки
void BtnHandler()
{
  #if BUTTON_ON == 1
    button.tick();                                            // Должна постоянно опрашиваться
    if (button.isSingle()) {                                  // Один клик
      Protocol = 1; Command = BTN_1;
      #if LED_ON > 0
        LED1_FleshH(1);                                       // мигнуть светодиодом 1
      #endif
      #if LOG_ON == 1
        Serial.println(F("Click"));
      #endif
    }
    if (button.isDouble()) {                                  // Два клика
      Protocol = 1; Command = BTN_2;
      #if LED_ON > 0
        LED1_FleshH(2);                                       // мигнуть 2 раза светодиодом 1
      #endif
      #if LOG_ON == 1
        Serial.println(F("2 Clicks"));
      #endif
    }
  #endif
}

#endif
