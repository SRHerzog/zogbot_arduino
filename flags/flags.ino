const int motors[8] = {3, 4, 6, 7, 8, 9, 12, 13};

void setup() {
  for (int i = 0; i < 8; i++) {
    pinMode(motors[i], OUTPUT);
    digitalWrite(i, HIGH);
  }
}

void raiseFlag(int motorIndex) {
  int upWire = motors[motorIndex * 2];
  digitalWrite(upWire, LOW);
  delay(80);
  digitalWrite(upWire, HIGH);
}

void lowerFlag(int motorIndex) {
  int downWire = motors[motorIndex * 2 + 1];
  digitalWrite(downWire, LOW);
  delay(80);
  digitalWrite(downWire, HIGH);
}

void loop() {
//  int randmotor = random(0, 4);
//  raiseFlag(randmotor);
//  delay(50);
//  lowerFlag(randmotor);
//  delay(50);
}
