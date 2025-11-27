const int LFWD = 3;
const int LREV = 4;
const int RFWD = 5;
const int RREV = 6;
//const int SPEAKER = 4;
//int distance;

void setup() {
//  Serial.begin(9600);
  pinMode(LFWD, OUTPUT);
  pinMode(LREV, OUTPUT);
  pinMode(RFWD, OUTPUT);
  pinMode(RREV, OUTPUT);
}

void loop() {
  digitalWrite(LFWD, HIGH);
  digitalWrite(LREV, LOW);
  digitalWrite(RFWD, LOW);
  digitalWrite(RREV, HIGH);
  delay(2000);
  digitalWrite(LFWD, LOW);
  digitalWrite(LREV, HIGH);
  digitalWrite(RFWD, HIGH);
  digitalWrite(RREV, LOW);
  delay(2000);
}
