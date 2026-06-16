
#ifndef MENU_H
#define MENU_H

#include <WString.h>
#include <functional>
#include <map>
#include <vector>

#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#include "interface/Joystick.h"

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
  String *title;
  Adafruit_SH110X &display;

  std::map<String *, std::function<void()>> options;
  vector<String *> keys;
  int selected = -1;
public:
  static inline int delayTime = 0;
  static inline bool pressed = false;

  Menu(Adafruit_SH110X &display, const String &title);
  Menu(Adafruit_SH110X &display, String *title = new String(""));
  Menu(Menu &og);
  Menu &operator=(Menu &og);
  ~Menu();

  // Static functions
  void addOption(String *displayName, std::function<void()> fct = [](){});
  void addOption(const String &displayName, std::function<void()> fct = [](){});

  // For member functions
  template <typename T>
  void addOption(const String &displayName, void (T::*method)(), T *instance) {
    addOption(new String(displayName), method, instance);
  }
  template <typename T>
  void addOption(String *displayName, void (T::*method)(), T *instance) {
    addOption(displayName, [instance, method]() { (instance->*method)(); });
  }

  template <typename T>
  void addOption(const String &displayName, void (T::*method)() const, const T *instance) {
    addOption(new String(displayName), method, instance);
  }
  template <typename T>
  void addOption(String *displayName, void (T::*method)() const, const T *instance) {
    addOption(displayName, [instance, method]() { (instance->*method)(); });
  }

  int getSelected() const;
  void setSelected(int n);
  void reset();

  void call(const String &displayName);
  void call(String *displayName); // TODO Take string value au lieu de pointeur
  void call();

  void handleInput();
  void show();
};

#endif
