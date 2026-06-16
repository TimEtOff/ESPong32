#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <Arduino.h>

#include "interface/FeatherShieldPinouts.h"

#define X_AXIS A2
#define Y_AXIS A3

#define PRESSED 4
#define JSLEFT 0
#define JSCENTER 1
#define JSRIGHT 2
#define JSDOWN JSLEFT
#define JSUP JSRIGHT

void initJoystick();
int readJoystick(int axis);
bool isJoystickPressed();

#endif

