
#include "interface/Menu.h"

Menu::Menu(Adafruit_SH110X &display, const String &title) : Menu(display, new String(title)) {}

Menu::Menu(Adafruit_SH110X &display, String *title) : display(display), title(title) {}

Menu::Menu(Menu &og): display(og.display), title(new String(*og.title))
{
  for (size_t i = 0; i < og.keys.size(); i++) {
    String *key = new String(*og.keys[i]);
    keys.push_back(key);
    options[key] = og.options[og.keys[i]];
  }
}

Menu &Menu::operator=(Menu &og)
{
  this->display = og.display;
  this->title = new String(*og.title);

  for (size_t i = 0; i < keys.size(); i++)
    delete keys[i];
  this->options.clear();
  this->keys.clear();

  for (size_t i = 0; i < og.keys.size(); i++) {
    String *key = new String(*og.keys[i]);
    keys.push_back(key);
    options[key] = og.options[og.keys[i]];
  }

  return *this;
}

Menu::~Menu()
{
  delete title;
  for (size_t i = 0; i < keys.size(); i++)
    delete keys[i];
}

void Menu::addOption(String *displayName, std::function<void()> fct) {
  options[displayName] = fct;
  keys.push_back(displayName);
}

void Menu::addOption(const String &displayName, std::function<void()> fct) {
  addOption(new String(displayName), fct);
}

int Menu::getSelected() const
{
    return this->selected;
}

void Menu::setSelected(int n)
{
  if (n < keys.size() && n >= 0)
  this->selected = n;
}

void Menu::reset()
{
  setSelected(0);
}

void Menu::call(const String &displayName)
{
  for (size_t i = 0; i < keys.size(); i++) {
    if (*keys[i] == displayName) {
      call(keys[i]);
      return;
    }
  }
}

void Menu::call(String *displayName)
{
    options[displayName]();
}

void Menu::call() {
  call(keys[this->selected]);
}

void Menu::handleInput() {
  if (delayTime <= 0) {
    if (readJoystick(Y_AXIS) == JSUP && selected > 0) {
      selected--;
      delayTime += 5;
    } else if (readJoystick(Y_AXIS) == JSDOWN && selected < keys.size() - 1) {
      selected++;
      delayTime += 5;
    } else if (isJoystickPressed() && !pressed) {
      call();
      pressed = true;
    } else if (!isJoystickPressed() && pressed) {
      pressed = false;
    }
  } else {
    delayTime--;
    delay(1);
  }
}

void Menu::show() {
  if (keys.size() > 0 && selected == -1)
    selected = 0;

  handleInput();

  int charNumber = display.width() / 6;
  int lineNumber = display.height() / 8;
  display.clearDisplay();
  display.setCursor(0, 0);

  int xindex = 0;
  int yindex = 0;
  // Menu title
  display.print(ULCORNER + HORBORDER);
  xindex = ULCORNER.length() + HORBORDER.length();
  if (!title->isEmpty()) {
    display.printf(" %s ", *title);
    xindex += title->length() + 2;
  }
  for (; xindex < charNumber - 1; xindex++)
    display.print(HORBORDER);
  display.println(URCORNER);
  yindex++;

  // Empty line
  display.print(VERBORDER);
  xindex = 1;
  for (; xindex < charNumber - 1; xindex++)
    display.print(" ");
  display.println(VERBORDER);
  yindex++;
  
  // Options
  for (size_t i = 0; i < keys.size(); i++) {
    if (selected == i)
      display.printf("%s \x1A %s", VERBORDER, *keys[i]); // "→"
    else
      display.printf("%s   %s", VERBORDER, *keys[i]);
    xindex = VERBORDER.length() + keys[i]->length() + 3;
    for (; xindex < charNumber - 1; xindex++)
      display.print(" ");
    display.println(VERBORDER);
    yindex++;
  }

  for (; yindex < lineNumber - 1; yindex++) {
    // Empty line
    display.print(VERBORDER);
    xindex = 1;
    for (; xindex < charNumber - 1; xindex++)
      display.print(" ");
    display.println(VERBORDER);
  }

  // Menu border
  display.print(DLCORNER);
  xindex = DLCORNER.length();
  for (; xindex < charNumber - 1; xindex++)
    display.print(HORBORDER);
  display.println(DRCORNER);

  display.display();
}
