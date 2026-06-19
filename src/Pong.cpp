
#include <Arduino.h>

#include "interface/FeatherShieldPinouts.h"
#include "interface/Joystick.h"
#include "interface/Menu.h"
#include "interface/Splashscreen.h"
#include "network/Network.h"
#include "game/Game.h"

#include <WString.h>
#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

using namespace std;

// OLED FeatherWing buttons map to different pins depending on board:
#if defined(ESP8266)
  #define BUTTON_A  0
  #define BUTTON_B 16
  #define BUTTON_C  2
#elif defined(ESP32) && \
    !defined(ARDUINO_ADAFRUIT_FEATHER_ESP32S2) && \
    !defined(ARDUINO_ADAFRUIT_FEATHER_ESP32S3) && \
    !defined(ARDUINO_ADAFRUIT_FEATHER_ESP32S3_NOPSRAM)
  #define BUTTON_A 15
  #define BUTTON_B 32
  #define BUTTON_C 14
#elif defined(ARDUINO_STM32_FEATHER)
  #define BUTTON_A PA15
  #define BUTTON_B PC7
  #define BUTTON_C PC5
#elif defined(TEENSYDUINO)
  #define BUTTON_A  4
  #define BUTTON_B  3
  #define BUTTON_C  8
#elif defined(ARDUINO_NRF52832_FEATHER)
  #define BUTTON_A 31
  #define BUTTON_B 30
  #define BUTTON_C 27
#else // 32u4, M0, M4, nrf52840, esp32-s2, esp32-s3 and 328p
  #define BUTTON_A  9
  #define BUTTON_B  6
  #define BUTTON_C  5
#endif

hw_timer_t *timer = nullptr;
bool countTime = false;
unsigned long long timerCounter = 0;

Adafruit_SH1107 display = Adafruit_SH1107(64, 128, &Wire);
Menu menu(display, "Accueil");
Network network(display);
Game partie(display, false, true);
String *soloText = new String("Infini");
int bestSoloTime;
bool sologame;

void IRAM_ATTR timerIsr()
{
  if (countTime)
    timerCounter++;
}

void solo() {
  partie.reset();
  countTime = true;
  sologame = true;
}

void pairFct() {
  network.state = MAIN_MENU;
}

void setup() {
  sologame = false;
  initJoystick();
  Serial.begin(115200);

  Serial.println("128x64 OLED FeatherWing test");
  delay(250); // wait for the OLED to power up
  display.begin(0x3C, true); // Address 0x3C default

  Serial.println("OLED begun");

  // Display Pong logo splashscreen
  display.setRotation(1);
  display.clearDisplay();
  display.drawXBitmap(0, 0, Splashscreen_bits, Splashscreen_width, Splashscreen_height, SH110X_WHITE);
  display.display();
  delay(2500);

  // Clear the buffer.
  display.clearDisplay();
  display.display();

  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0,0);
  display.cp437();

  menu.addOption(soloText, solo);
  menu.addOption("R\x82seau", pairFct);

  if (timer == nullptr) {
    timer = timerBegin(0, 80, true); // timer freq = 1MHz (80MHz/80)
    timerAttachInterrupt(timer, &timerIsr, true);
    timerAlarmWrite(timer, 1000000, true); // 1 000 000 ticks ~1 sec
    timerAlarmEnable(timer);
  }
}

void loop() {
  if (network.state != OFF)
    network.networkLoop();
  else if (sologame){
    partie.show(true);
    display.display();
    partie.move();
    partie.calculateLostBall(true);
    if (partie.getLostBallCount() > 0) {
      sologame = false;
      countTime = false;
    }
    delay(1);
  }
  else {
    if (!countTime && timerCounter != 0) {
      if (timerCounter > bestSoloTime)
        bestSoloTime = timerCounter;
      *soloText = "Infini (" + String(bestSoloTime/60) + ":" + (bestSoloTime % 60) + ")";
      partie.reset();
    }
    menu.show();
  }
}
