//  Сам код скетча, описание и настройки в файле notamesh4Gyver.ino
//  октябрь 2020
//  Бикин Дмитрий
//  d.bikin@bk.ru
//  Обсуждение проекта https://mysku.ru/blog/aliexpress/68990.html
//  Проект делается на чистом энтузиазме и в свободное время
//  Яндекс кошелек     410011655180757

/*------------------------------------------------------------------------------------------
--------------------------------------- Начало переменным ---------------------------------
------------------------------------------------------------------------------------------*/
#define SetOff(x)     {if (x<100) x=x+100;}                 //Установить флаг OFF
#define SetOn(x)      {if (x>=100) x=x-100;}                //Установить флаг ON
#define TestOff(x)    (x>=100)                              //Проверка флага OFF
#define GetOff(x)     ((x<100)?x:x-100)                     //Вернуть значение без флага

#define NOTAMESH_VERSION 103                                  // Just a continuation of seirlight and previously aalight.

#include "FastLED.h"                                          // https://github.com/FastLED/FastLED

#if   SAVE_EEPROM > 0
  #include "EEPROM.h"                                           // This is included with base install
#endif

#if   IR_ON == 1
  #include "IRremote.h"                                         // 
#endif

#if   KEY_GYVER_ON > 0
  #include "GyverButton.h"                                      // библиотека GyverButton
  #if BTN1_LOW ==0
    GButton btn1_gyver(BTN1_PIN, HIGH_PULL);
  #else
    GButton btn1_gyver(BTN1_PIN, LOW_PULL );
  #endif
  #if   KEY_GYVER_ON > 1
    #if BTN2_LOW ==0
      GButton btn2_gyver(BTN2_PIN, HIGH_PULL);
    #else
      GButton btn2_gyver(BTN2_PIN, LOW_PULL );
    #endif
    #if   KEY_GYVER_ON > 2
      #if BTN3_LOW ==0
        GButton btn3_gyver(BTN3_PIN, HIGH_PULL);
      #else
        GButton btn3_gyver(BTN3_PIN, LOW_PULL );
      #endif
      #if   KEY_GYVER_ON > 3
        #if BTN4_LOW ==0
          GButton btn4_gyver(BTN4_PIN, HIGH_PULL);
        #else
          GButton btn4_gyver(BTN4_PIN, LOW_PULL );
        #endif
      #endif
    #endif
  #endif
  
#endif

#if   LED_ON > 0
  uint8_t Led1_flesh=0x0;                                         //Управление мигания светодиодом 1
  #if   LED_ON > 1
    uint8_t Led2_flesh=0;                                         //Управление мигания светодиодом 2
  #endif
#endif


#if   TM1637_ON == 1
  #include "GyverTM1637.h"                                      // библиотека GyverTM1637
  GyverTM1637 disp_TM1637(TM1637_CLK, TM1637_DIO);
  
#endif


#if FASTLED_VERSION < 3001000
#error "Requires FastLED 3.1 or later; check github for latest code."
#endif

#if KEY_ADC_ON == 1                                                 //Для аналоговых кнопок
  int key_input = 0;                                            //Последнее нажатие кнопки
  int key_input_new;                                            //только что пришедьшее нажатие кнопки
  bool key_bounce = 0;                                          //для антидребезга
  uint32_t key_time;                                            //время последнего нажатия
#endif

#if IR_ON == 1
  int RECV_PIN = PIN_IR;
  IRrecv irrecv(RECV_PIN);
  decode_results results;
#endif

#if ( IR_ON == 1 || KEY_ADC_ON == 1 || KEY_GYVER_ON > 0 )
  uint8_t  IR_New_Mode=0;                                        //Выбор эффекта
  uint32_t IR_Time_Mode=0;                                       //время последнего нажатия
#endif

// Fixed definitions cannot change on the fly.
#if IR_ON == 1
  #define IR_MAX_LEDS MAX_LEDS 
#endif




// Номер светодиода: на короткой гирлянде хватает одного байта, так быстрее и меньше памяти
#if MAX_LEDS < 255
  typedef uint8_t  led_t;
#else
  typedef uint16_t led_t;
#endif

led_t NUM_LEDS;                                               // Сколько светодиодов в гирлянде (можно менять с пульта)
led_t KolLed;                                                 // На скольких светодиодах сейчас рисует эффект

