#include <RGBmatrixPanel.h>

// Most of the signal pins are configurable, but the CLK pin has some
// special constraints.  On 8-bit AVR boards it must be on PORTB...
// Pin 8 works on the Arduino Uno & compatibles (e.g. Adafruit Metro),
// Pin 11 works on the Arduino Mega.  On 32-bit SAMD boards it must be
// on the same PORT as the RGB data pins (D2-D7)...
// Pin 8 works on the Adafruit Metro M0 or Arduino Zero,
// Pin A4 works on the Adafruit Metro M4 (if using the Adafruit RGB
// Matrix Shield, cut trace between CLK pads and run a wire to A4).

#define CLK  8   // USE THIS ON ARDUINO UNO, ADAFRUIT METRO M0, etc.
//#define CLK A4 // USE THIS ON METRO M4 (not M0)
//#define CLK 11 // USE THIS ON ARDUINO MEGA
#define OE   9
#define LAT 10
#define A   A0
#define B   A1
#define C   A2
#define D   A3

char char1;
char char2;
boolean read2;

RGBmatrixPanel matrix(A, B, C, D, CLK, LAT, OE, false);
// 32x32 matrix consumes nearly all the RAM available on the Arduino Uno --
// only a handful of free bytes remain.  So this code uses a bunch of
// precalculated data in tables to minimize RAM usage and speed things up.

uint16_t val = matrix.Color444(15, 0, 0);

void setup() {
  matrix.begin();
  Serial.begin(115200);
}

void testImage() {
  for (int y = 5; y < 17; y++) {
    for (int x = 0; x < 17; x++) {
      matrix.drawPixel(x, y, 17000);
    }
  }
}

void readImage() {
  Serial.println('O');
  for (int y = 0; y < 32; y++) {
    for (int x = 0; x < 32; x++) {
      val = Serial.parseInt();
      Serial.read();
      matrix.drawPixel(x, y, val);
    }
  }
  Serial.println('K');
}

void checkInput() {
  char data;
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.println(val);
    if (data == 'E') {
      readImage();
    }
  }
}

void loop() {
  checkInput();
}
