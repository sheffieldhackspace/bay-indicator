/**
 * Checkerboard
 */

#include <Arduino.h>
#include <BayIndicator.h>

BayIndicator display1 = BayIndicator(D4, D3, D5);
BayIndicator display2 = BayIndicator(D9, D8, D10);

unsigned long runtime;

void setup() {
  delay(1000);

  display1.begin();
  display2.begin();
}

void loop() {
  for (int i = 0; i < 192; i++) {
    for (int j = 0; j < 9; j++) {
      bool bit = false;
      bit |= i >= 0 && i < 12 && j % 2 == 1;
      bit |= i >= 12 && i < 24 && i % 2 == 0;
      bit |= i >= 24 && i < 36 && (i + j) % 2;

      if (runtime / 10000 % 3 == 0) {
        // checkerboard
        display1.drawPixel(i, j, (i + j) % 2);
        display2.drawPixel(i, j, (i + j + 1) % 2);
      } else if (runtime / 10000 % 3 == 1) {
        // all on
        display1.drawPixel(i, j, 1);
        display2.drawPixel(i, j, 1);
      } else {
        // all off
        display1.drawPixel(i, j, 0);
        display2.drawPixel(i, j, 0);
      }
    }
  }
  runtime = millis();

  display1.display();
  display2.display();

  delay(1000);
}
