
#ifndef MENU_H
#define MENU_H

#include <WString.h>
#include <map>
#include <vector>

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "Joystick.h"

using namespace std;

#define ULCORNER String("\xD5") // "╒"
#define URCORNER String("\xB8") // "╕"
#define DLCORNER String("\xD4") // "╘"
#define DRCORNER String("\xBE") // "╛"
#define HORBORDER String("\xCD") // "═"
#define VERBORDER String("\xB3") // "│"

class Menu
{
private:
  String title;

  std::map<String, void (*)()> options;
  vector<String> keys;
  int selected = -1;

  int delayTime = 0;
  bool pressed = false;

public:
  Menu(String title = "");

  void addOption(const String &displayName, void (*fct)());
  void call(const String &displayName);
  void call();

  void handleInput();
  void show(Adafruit_SH1107 &display);
};

#endif
