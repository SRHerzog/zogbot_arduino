const int MOTORA = 7;
const int MOTORB = 5;

char value;

void setup() {
  pinMode(MOTORA, OUTPUT);
  pinMode(MOTORB, OUTPUT);
  digitalWrite(MOTORA, HIGH);
  digitalWrite(MOTORB, HIGH);
  Serial.begin(9600);
}

void flagDown() {
  digitalWrite(MOTORA, LOW);
  delay(80);
  digitalWrite(MOTORA, HIGH);
}

void flagUp() {
  digitalWrite(MOTORB, LOW);
  delay(80);
  digitalWrite(MOTORB, HIGH);
}

void loop() {
  value = Serial.read();
  if (value == 'U') {
    flagUp();
  } else if (value == 'D') {
    flagDown();
  }
}