uint8_t max_bright = 255;                                     // Overall brightness definition. It can be changed on the fly.
bool    power_on = true;                                      // Гирлянда включена

CRGB leds[MAX_LEDS];                                          // Initialize our LED array. We'll be using less in operation.

CRGBPalette16 gCurrentPalette;                                // Use palettes instead of direct CHSV or CRGB assignments
CRGBPalette16 gTargetPalette;                                 // Also support smooth palette transitioning
CRGB solid = CRGB::Black;                                     // Цвет закраски

extern const TProgmemRGBGradientPalette_bytes gGradientPalettes[]; // These are for the fixed palettes in gradient_palettes.h
extern const uint8_t gGradientPaletteCount;                   // Total number of fixed palettes to display.
uint8_t  gCurrentPaletteNumber = 0;                           // Current palette number from the 'playlist' of color palettes
uint32_t demo_time = 0;                                       // время запуска текущего эффекта

  // EEPROM location definitions.
  #define STARTMODE 0                                           // Расположение в EEPROM номера режима с которого будет старт (байт)
  #define STRANDLEN 1                                           // Расположение в EEPROM длинны гирлянды (2 байта)
  #define STRANDEL  3                                           // Расположение в EEPROM задержки (байт)
  #define EXTFLAG   4                                           // Расположение в EEPROM расширенных флагов
  #define ISINIT    5                                           // Расположение в EEPROM байта корректности записи

  #define INITVAL   0x56                                        // Это значение проверяем в бите корректности EEPROM
  #define INITMODE  0                                           // с этого режима будет старт, по умолчанию 0 (старт с - с черного цвета)
  #define INITLEN   MAX_LEDS                                    // Размер гирлянды при старте
  #define INITDEL   0                                           // размер задержки при старте в миллисекундах
  
uint16_t meshdelay;                                             // Timer for the notamesh. Works with INITDEL.

#define maxMode 24                                              // Сколько всего эффектов (номера от 0 до maxMode-1)

uint8_t ledMode = 0;                                            // номер текущего эффекта
bool    mode_start = true;                                      // эффект только что выбран, его надо запустить
#if CHANGE_ON != 0
  bool     change_run = false;                                  // идет плавная смена эффектов
  uint32_t change_time;                                         // когда она началась
  uint8_t  change_spark;                                        // чем украшена граница нового эффекта
#endif

uint8_t demorun = DEMO_MODE;                                    // Режим смены эффектов, см. DEMO_MODE. Больше 100 - автосмена остановлена

uint8_t Protocol = 0;                                         // Temporary variables to save latest IR input
uint32_t Command = 0;

  //Структура хранения расширенных настроек 
  #pragma pack(push,1)
  typedef union {
            struct {    
            bool RedGreen:  1;  //Очередность  Цветов  RGB
            bool Glitter: 1;    //Флаг включения блеска
            bool Background: 1; //Флаг включения заполнения фона
            bool Candle:  1;    //Флаг включения свечей
            bool DemoRand:  1;  //Флаг случайный перебор эффектов
            bool rezerv0:  1;   //Зарезервировано
            bool rezerv1:  1;   //Зарезервировано
            bool rezerv2:  1;   //Зарезервировано
            };
            unsigned char Byte;
  } ExtendedFlags;
  #pragma pack(pop)

  ExtendedFlags ExtFlag;                                      //Флаги расширенных настроек

  #define     glitter             ExtFlag.Glitter
  #define     background          ExtFlag.Background
  #define     candle              ExtFlag.Candle
    

uint8_t  palchg = 3;                                          // Управление палитрой  3 - менять палитру автоматически иначе нет
uint16_t thisdelay = 0;                                       // Задержка между кадрами эффекта, мс
int8_t   thisdir = 1;                                         // Направление движения эффекта. принимает значение -1 или 1.

#ifdef MY_MODE
  const PROGMEM uint8_t my_mode[] = { MY_MODE };              // массив выбранных эффектов
  const uint8_t my_mode_count = sizeof( my_mode );            // количество выбранных эффектов
#else
  const uint8_t my_mode_count = 0;
#endif

// Порядок показа эффектов
#define HIST_COUNT 8                                          // сколько прошлых эффектов помнить (для команды "предыдущий")
uint8_t mode_pos = 0;                                         // место текущего эффекта в списке
uint8_t mode_shown[((my_mode_count > maxMode ? my_mode_count : maxMode) + 7) / 8];  // какие эффекты уже показаны (по биту на эффект)
uint8_t mode_hist[HIST_COUNT];                                // прошлые эффекты
uint8_t mode_hist_count = 0;

