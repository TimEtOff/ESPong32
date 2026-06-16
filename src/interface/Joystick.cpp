#include "interface/Joystick.h"

void initJoystick() {
  pinMode(X_AXIS, INPUT);
  pinMode(Y_AXIS, INPUT);
}

int readJoystick(int axis) {
  return (analogRead(axis) / 1000);
}

bool isJoystickPressed() {
  return (readJoystick(X_AXIS) == PRESSED);
}
