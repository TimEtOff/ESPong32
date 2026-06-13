
#include "Menu.h"

Menu::Menu(Adafruit_SH110X &display, String title): display(display), title(title) {}

void Menu::addOption(const String &displayName, std::function<void()> fct) {
  options[displayName] = fct;
  keys.push_back(displayName);
}

void Menu::call(const String &displayName) {
  options[displayName]();
}

void Menu::call() {
  call(keys[this->selected]);
}

void Menu::handleInput() {
  if (delayTime <= 0) {
    if (readJoystick(Y_AXIS) == UP && selected > 0) {
      selected--;
      delayTime += 5;
    } else if (readJoystick(Y_AXIS) == DOWN && selected < keys.size() - 1) {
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
  if (!title.isEmpty()) {
    display.printf(" %s ", title);
    xindex += title.length() + 2;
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
      display.printf("%s \x1A %s", VERBORDER, keys[i]); // "→"
    else
      display.printf("%s   %s", VERBORDER, keys[i]);
    xindex = VERBORDER.length() + keys[i].length() + 3;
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
