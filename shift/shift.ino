const int SER = 7;
const int CLOCK = 5;
const int LATCH = 3;  

void setup() {
  pinMode(SER, OUTPUT);
  pinMode(CLOCK, OUTPUT);
  pinMode(LATCH, OUTPUT);
  digitalWrite(CLOCK, LOW);
  digitalWrite(LATCH, LOW);
  shiftOut(SER, CLOCK, MSBFIRST, B11110000);
  digitalWrite(LATCH, HIGH);
  digitalWrite(LATCH, LOW);
}

void loop() {
  for(int i = 0; i < 100; i++) {
    shiftOut(SER, CLOCK, MSBFIRST, 0);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
    delay(4);
    shiftOut(SER, CLOCK, MSBFIRST, 255);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
  }
  for(int i = 0; i < 100; i++) {
    shiftOut(SER, CLOCK, MSBFIRST, 0);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
    delay(3);
    shiftOut(SER, CLOCK, MSBFIRST, 255);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
  }
  for(int i = 0; i < 100; i++) {
    shiftOut(SER, CLOCK, MSBFIRST, 0);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
    delay(2);
    shiftOut(SER, CLOCK, MSBFIRST, 255);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
  }
  for(int i = 0; i < 100; i++) {
    shiftOut(SER, CLOCK, MSBFIRST, 0);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
    delay(1);
    shiftOut(SER, CLOCK, MSBFIRST, 255);
    digitalWrite(LATCH, HIGH);
    digitalWrite(LATCH, LOW);
  }
}
