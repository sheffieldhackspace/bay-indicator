/**
 * Moving words
 */

#include <Arduino.h>
#include <BayIndicator.h>

BayIndicator display1 = BayIndicator(D4, D3, D5);
BayIndicator display2 = BayIndicator(D9, D8, D10);

#define MAX_PIXELS_WIDTH 192
// remove two 24w panels
#define LEFT 48
#define RIGHT 192
#define TOP_TEXT "Hackspace"
#define BOTTOM_TEXT "Sheffield"

uint16_t topX = LEFT;
uint16_t topY = 1;
uint16_t bottomX = LEFT;
uint16_t bottomY = 1;

int8_t topDirection = 1;
int8_t bottomDirection = -1;

int16_t x, y;
uint16_t w, h;

unsigned long runtime;
int delay_time = 500;

void setup() {
  delay(1000);

  display1.begin();
  display1.setRotation(2);
  display2.begin();
  display2.setRotation(2);

  Serial.begin(115200);
  display2.getTextBounds(BOTTOM_TEXT, bottomX, bottomY, &x, &y, &w, &h);
  bottomX = (RIGHT - 1) - w;
  Serial.println(bottomX);
}

void loop() {
  if (topDirection == -1 && topX <= LEFT) {
    topDirection = 1;
  }

  display1.getTextBounds(TOP_TEXT, topX, topY, &x, &y, &w, &h);

  if (topDirection == 1 && x + w >= (RIGHT - 1)) {
    topDirection = -1;
  }

  if (bottomDirection == -1 && bottomX <= LEFT) {
    bottomDirection = 1;
  }

  display2.getTextBounds(BOTTOM_TEXT, bottomX, bottomY, &x, &y, &w, &h);

  if (bottomDirection == 1 && x + w >= (RIGHT - 1)) {
    bottomDirection = -1;
  }

  runtime = millis();
  Serial.print(runtime);
  Serial.println(" normal fill");

  display1.fillScreen(0);
  display1.setCursor(topX, topY);
  display1.print(TOP_TEXT);

  display2.fillScreen(0);
  display2.setCursor(bottomX, bottomY);
  display2.print(BOTTOM_TEXT);

  display1.display();
  display2.display();

  topX += topDirection;
  bottomX += bottomDirection;

  delay_time = 500;
  // display1.invertDisplay(false);
  // display2.invertDisplay(false);
  // in 60 second period, do this between 10-15 seconds
  if (runtime / 5000 % 12 == 2) {
    delay_time = 10;
    // display1.invertDisplay(true);
    // display2.invertDisplay(true);
  }

  delay(delay_time);
}
