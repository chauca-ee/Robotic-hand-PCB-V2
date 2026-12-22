// Robotic hand controller (ESP32 + PCA9685)
//
// Input: one line over serial at 115200 baud, five angles (0-180),
// separated by spaces or commas, ending with a newline. Example:
//   90 45 45 45 45
//
// Changes from the original version:
//  - Reads a full line first, so a partial message can't snap fingers to 0
//  - Ignores lines that don't contain exactly five numbers
//  - Clamps every angle to 0-180 so a bad value can't push a finger past its limit
//  - Channels are named by finger

#include <Wire.h>
#include <Adafruit_PWMServoDriver.h>

Adafruit_PWMServoDriver pca = Adafruit_PWMServoDriver();

#define SERVOMIN 150   // pulse length at 0 degrees (tune per servo)
#define SERVOMAX 650   // pulse length at 180 degrees (tune per servo)
#define NUM_FINGERS 5
#define LINE_BUF 64

// PCA9685 channel for each finger.
// ASSUMPTION: thumb to pinky on channels 0-4. Change if your headers differ.
const uint8_t FINGER_CHANNEL[NUM_FINGERS] = {
  0,  // thumb
  1,  // index
  2,  // middle
  3,  // ring
  4   // pinky
};

char lineBuf[LINE_BUF];
uint8_t lineLen = 0;

int angleToPulse(int angle) {
  angle = constrain(angle, 0, 180);
  return map(angle, 0, 180, SERVOMIN, SERVOMAX);
}

// Returns true if the line held exactly NUM_FINGERS numbers.
bool parseAngles(char *line, int *out) {
  int count = 0;
  char *p = line;
  while (*p && count < NUM_FINGERS) {
    while (*p == ' ' || *p == ',' || *p == '\t') p++;
    if (!*p) break;
    char *end;
    long v = strtol(p, &end, 10);
    if (end == p) return false;  // not a number
    out[count++] = (int)v;
    p = end;
  }
  while (*p == ' ' || *p == ',' || *p == '\t' || *p == '\r') p++;
  return count == NUM_FINGERS && *p == '\0';
}

void setup() {
  Serial.begin(115200);
  pca.begin();
  pca.setPWMFreq(50);
  Serial.println("Ready!");
}

void loop() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n') {
      lineBuf[lineLen] = '\0';
      int angles[NUM_FINGERS];
      if (parseAngles(lineBuf, angles)) {
        for (int i = 0; i < NUM_FINGERS; i++) {
          pca.setPWM(FINGER_CHANNEL[i], 0, angleToPulse(angles[i]));
        }
      } else {
        Serial.println("Bad line, expected 5 angles");
      }
      lineLen = 0;
    } else if (lineLen < LINE_BUF - 1) {
      lineBuf[lineLen++] = c;
    } else {
      lineLen = 0;  // line too long, drop it
    }
  }
}
