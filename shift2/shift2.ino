const int SER = 3;
const int SPEAKER = 4;
const int SERVO = 6;
const int CLOCK = 7;
const int LATCH = 5;  

char mask[8] = {31, 31, 31, 31, 31, 31, 63, 63};

char data;
int value = 0;
int curbit = 1;
long baseDelay = 10000;
int curSingle = 0;
int curIntensity = 4;
int curDelay = 9;
boolean animationStopped = 0;
void (*curAnimation)(int);

volatile int curStep = 1;
volatile int checkCurStep = 1;

void setup() {
  pinMode(SER, OUTPUT);
  pinMode(SPEAKER, OUTPUT);
  pinMode(CLOCK, OUTPUT);
  pinMode(LATCH, OUTPUT);
  digitalWrite(CLOCK, LOW);
  digitalWrite(LATCH, LOW);
  Serial.begin(9600);
  cli();
  // set timer0 interrupt at 240Hz
  TCCR0A = 0;// set entire TCCR0A register to 0
  TCCR0B = 0;// same for TCCR0B
  TCNT0  = 0;//initialize counter value to 0
  // set compare match register for 2khz increments
  OCR0A = 7;// = (16*10^6) / (240*1024) - 1 (must be <256)
  // turn on CTC mode
  TCCR0A |= (1 << WGM01);
  // Set CS02 and CS00 bits for 1024 prescaler
  TCCR0B |= (1 << CS02);   
  // enable timer compare interrupt
  TIMSK0 |= (1 << OCIE0A);
  sei();
  curAnimation = pingpong;
}

void latch() {
  digitalWrite(LATCH, HIGH);
  digitalWrite(LATCH, LOW);
}

ISR(TIMER0_COMPA_vect){ //timer0 interrupt 240Hz
  curbit = B10000000;
  value = B00000000;
  
  if (curStep == checkCurStep){
    for (int i = 0; i < 8; i++) {
      if (mask[i] & checkCurStep) {
        value |= curbit;
      }
      curbit /= 2;
    }
    shiftOut(SER, CLOCK, MSBFIRST, value);
    latch();
    checkCurStep *= 2;
  }
  
  if (curStep == 63) {
    curStep = 1;
    checkCurStep = 1;
  } else {
    curStep++;
  }
}

void delayByBase(int iterations) {
  for (int i = 0; i < iterations; i++) {
    delayMicroseconds(baseDelay);
  }
}

void lightSingle(int index) {
  for (int i = 0; i < 8; i++) {
    if (i == index) {
      mask[i] = curIntensity;
    } else {
      mask[i] = 0;
    }
  }
}

void lightMany(boolean *indices) {
  for (int i = 0; i < 8; i++) {
    if (indices[i]) {
      mask[i] = curIntensity;
    } else {
      mask[i] = 0;
    }
  }
}

void stepOne(boolean forward) {
  if (forward) {
    if (curSingle == 7) {
      curSingle = 0;
    } else {
      curSingle++;
    }
  } else if (curSingle == 0) {
    curSingle = 7;
  } else {
    curSingle--;
  }
  lightSingle(curSingle);
}

void lightAll(int intensity) {
  int newIntensity = intensity;
  if (newIntensity > 63) {
    newIntensity = 63;
  }
  for (int i = 0; i < 8; i++) {
    mask[i] = newIntensity;
  }
}

void fadeIn(int rate) {
  for (int i = 1; i < 60; i *= 2) {
    lightAll(i);
    delayByBase(rate);
  }
}

void fadeOut(int rate) {
  for (int i = 60; i > 0; i--) {
    lightAll(i);
    delayByBase(rate);
  }
}

void lightByParity(boolean odd) {
  for (int i = 0; i < 8; i++) {
    if (i % 2 == odd) {
      mask[i] = 0;
    } else {
      mask[i] = curIntensity;
    }
  }
}

void wobble(int rate) {
  lightByParity(1);
  delayByBase(rate);
  lightByParity(0);
  delayByBase(rate);
}

void pingpong(int rate) {
  curSingle = 0;
  int i;
  for (i = 0; i < 8; i++) {
    lightSingle(i);
    delayByBase(rate);
  }
  for (i = 7; i >= 0; i--) {
    lightSingle(i);
    delayByBase(rate);
  }
}

void randomLights(int rate) {
  for (int i = 0; i < 8; i++) {
    mask[i] = random(1, 25);
  }
  delayByBase(rate);
}

void handleLightCommand() {
  
}

void setNewAnimation() {
  animationStopped = 0;
  int selection = random(0, 4);
  switch (selection) {
    case 0:
      curAnimation = fadeIn;
      curDelay = 2;
      break;
    case 1:
      curAnimation = fadeOut;
      curDelay = 2;
      break;
    case 2:
      curAnimation = wobble;
      curDelay = 6;
      break;
    case 3:
      curAnimation = pingpong;
      curDelay = 1;
    case 4:
      default:
      curAnimation = randomLights;
      curDelay = 1;
  }
}

void checkInput() {
  if (Serial.available() > 0) {
    data = Serial.read();
    Serial.println(data);
//    if (data == 'F') {
//      finger.write(0);
//    } else if (data == 'U') {
//      finger.write(179);
//    } else if (data == 'M') {
//      mario();  
//    } else if (data == 'P') {
//      readBeeps();
    if (data == 'A') {
      setNewAnimation();
    } else if (data == 'L') {
      handleLightCommand();
    } else if (data == 'S') {
      animationStopped = 1;
    }
  }
}

void loop() {
  if (!animationStopped) {
//    Serial.println(animationStopped);
    curAnimation(curDelay);
  } else {
    lightSingle(0);
  }
  checkInput();
//  47000
}