void strobe_mode(uint8_t mode, bool mc);
void start_mode(uint8_t mode);
void next_mode(bool forward);
void next_palette();
void set_power(bool on);
void bootme();
void meshwait();
void getirl();
void demo_check();

// Display functions -----------------------------------------------------------------------

#include "gradient_palettes.h"

// Support functions
#include "addings.h"

// Общая память эффектов
#include "fxmem.h"

// Эффекты, которые были в прошивке
#include "rainbow_march.h"
#include "two_sin.h"
#include "plasma.h"
#include "colorwave.h"
#include "juggle_pal.h"
#include "running_fire.h"
#include "blendwave.h"
#include "fire.h"
#include "one_sin_pal.h"
#include "matrix_pal.h"
#include "candles.h"
#include "noise8_pal.h"

// Эффекты из других проектов
#include "twinkle.h"
#include "meteor.h"
#include "tetris.h"
#include "fireworks.h"
#include "pacifica.h"
#include "ripple.h"
#include "balls.h"
#include "dissolve.h"
#include "aurora.h"
#include "wipe.h"
#include "heartbeat.h"
#include "spots.h"

#include "getirl.h"

// Варианты для COOP_COLOR_WHAT. Без этих чисел препроцессор считает все варианты равными 0 и всегда выбирает RG
#define RB  1
#define RG  2
#define GB  3

