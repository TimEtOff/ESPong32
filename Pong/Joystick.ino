
#include "FeatherShieldPinouts.h"

#define X_AXIS A2
#define Y_AXIS A3

#define PRESSED 4
#define LEFT 0
#define CENTER 1
#define RIGHT 2
#define DOWN LEFT
#define UP RIGHT

#ifndef JOYSTICK_INO
#define JOYSTICK_INO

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

#endif

