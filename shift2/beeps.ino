int pitches[100];
long playTimes[100];
long pauseTimes[100];
int noteCount;
int noteIndex;


void readBeeps() {
  Serial.print('B');
  delay(50);
  noteCount = (int) Serial.parseInt();
  noteIndex = 0;
  Serial.println(noteCount);
  while (noteIndex < noteCount) {
    while (Serial.available() <= 0) {
      continue;
    }
    Serial.read(); // leading space
    Serial.print('I');
    pitches[noteIndex] = (int) Serial.parseInt();
    Serial.read(); // space after 1st number
    playTimes[noteIndex] = Serial.parseInt();
    Serial.read(); // space after 2nd number
    pauseTimes[noteIndex] = Serial.parseInt();
    Serial.println(noteIndex);
    Serial.print(pitches[noteIndex]);
    Serial.print('_');
    Serial.print(playTimes[noteIndex]);
    Serial.print('_');
    Serial.println(pauseTimes[noteIndex]);
    noteIndex++;
  }
  Serial.println('O');
  noteIndex = 0;
  delay(50);
  while (noteIndex < noteCount) {
    if (pitches[noteIndex] > 1) {
      Serial.print('T');
      Serial.print(pitches[noteIndex]);
      tone(SPEAKER, pitches[noteIndex], playTimes[noteIndex]);
    } else {
      Serial.print('R');
    }
    for (int i = 0; i < 1000; i++) {
      delayMicroseconds(pauseTimes[noteIndex] / 1000);
    }
    noteIndex++;
  }
}
