#include <SoftwareSerial.h>
SoftwareSerial Xbee(2, 3);

void setup() {
  Xbee.begin(9600);
  Serial.begin(9600);
}

void loop() {
  if (Serial.available()) {
    Xbee.write(Serial.read());
  }
  if (Xbee.available()) {
    Serial.write(Xbee.read());
  }
}
