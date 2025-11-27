const int LED = 3;
char data;

void setup() {
  pinMode(LED, OUTPUT);
//  pinMode(RED, OUTPUT);
//  pinMode(GREEN, OUTPUT);
  analogWrite(LED, 50);
//  analogWrite(GREEN, 150);
//  analogWrite(RED, 5);
  Serial.begin(9600);
}

void loop() {
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.print('Y');
    if (data == 'F') {
      digitalWrite(LED, 0);
    } else if (data == 'U') {
      analogWrite(LED, 100);
    }
    delay(100);
  }
}
