#include <Servo.h>

const int SPEAKER = 4;
const int SERVO = 6;
char data;
int pitches[100];
long playTimes[100];
long pauseTimes[100];
int noteCount;
int i;

const int F = 350;
const int Df = 277;
const int Af = 415;
const int lowAf = 208;

Servo finger;

void setup() {
  pinMode(SPEAKER, OUTPUT);
  finger.attach(SERVO);
  finger.write(178);
  Serial.begin(9600);
}

void mario() {
  tone(SPEAKER, F, 80);
  delay(100);
  tone(SPEAKER, F, 80);
  delay(200);
  tone(SPEAKER, F, 80);
  delay(200);
  tone(SPEAKER, Df, 80);
  delay(100);
  tone(SPEAKER, F, 80);
  delay(200);
  tone(SPEAKER, Af, 80);
  delay(400);
  tone(SPEAKER, lowAf, 80);
  delay(100);  
}

void readBeeps() {
  Serial.print('B');
  delay(50);
  noteCount = (int) Serial.parseInt();
  i = 0;
  Serial.println(noteCount);
  while (i < noteCount) {
    while (Serial.available() <= 0) {
      continue;
    }
    Serial.read(); // leading space
    Serial.print('I');
    pitches[i] = (int) Serial.parseInt();
    Serial.read(); // space after 1st number
    playTimes[i] = Serial.parseInt();
    Serial.read(); // space after 2nd number
    pauseTimes[i] = Serial.parseInt();
    Serial.println(i);
    Serial.print(pitches[i]);
    Serial.print('_');
    Serial.print(playTimes[i]);
    Serial.print('_');
    Serial.println(pauseTimes[i]);
    i++;
  }
  Serial.println('O');
  i = 0;
  delay(50);
  while (i < noteCount) {
    if (pitches[i] > 1) {
      Serial.print('T');
      Serial.print(pitches[i]);
      tone(SPEAKER, pitches[i], playTimes[i]);
    } else {
      Serial.print('R');
    }
    delay(pauseTimes[i]);
    i++;
  }
}

void checkInput() {
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.print('Y');
    if (data == 'F') {
      finger.write(0);
    } else if (data == 'U') {
      finger.write(179);
    } else if (data == 'M') {
      mario();
    } else if (data == 'P') {
      readBeeps();
    }
  }
}

void loop() {
}
