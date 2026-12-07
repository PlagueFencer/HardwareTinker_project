const int sensorPin = A0;
const int ledPin = 9;
const int motorPin1 = 0;
const int motorPin2 = 1;
const int motorPin3 = 2;
const int motorPin4 = 3;

int motorSpeed = 10000;
int count = 0;

int countsperrev = 256;
int lookup[8] = {B01000, B01100, B00100, B00110, B00010, B00011, B00001, B01001};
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
  clockwise();
  int value = analogRead(sensorPin);
  if (value >= 500) {
      Serial.println(value);
  }
}


void clockwise()
{
  for(int i = 7; i >= 0; i--)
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