/*------------------------------------------------------------------------------------------
--------------------------------------- Start of code --------------------------------------
------------------------------------------------------------------------------------------*/
void setup() {

#if KEY_ADC_ON == 1
  pinMode(PIN_KEY, INPUT);                                                        //Для аналоговых кнопок
#endif

#if   LED_ON > 0
  pinMode(LED1_PIN, OUTPUT);                                                      //пин первого светодиода
  #if   LED_ON > 1
    pinMode(LED2_PIN, OUTPUT);                                                    //пин второго светодиода
    #endif
  LED1_On;                                                                        //Включим светодиод
#endif


#if   TM1637_ON == 1
 disp_TM1637.clear();
 disp_TM1637.brightness(TM1637_BRIGHT);                                          // яркость, 0 - 7 (минимум - максимум)
  
#endif


#if LOG_ON == 1
  Serial.begin(SERIAL_BAUDRATE);                                                  // Setup serial baud rate

  Serial.println(F(" ")); Serial.println(F("---SETTING UP---"));


#endif
  delay(1000);                                                                    // Slow startup so we can re-upload in the case of errors.

  #if IR_ON == 1
    irrecv.enableIRIn();                                                          // Start the receiver
  #endif  
  
  #if SAVE_EEPROM >0
  
    #if !defined(__AVR__)
      EEPROM.begin(ISINIT+1);
    #endif
    ledMode = EEPROM.read(STARTMODE);                           // Расположение в EEPROM номера режима с которого будет старт (байт) 
    NUM_LEDS = EEPROM.read(STRANDLEN);                          // Расположение в EEPROM длинны гирлянды (2 байта)
    #if MAX_LEDS < 255
      if (EEPROM.read(STRANDLEN+1))                             //Почемуто светодиодов болше чем размер переменной
        NUM_LEDS = MAX_LEDS;                                    // Need to ensure NUM_LEDS < MAX_LEDS elsewhere.
    #else                                                                              
      NUM_LEDS += (uint16_t)EEPROM.read(STRANDLEN+1)<<8;        // Need to ensure NUM_LEDS < MAX_LEDS elsewhere.
    #endif
    meshdelay = EEPROM.read(STRANDEL);                          // Расположение в EEPROM задержки (байт)

    #if SAVE_EEPROM == 1
      ExtFlag.Byte = EEPROM.read(EXTFLAG);                      // Прочитаем расширенные настройки
    #else
      if (COLOR_ORDER == RGB)       ExtFlag.RedGreen  = 1;
      else                          ExtFlag.RedGreen  = 0;
      ExtFlag.Glitter     = GLITER_ON;                        //Флаг включения блеска
      ExtFlag.Background  = BACKGR_ON;                        //Флаг включения заполнения фона
      ExtFlag.Candle      = CANDLE_ON;                        //Флаг включения свечей
    #endif  

    if (  (EEPROM.read(ISINIT) != INITVAL) ||                   // проверка правильности в EEPROM байта корректности записи
          (NUM_LEDS > MAX_LEDS )  ||
          (ledMode >= maxMode) )
    {                                                           // Не корректен
      EEPROM.write(STARTMODE, INITMODE);                        // сохраним в EEPROM номера режима с которого будет старт (байт)
      #if MAX_LEDS < 255
        EEPROM.write(STRANDLEN, INITLEN);                       // сохраним в EEPROM длинны гирлянды (2 байта)
      #else
        EEPROM.write(STRANDLEN,   (uint16_t)(INITLEN) & 0x00ff); 
        EEPROM.write(STRANDLEN+1, (uint16_t)(INITLEN) >> 8);     
      #endif
      EEPROM.write(STRANDEL, INITDEL);                          // сохраним в EPROM задержку (байт) 

      if (COLOR_ORDER == RGB)       ExtFlag.RedGreen  = 1;
      else                          ExtFlag.RedGreen  = 0;
      ExtFlag.Glitter     = GLITER_ON;                        //Флаг включения блеска
      ExtFlag.Background  = BACKGR_ON;                        //Флаг включения заполнения фона
      ExtFlag.Candle      = CANDLE_ON;                        //Флаг включения свечей
      EEPROM.write(EXTFLAG, ExtFlag.Byte);                    // сохраним в EPROM расширенные настройки 

      EEPROM.write(ISINIT, INITVAL);                            // сохраним в EEPROM байта корректности записи
      #if !defined(__AVR__)
         EEPROM.commit();
      #endif

      ledMode = INITMODE;
      NUM_LEDS = INITLEN;
      meshdelay = INITDEL;
    }
 #else
    if (COLOR_ORDER == RGB)       ExtFlag.RedGreen  = 1;
    else                          ExtFlag.RedGreen  = 0;
    ExtFlag.Glitter     = GLITER_ON;                        //Флаг включения блеска
    ExtFlag.Background  = BACKGR_ON;                        //Флаг включения заполнения фона
    ExtFlag.Candle      = CANDLE_ON;                        //Флаг включения свечей

    ledMode = INITMODE;
    NUM_LEDS = MAX_LEDS;
    meshdelay = INITDEL;
 #endif
  
 if (NUM_LEDS < (TOP_LENGTH+1) ) NUM_LEDS=(TOP_LENGTH+1);                                 //Проверка

  FastLED.setBrightness(max_bright);                                                 // Set the generic maximum brightness value.

  #if SAVE_EEPROM == 0                                                            // Очередность цветов известна заранее
    #if LED_CK
      FastLED.addLeds<CHIPSET, LED_DT, LED_CK, COLOR_ORDER>(leds, MAX_LEDS);
    #else
      FastLED.addLeds<CHIPSET, LED_DT, COLOR_ORDER>(leds, MAX_LEDS);              //Для светодиодов WS2812B
    #endif
  #else                                                                           // Очередность цветов хранится в EEPROM
  if (ExtFlag.RedGreen) 
    #if LED_CK
      FastLED.addLeds<CHIPSET, LED_DT, LED_CK, RGB>(leds, MAX_LEDS);
    #else 
      FastLED.addLeds<CHIPSET, LED_DT, RGB >(leds, MAX_LEDS);                   //Для светодиодов WS2812B
    #endif
  else
    #if LED_CK
      FastLED.addLeds<CHIPSET, LED_DT, LED_CK, GRB>(leds, MAX_LEDS);
    #else 
      FastLED.addLeds<CHIPSET, LED_DT, GRB >(leds, MAX_LEDS);                   //Для светодиодов WS2812B
    #endif
  #endif

  
  set_max_power_in_volts_and_milliamps(POWER_V, POWER_I);                         //Настройка блока питания

  #if LOG_ON == 1
    Serial.print(F("Initial delay: ")); Serial.print(meshdelay*100); Serial.println(F("ms delay."));
    Serial.print(F("Initial strand length: ")); Serial.print(NUM_LEDS); Serial.println(F(" LEDs"));
    Serial.println(F("EXTEND Setup"));
    if (ExtFlag.RedGreen)   Serial.println(F("RGB LEDS"));      else  Serial.println(F("GRB LEDS"));
    if (ExtFlag.Glitter)    Serial.println(F("Glitter On"));    else  Serial.println(F("Glitter Off"));
    if (ExtFlag.Background) Serial.println(F("Background On")); else  Serial.println(F("Background Off"));
    if (ExtFlag.Candle)     Serial.println(F("Candle On"));     else  Serial.println(F("Candle Off"));
  #endif
  
    //Генератор случайных чисел
  uint16_t g=0;
  for (uint8_t x = 0; x < 8; x++) g = g*4 + (analogRead(2) & 3);
  #if defined(ESP32)
      g = g  ^ (uint16_t)esp_random();
  #elif defined(ESP8266)
      g = g  ^ (uint16_t)ESP8266_DREG(0x20E44);
  #endif
  randomSeed(g);
  random16_set_seed(g);                                                        // Awesome randomizer of awesomeness
  #if LOG_ON == 1
    Serial.print(F("Initial Random: ")); Serial.println(g); 
  #endif
  
  gCurrentPaletteNumber = random8(gGradientPaletteCount);                      // Первая палитра
  gTargetPalette = gGradientPalettes[gCurrentPaletteNumber];

  #if SAVE_EEPROM == 0                                                         // Первый эффект
    if (demorun == 2 || demorun == 4) mode_pos = random8(list_count());        // случайный, иначе первый по списку
    start_mode(list_mode(mode_pos));
  #else
    start_mode(ledMode);                                                       // сохраненный в EEPROM
  #endif
  #if (CHANGE_ON != 0) && (BLACKSTART == 0)
    change_run = false;                                                        // Сразу вся гирлянда, без появления из черного
  #endif

  #if LOG_ON == 1
    if (DEMO_MODE) { Serial.print(F("DEMO MODE "));Serial.println(DEMO_MODE);}
    #if defined(ESP32)
      uint64_t chipid = ESP.getEfuseMac(); //The chip ID is essentially its MAC address(length: 6 bytes).
      Serial.printf("ESP32 Chip ID = %04X", (uint16_t)(chipid >> 32)); //print High 2 bytes
      Serial.printf("%08X\n", (uint32_t)chipid); //print Low 4bytes.
    #endif
    Serial.println(F("---SETUP COMPLETE---"));
  #endif  
  
    LED1_Off;                                         //Выключим светодиод

} // setup()



