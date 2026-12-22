#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

#define SERVOMIN 150
#define SERVOMAX 650

int angleToPulse(int angle) {
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

void setup() {
  Serial.begin(115200);
  pca.begin();
  pca.setPWMFreq(50);
  Serial.println("Ready!");
}

void loop() {
  if (Serial.available() > 0) {
    int a0 = Serial.parseInt();
    int a1 = Serial.parseInt();
    int a2 = Serial.parseInt();
    int a3 = Serial.parseInt();
    int a4 = Serial.parseInt();

    pca.setPWM(0, 0, angleToPulse(a0));
    pca.setPWM(1, 0, angleToPulse(a1));
    pca.setPWM(2, 0, angleToPulse(a2));
    pca.setPWM(3, 0, angleToPulse(a3));
    pca.setPWM(4, 0, angleToPulse(a4));
  }
}
