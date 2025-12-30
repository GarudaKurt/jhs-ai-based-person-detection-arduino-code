#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SH110X.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

Adafruit_SH1106G display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

int personCount = 0;
int fanPin = 2;
// async timers
unsigned long lastDetectTime = 0;
unsigned long lastFanFrameTime = 0;
byte fanFrame = 0;

const unsigned long FAN_TIMEOUT = 5000;
const unsigned long FAN_FRAME_INTERVAL = 120;

void drawFan(uint8_t frame) {
  int cx = 96;
  int cy = 32;

  // hub
  display.fillCircle(cx, cy, 3, SH110X_WHITE);

  switch (frame) {
    case 0:
      display.drawLine(cx, cy, cx + 16, cy, SH110X_WHITE);
      display.drawLine(cx, cy, cx - 16, cy, SH110X_WHITE);
      break;
    case 1:
      display.drawLine(cx, cy, cx + 12, cy - 12, SH110X_WHITE);
      display.drawLine(cx, cy, cx - 12, cy + 12, SH110X_WHITE);
      break;
    case 2:
      display.drawLine(cx, cy, cx, cy + 16, SH110X_WHITE);
      display.drawLine(cx, cy, cx, cy - 16, SH110X_WHITE);
      break;
    case 3:
      display.drawLine(cx, cy, cx - 12, cy - 12, SH110X_WHITE);
      display.drawLine(cx, cy, cx + 12, cy + 12, SH110X_WHITE);
      break;
  }
}

void setup() {
  Serial.begin(9600);
  pinMode(fanPin, OUTPUT);
  digitalWrite(fanPin, LOW);
  display.begin(0x3C, true);
  display.clearDisplay();
  display.display();
}

void readSerial() {
  if (Serial.available()) {
    int value = Serial.parseInt();

    if (value >= 0) {
      personCount = value;
      lastDetectTime = millis();
    }

    while (Serial.available()) Serial.read();
  }
}

void loop() {
  readSerial();

  display.clearDisplay();

  display.setTextSize(1);
  display.setTextColor(SH110X_WHITE);
  display.setCursor(0, 0);
  display.println("AI-Based Detection");

  unsigned long now = millis();

  if (personCount >= 1 && (now - lastDetectTime) < FAN_TIMEOUT) {

    display.setCursor(0, 20);
    display.print("Person Count: ");
    display.println(personCount);

    display.setCursor(0, 45);
    display.print("FAN: ON");
    digitalWrite(fanPin, HIGH);
    if (now - lastFanFrameTime > FAN_FRAME_INTERVAL) {
      lastFanFrameTime = now;
      fanFrame = (fanFrame + 1) % 4;
    }

    drawFan(fanFrame);
  }

  else {
    personCount = 0;
    digitalWrite(fanPin, LOW);
    display.setCursor(0, 20);
    display.print("Person Count: ");
    display.println(0);

    display.setCursor(0, 45);
    display.print("FAN: OFF");
  }

  display.display();
}