//------------------MAIN LOOP---------------------------------------------------------------
void loop() {

  #if ( IR_ON == 1 || KEY_ADC_ON == 1 || KEY_GYVER_ON > 0 )
    getirl();                                                                   // Обработка команд с пульта и аналоговых кнопок
  #endif
  
  demo_check();                                                                 // Работа если включен демонстрационный режим
  
  EVERY_N_MILLISECONDS(50) {                                                  // Плавный переход от одной палитры в другую
     nblendPaletteTowardPalette(gCurrentPalette, gTargetPalette, PALETTE_SPEED);

     #if   LED_ON > 0                                                         //Управление мигания светодиодом 1
        if (Led1_flesh>0){                                                      //Управление светодиодами
          Led1_flesh--;
          if (  Led1_flesh >= 128) {
            if (  Led1_flesh & 8)     LED1_On;
            else                      LED1_Off;
            if ( Led1_flesh == 128) Led1_flesh = 0;
          }
          else if (  Led1_flesh >=64) { 
             if (  Led1_flesh & 4)     LED1_On;
              else                     LED1_Off;
              if ( Led1_flesh == 64) Led1_flesh = 0;
          }
          else {
              if (  Led1_flesh & 2)     LED1_On;
              else                      LED1_Off;
          }
      }
      #if   LED_ON > 1                                                        //Управление мигания светодиодом 2
          if (Led2_flesh>0){                                                    //Управление светодиодами
            Led2_flesh--;
            if (  Led2_flesh >= 128) {
              if (  Led2_flesh & 8)     LED2_On;
              else                      LED2_Off;
              if ( Led2_flesh == 128) Led2_flesh = 0;
            }
            else if (  Led2_flesh >=64) { 
                if (  Led2_flesh & 4)     LED2_On;
                else                      LED2_Off;
                if ( Led2_flesh == 64) Led2_flesh = 0;
            }
            else {
                if (  Led2_flesh & 2)     LED2_On;
                else                      LED2_Off;
            }
          }
      #endif
    #endif
  }

  #if PALETTE_TIME>0
    EVERY_N_SECONDS(PALETTE_TIME) {                                            // Смена палитры
      if (palchg == 3) next_palette();
    }
  #endif
  
  #if DIRECT_TIME > 0
    EVERY_N_SECONDS(DIRECT_TIME) {                                            // Меняем направление
      thisdir = thisdir*-1;  
    }
  #endif
  
  EVERY_N_MILLIS_I(thistimer, thisdelay) {                                    // Sets the original delay time.
    thistimer.setPeriod(thisdelay);                                           // This is how you update the delay value on the fly.
    show_mode();                                                              // Нарисовать следующий кадр эффекта
  }

  #if TOP_LENGTH >0
    top();                                                                    // Обработка конца гирлянды
  #endif
  if(glitter && ledMode < 200) addglitter(10);                               // If the glitter flag is set, let's add some.
  #if CANDLE_KOL >0
    if(candle)  addcandle();                                                 
  #endif
   
  if(background) addbackground();                                             // Включить заполнение черного цвета фоном
  #if WHITE_OFF == 1
    if (ledMode < 200) remove_white();                                        // Не допускать белого цвета
  #endif

  BtnHandler();                                                               //Обработчик нажатий кнопок

  #if ( IR_ON == 1 || KEY_ADC_ON == 1 || (KEY_GYVER_ON > 0) )
    if ( (IR_Time_Mode > 0) &&                                                //Идет отчет времени
         ((millis() - IR_Time_Mode) >= 2000 )  ) {                            //И прошло больше 2 секунд
            IR_Time_Mode=0;
            if (IR_New_Mode < maxMode) SetMode(IR_New_Mode);
            IR_New_Mode=0;
         }
  #endif

  #if IR_ON == 1
    while (!irrecv.isIdle());                                                   // if not idle, wait till complete
  
      if (irrecv.decode(&results)) {  
          /* respond to button */
  
          if (!Protocol) {
            Protocol = 1;                                        // update the values to the newest valid input

            #if IR_REPEAT == 1
              if ( results.value != 0xffffffff)                    //Если не повтор то вставить новую команду
                Command = results.value;
              else Protocol=2;
            #else
                Command = results.value;
            #endif
          }
          irrecv.resume(); // Set up IR to receive next value.
      }
  #endif
  
  #if defined(ESP32)
    delay(10); 
  #endif   

  //поворот цвета
#if COOP_COLOR_START >0                   //Поворот цвета гирлянд включен 
  #if MAX_LEDS < 255  
    uint8_t zz;
  #else
    uint16_t zz;
  #endif
  uint8_t zzz;
  for (zz = COOP_COLOR_START-1; zz < COOP_COLOR_END; zz++) {
    #if COOP_COLOR_WHAT == RG
      zzz = leds[zz].r; leds[zz].r = leds[zz].g; leds[zz].g = zzz;
    #elif COOP_COLOR_WHAT == GB
      zzz = leds[zz].g; leds[zz].g = leds[zz].b; leds[zz].b = zzz;
    #else
      zzz = leds[zz].r; leds[zz].r = leds[zz].b; leds[zz].b = zzz;
    #endif      
  }
#endif

  FastLED.show();                                                             // Power managed display of LED's.

  //поворот цвета
#if COOP_COLOR_START >0                   //Поворот цвета гирлянд включен 
  for (zz = COOP_COLOR_START-1; zz < COOP_COLOR_END; zz++) {
    #if COOP_COLOR_WHAT == RG
      zzz = leds[zz].r; leds[zz].r = leds[zz].g; leds[zz].g = zzz;
    #elif COOP_COLOR_WHAT == GB
      zzz = leds[zz].g; leds[zz].g = leds[zz].b; leds[zz].b = zzz;
    #else
      zzz = leds[zz].r; leds[zz].r = leds[zz].b; leds[zz].b = zzz;
    #endif      
  }
#endif
  
} // loop()



