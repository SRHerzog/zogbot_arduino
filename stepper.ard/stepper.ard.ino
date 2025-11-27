const int OUTA1 = 2;
const int OUTA2 = 3;
const int OUTB1 = 4;
const int OUTB2 = 5;

const int C = 262;
const int D = 294;
const int E = 330;
const int F = 349;
const int G = 392;
const int A = 440;

int curStep = 1;
int stepDelayMcs = 1000000 / 440;

void setup() {
  pinMode(OUTA1, OUTPUT);
  pinMode(OUTA2, OUTPUT);
  pinMode(OUTB1, OUTPUT);
  pinMode(OUTB2, OUTPUT);
  delayMicroseconds(stepDelayMcs);
}

void step1() {
  digitalWrite(OUTA1, LOW);
  digitalWrite(OUTA2, HIGH);
  digitalWrite(OUTB1, HIGH);
  digitalWrite(OUTB2, LOW);
  delayMicroseconds(stepDelayMcs);
}

void step2() {
  digitalWrite(OUTA1, LOW);
  digitalWrite(OUTA2, HIGH);
  digitalWrite(OUTB1, LOW);
  digitalWrite(OUTB2, HIGH);
  delayMicroseconds(stepDelayMcs);
}

void step3() {
  digitalWrite(OUTA1, HIGH);
  digitalWrite(OUTA2, LOW);
  digitalWrite(OUTB1, LOW);
  digitalWrite(OUTB2, HIGH);
  delayMicroseconds(stepDelayMcs);
}

void step4() {
  digitalWrite(OUTA1, HIGH);
  digitalWrite(OUTA2, LOW);
  digitalWrite(OUTB1, HIGH);
  digitalWrite(OUTB2, LOW);
  delayMicroseconds(stepDelayMcs);
}

void stop() {
  
}

void step() {
    switch (curStep) {
        case 1:
            step1();
            curStep++;
            break;
        case 2:
            step2();
            curStep++;
            break;
        case 3:
            step3();
            curStep++;
            break;
        case 4:
            step4();
            curStep = 1;
            break;
        default:
            curStep = 1;
    }
}

void playPitch(long durationMcs, int hertz) {
    long now = micros();
    long endTime = now + durationMcs;
    stepDelayMcs = 1000000 / hertz;
    while (now < endTime) {
        step();
        now = micros();
    }
    delayMicroseconds(1000);
}

void loop() {
//  long noteDuration = 400000;
//  int delayDuration = 400;
//  playPitch(noteDuration, C);
//  playPitch(noteDuration, C);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, A);
//  playPitch(noteDuration, A);
//  playPitch(noteDuration, G);
//  delay(delayDuration);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, D);
//  playPitch(noteDuration, D);
//  playPitch(noteDuration, C);
//  delay(delayDuration);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, D);
//  delay(delayDuration);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, D);
//  delay(delayDuration);
//  playPitch(noteDuration, C);
//  playPitch(noteDuration, C);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, G);
//  playPitch(noteDuration, A);
//  playPitch(noteDuration, A);
//  playPitch(noteDuration, G);
//  delay(delayDuration);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, F);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, E);
//  playPitch(noteDuration, D);
//  playPitch(noteDuration, D);
//  playPitch(noteDuration, C);
//  delay(delayDuration);
}
