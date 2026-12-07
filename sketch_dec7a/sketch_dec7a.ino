const int sensorPin = A0;
const int ledPin = 9;
const int motorPin1 = 0;
const int motorPin2 = 1;
const int motorPin3 = 2;
const int motorPin4 = 3;

// Delay between steps in microseconds: lower = faster.
// The motor starts at startDelay and ramps down to targetDelay,
// because a stepper can hold speeds it can't start from.
int startDelay = 3000;
int targetDelay = 1600;   // lower this until the motor stalls, then back off a bit
int rampStep = 20;        // how much the delay drops each cycle
int motorSpeed = startDelay;
int count = 0;

int countsperrev = 512;   // 4-step cycles per output-shaft turn (2048 full steps)
// Full-step, two coils on: twice the distance per step and more torque than half-step
int lookup[4] = {B01100, B00110, B00011, B01001};
/////////////////////////////////////////////////////////////////////////////

void setup() {
  // put your setup code here, to run once:

  pinMode(sensorPin, INPUT);
  pinMode(motorPin1, OUTPUT);
  pinMode(motorPin2, OUTPUT);
  pinMode(motorPin3, OUTPUT);
  pinMode(motorPin4, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // put your main code here, to run repeatedly:
//  if (motorSpeed > targetDelay) {
//    motorSpeed = max(motorSpeed - rampStep, targetDelay);
//  }
  int value = analogRead(sensorPin);
  if (value >= 500) {
    for(int i = 0; i <= (value -500) * 5; i++)
      clockwise();
      Serial.println(value);
  }
}


void clockwise()
{
  for(int i = 3; i >= 0; i--)
{
  setOutput(i);
  delayMicroseconds(motorSpeed);
}
}



void setOutput(int out)
{
  digitalWrite(motorPin1, bitRead(lookup[out], 0));
  digitalWrite(motorPin2, bitRead(lookup[out], 1));
  digitalWrite(motorPin3, bitRead(lookup[out], 2));
  digitalWrite(motorPin4, bitRead(lookup[out], 3));
}