//-------------------OTHER ROUTINES----------------------------------------------------------

// Нарисовать следующий кадр. Новый эффект постепенно вытесняет старый: он работает на первых KolLed светодиодах,
// граница бежит к концу гирлянды, а то, что осталось от старого эффекта, гаснет
void show_mode() {
  led_t len = NUM_LEDS - TOP_LENGTH;

  #if CHANGE_ON != 0
    if (ledMode >= 200) change_run = false;                 // настройка гирлянды и сплошной цвет - без плавной смены
    if (change_run) {
      uint32_t done = (millis() - change_time) * len / (CHANGE_TIME * 1000UL);
      if (mode_start) KolLed = 0;
      if (done < 10) done = 10;
      if (done >= len) { done = len; change_run = false; }
      if (done > KolLed) {                                  // новому эффекту достаются чистые светодиоды
        fill_solid(leds + KolLed, done - KolLed, CRGB::Black);
        KolLed = done;
      }
      fadeToBlackBy(leds + KolLed, len - KolLed, 5);
      strobe_mode(ledMode, mode_start);
      mode_start = false;
      if (change_run) sparkler(change_spark);
      return;
    }
  #endif

  KolLed = len;
  if (mode_start) fill_solid(leds, len, CRGB::Black);
  strobe_mode(ledMode, mode_start);
  mode_start = false;
} // show_mode()


