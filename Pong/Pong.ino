
#include "FeatherShieldPinouts.h"
#include "Joystick.ino"

void setup() {
  initJoystick();
  Serial.begin(115200);

}

void loop() {
  // put your main code here, to run repeatedly:
  Serial.printf("%d (%d) %d %s\n", analogRead(X_AXIS), readJoystick(X_AXIS), readJoystick(Y_AXIS), isJoystickPressed() ? "true" : "false");
}
