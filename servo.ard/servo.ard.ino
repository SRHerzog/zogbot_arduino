#include <Servo.h>

const int SERVO = 10;
const int POT = 1;

Servo serv;
int potval = 0;

void setup() {
  serv.attach(SERVO);
}

void loop() {
  potval = analogRead(POT);
  potval = map(potval, 0, 1023, 0, 179);
  serv.write(potval);
  delay(15);
}