void strobe_mode(uint8_t mode, bool mc){                   // mc stands for 'Mode Change', where mc = 0 is strobe the routine, while mc = 1 is change the routine

  if (mc) {
      memset(&fx, 0, sizeof(fx));                          // Чистая память для нового эффекта
      fxseed = random8();
      fxback = random8() & 1;
      thisdelay = 20;                                      // Столько мс между кадрами, если эффект не задал другое

      #if   TM1637_ON == 1
        disp_TM1637.clear();
        disp_TM1637.displayInt(mode);
      #endif

      #if LOG_ON == 1
        Serial.print(F("Mode: ")); 
        Serial.println(mode);
      #endif
  }

  if (KolLed < 10 && mode < 200) return;                   // Слишком короткая гирлянда

  switch (mode) {
    case  0: if (mc) thisdelay = 10; rainbow_march(); break;       // Радуга
    case  1: twinkle(); break;                                     // Мерцание
    case  2: two_sin(); break;                                     // Встречные волны
    case  3: meteor(); break;                                      // Метеорит
    case  4: if (mc) thisdelay = 10; plasma(); break;              // Плазма
    case  5: tetris(); break;                                      // Тетрис
    case  6: if (mc) thisdelay = 10; colorwaves(); break;          // Цветные волны
    case  7: fireworks(); break;                                   // Фейерверк
    case  8: if (mc) thisdelay = 10; juggle_pal(mc); break;          // Жонглер
    case  9: pacifica(); break;                                    // Океан
    case 10: running_fire(); break;                                // Бегущие огни 80-90 годов
    case 11: ripple(); break;                                      // Круги на воде
    case 12: if (mc) thisdelay = 10; blendwave(); break;           // Переливы
    case 13: if (mc) thisdelay = 15; balls(); break;               // Мячики
    case 14: if (mc) thisdelay = 15; fire(); break;                // Огонь
    case 15: dissolve(); break;                                    // Растворение
    case 16: if (mc) thisdelay = 30; one_sin_pal(); break;         // Бегущие полосы
    case 17: aurora(mc); break;                                    // Северное сияние
    case 18: matrix_pal(); break;                                  // Матрица
    case 19: wipe(mc); break;                                      // Заливка
    case 20: candles(); break;                                     // Свечи
    case 21: if (mc) thisdelay = 10; heartbeat(); break;           // Сердцебиение
    case 22: if (mc) thisdelay = 10; noise8_pal(); break;          // Цветной шум
    case 23: spots(); break;                                       // Пятна

    case 200: fill_solid(leds, MAX_LEDS, CRGB::Black); fill_solid(leds,NUM_LEDS,CRGB(255,255,255)); break;   //Зажечь гирлянду длиной NUM_LEDS (регулировка длины гирлянды)
    case 201: fill_solid(leds, MAX_LEDS, CRGB::Black); fill_solid(leds,meshdelay,CRGB(255,255,255)); break;  //Зажечь гирлянду длиной meshdelay
    case 220: fill_solid(leds, MAX_LEDS, CRGB::Black); fill_solid(leds,NUM_LEDS,CRGB(255,255,255));leds[0]=CRGB::Red; break;     //Настройка: первый светодиод красный
    case 221: fill_solid(leds, MAX_LEDS, CRGB::Black); fill_solid(leds,NUM_LEDS,CRGB(255,255,255));leds[0]=CRGB::Green; break;   //Настройка: первый светодиод зеленый
    case 255: fill_solid(leds, NUM_LEDS-TOP_LENGTH,  solid);break;     //Установить цвет
    default : ledMode = 0; break;                          //нет такого режима принудительно ставим нулевой
  } // switch mode

} // strobe_mode()


