// For two motors instance at once
#include <L298NX2.h>

// Define motor pins
#define ENA 9     // PWM pin for Left motor
#define IN1 7
#define IN2 6

#define ENB 10    // PWM pin for Right motor
#define IN3 5
#define IN4 4

// Define motor speed (0 - 255)
const int motorSpeed = 200;

// Create motor objects
L298N motorLeft(ENA, IN1, IN2);
L298N motorRight(ENB, IN3, IN4);

void setup() {
  // Nothing needed here if just testing
}

void loop() {
  // Forward
  motorLeft.forward();
  motorRight.forward();
  motorLeft.setSpeed(motorSpeed);
  motorRight.setSpeed(motorSpeed);
  delay(2000);

  // Backward
  motorLeft.backward();
  motorRight.backward();
  delay(2000);

  // Turn in place to left
  motorLeft.backward();
  motorRight.forward();
  delay(1000);

  // Turn in place to right
  motorLeft.forward();
  motorRight.backward();
  delay(1000);

  // Stop
  motorLeft.stop();
  motorRight.stop();
  delay(2000);
}
