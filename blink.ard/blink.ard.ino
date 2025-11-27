const int OUTA1 = 2;
const int OUTA2 = 3;
const int OUTB1 = 4;
const int OUTB2 = 5;

int stepDelay = 2;

void setup() {
  pinMode(OUTA1, OUTPUT);
  pinMode(OUTA2, OUTPUT);
  pinMode(OUTB1, OUTPUT);
  pinMode(OUTB2, OUTPUT);
  delay(stepDelay);
}

void step1() {
  digitalWrite(OUTA1, LOW);
  digitalWrite(OUTA2, HIGH);
  digitalWrite(OUTB1, HIGH);
  digitalWrite(OUTB2, LOW);
  delay(stepDelay);
}

void step2() {
  digitalWrite(OUTA1, LOW);
  digitalWrite(OUTA2, HIGH);
  digitalWrite(OUTB1, LOW);
  digitalWrite(OUTB2, HIGH);
  delay(stepDelay);
}

void step3() {
  digitalWrite(OUTA1, HIGH);
  digitalWrite(OUTA2, LOW);
  digitalWrite(OUTB1, LOW);
  digitalWrite(OUTB2, HIGH);
  delay(stepDelay);
}

void step4() {
  digitalWrite(OUTA1, HIGH);
  digitalWrite(OUTA2, LOW);
  digitalWrite(OUTB1, HIGH);
  digitalWrite(OUTB2, LOW);
  delay(stepDelay);
}

void stop() {
  digitalWrite(OUTA1, LOW);
  digitalWrite(OUTA2, LOW);
  digitalWrite(OUTB1, LOW);
  digitalWrite(OUTB2, LOW);
}

void loop() {
  for (int i = 0; i < 12; i++) {
    step1();
    step2();
    step3();
    step4();
  }
  stop();
  stepDelay = random(1, 30);
  delay(500);
}