// Включить эффект с этим номером
void start_mode(uint8_t mode) {
  ledMode = mode;
  mode_start = true;
  demo_time = millis();                                    // время до автосмены отсчитывается заново
  if (palchg == 3) next_palette();                         // у нового эффекта - новая палитра, сразу
  gCurrentPalette = gTargetPalette;

  #if CHANGE_ON != 0
    change_run = true;
    change_time = millis();
    #if CHANGE_SPARK == 4
      change_spark = random8(3) + 1;
    #else
      change_spark = CHANGE_SPARK;
    #endif
  #endif
  #if CANDLE_KOL >0
    PolCandle = random8(CANDLE_KOL);
  #endif
} // start_mode()


// Случайная палитра, но не та, что сейчас
void next_palette() {
  if (gGradientPaletteCount > 1) {
    uint8_t n = random8(gGradientPaletteCount - 1);
    if (n >= gCurrentPaletteNumber) n++;
    gCurrentPaletteNumber = n;
  }
  gTargetPalette = gGradientPalettes[gCurrentPaletteNumber];
  #if LOG_ON == 1
    Serial.print(F("New Palette: "));  Serial.println(gCurrentPaletteNumber);
  #endif
} // next_palette()


// Включить или выключить гирлянду. Эффект при этом не теряется
void set_power(bool on) {
  power_on = on;
  FastLED.setBrightness(on ? max_bright : 0);
  #if LOG_ON == 1
    Serial.println(on ? F("Start") : F("Stop"));
  #endif
} // set_power()


// Список эффектов: все подряд или выбранные в MY_MODE (для DEMO_MODE 3 и 4)
bool my_list() {
  uint8_t d = GetOff(demorun);
  return my_mode_count > 0 && (d == 3 || d == 4);
}

uint8_t list_count() {
  return my_list() ? my_mode_count : maxMode;
}

uint8_t list_mode(uint8_t pos) {
  #ifdef MY_MODE
    if (my_list()) return pgm_read_byte(my_mode + pos);
  #endif
  return pos;
}


// Следующий (или предыдущий) эффект. Работает и для кнопки, и для автосмены:
//   DEMO_MODE 0, 1, 3 - по порядку списка
//   DEMO_MODE 2, 4    - случайно, но без повторов, пока не будут показаны все эффекты
void next_mode(bool forward) {
  uint8_t d = GetOff(demorun);
  uint8_t count = list_count();
  if (mode_pos >= count) mode_pos = 0;

  if (d != 2 && d != 4) {                                  // по порядку
    if (forward) mode_pos = (mode_pos + 1 < count) ? mode_pos + 1 : 0;
    else         mode_pos = (mode_pos > 0) ? mode_pos - 1 : count - 1;
  }
  else if (!forward && mode_hist_count > 0) {              // случайно, назад: тот, что был до этого
    mode_pos = mode_hist[--mode_hist_count];
  }
  else {                                                   // случайно, вперед
    if (forward) {
      if (mode_hist_count == HIST_COUNT) memmove(mode_hist, mode_hist + 1, --mode_hist_count);
      mode_hist[mode_hist_count++] = mode_pos;
    }
    bitSet(mode_shown[mode_pos >> 3], mode_pos & 7);
    uint8_t left = 0;                                      // сколько еще не показано
    for (uint8_t i = 0; i < count; i++)
      if (!bitRead(mode_shown[i >> 3], i & 7)) left++;
    if (left == 0) {                                       // показаны все, начинаем новый круг
      memset(mode_shown, 0, sizeof(mode_shown));
      bitSet(mode_shown[mode_pos >> 3], mode_pos & 7);
      left = count - 1;
    }
    if (left > 0) {
      uint8_t n = random8(left);
      for (uint8_t i = 0; i < count; i++)
        if (!bitRead(mode_shown[i >> 3], i & 7) && n-- == 0) { mode_pos = i; break; }
    }
  }
  if (mode_pos >= count) mode_pos = 0;
  start_mode(list_mode(mode_pos));
} // next_mode()


// Автоматическая смена эффектов
void demo_check(){
  if (!power_on) demo_time = millis();                     // пока гирлянда выключена, время не идет
  if (demorun > 0 && demorun < 100 && (millis() - demo_time) >= (DEMO_TIME*1000UL)) next_mode(true);
} // demo_check()
