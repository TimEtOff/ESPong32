#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>

#include "FeatherShieldPinouts.h"

#define X_AXIS A2
#define Y_AXIS A3

#define PRESSED 4
#define LEFT 0
#define CENTER 1
#define RIGHT 2
#define DOWN LEFT
#define UP RIGHT

void initJoystick();
int readJoystick(int axis);
bool isJoystickPressed();

#endif

