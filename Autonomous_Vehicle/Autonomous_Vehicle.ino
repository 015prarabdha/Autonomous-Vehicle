#include <Wire.h>

#define SensorAddress1 0x77
#define SensorAddress2 0x39
#define SensorAddress3 0x70
#define RangeCommand 0x51

#define Right_ENA 6
#define Right_forward 2
#define Right_backward 8

#define Left_ENA 5
#define Left_Forward 12
#define Left_backward 13

int range_Left;
int range_Right;
int range_Front;

int speed = 250; // Speed for both motors

void setup()
{
  Serial.begin(9600);
  Wire.begin();

  pinMode(Right_ENA, OUTPUT);
  pinMode(Right_forward, OUTPUT);
  pinMode(Right_backward, OUTPUT);

  pinMode(Left_ENA, OUTPUT);
  pinMode(Left_Forward, OUTPUT);
  pinMode(Left_backward, OUTPUT);
}

void loop()
{
  // Read range readings from the sensors
  takeRangeReading(SensorAddress1);
  delay(200);
   range_Left = requestRange(SensorAddress1);

  takeRangeReading(SensorAddress2);
  delay(200);
   range_Right = requestRange(SensorAddress2);

  takeRangeReading(SensorAddress3);
  delay(200);
   range_Front = requestRange(SensorAddress3);

  Serial.println("*****************************************");
  Serial.println("*****************************************");
  Serial.print("LEFT: ");
  Serial.println(range_Left);
  Serial.print("RIGHT: ");
  Serial.println(range_Right);
  Serial.print("FRONT: ");
  Serial.println(range_Front);
  Serial.println("*****************************************");
  Serial.println("*****************************************");

  // Determine motor control based on range readings

  if (range_Front <= 30 && range_Left <= 30 && range_Right <= 30)
  {
    // Obstruction on all sides: Stop the motors
    blocks3side();

  }
  else if (range_Front <= 30 && range_Right <= 30)
  {
    // Obstruction on front and right: Only the right motor should work
    rightMotorForward();
  delay(2000);
  }
  else if (range_Front <= 30 && range_Left <= 30)
  {
    // Obstruction on front and left: Only the left motor should work
    leftMotorForward();
  delay(2000);
  }
  else if (range_Left <= 30 && range_Right <= 30)
  {
    // Obstruction on left and right: Both motors should work
    bothMotorsForward();
  delay(2000);
  }
  else if (range_Front <= 30)
  {
    // Obstruction on front only: Only the right motor should work
    rightMotorForward();
  delay(2000);
  }
  else
  {
    // No obstruction: Move forward with both motors
    bothMotorsForward();
  }
}

void blocks3side()
{
  stopMotor();

  delay(2000);

  reverse();
  delay(5000);

  stopMotor();
  delay(2000);

  nested();
  delay(2000);

}

void leftMotorForward()
{
  digitalWrite(Right_forward, LOW);
  digitalWrite(Right_backward, LOW);
  analogWrite(Right_ENA, 0);

  digitalWrite(Left_Forward, HIGH);
  digitalWrite(Left_backward, LOW);
  analogWrite(Left_ENA, speed);
}

void rightMotorForward()
{
  digitalWrite(Right_forward, HIGH);
  digitalWrite(Right_backward, LOW);
  analogWrite(Right_ENA, speed);

  digitalWrite(Left_Forward, LOW);
  digitalWrite(Left_backward, LOW);
  analogWrite(Left_ENA, 0);
}

void bothMotorsForward()
{
  digitalWrite(Right_forward, HIGH);
  digitalWrite(Right_backward, LOW);
  analogWrite(Right_ENA, speed);

  digitalWrite(Left_Forward, HIGH);
  digitalWrite(Left_backward, LOW);
  analogWrite(Left_ENA, speed);
}

void stopMotor()
{
  digitalWrite(Right_forward, LOW);
  digitalWrite(Right_backward, LOW);
  analogWrite(Right_ENA, 0);

  digitalWrite(Left_Forward, LOW);
  digitalWrite(Left_backward, LOW);
  analogWrite(Left_ENA, 0);
}

void reverse()
{
  digitalWrite(Right_forward, LOW);
  digitalWrite(Right_backward, HIGH);
  analogWrite(Right_ENA, speed);

  digitalWrite(Left_Forward, LOW);
  digitalWrite(Left_backward, HIGH);
  analogWrite(Left_ENA, speed);
}

void nested()
{
//  int range_Left;
//  int range_Right;

  takeRangeReading(SensorAddress1);
  delay(200);
   range_Left = requestRange(SensorAddress1);

  takeRangeReading(SensorAddress2);
  delay(200);
   range_Right = requestRange(SensorAddress2);

  takeRangeReading(SensorAddress3);
  delay(200);
   range_Front = requestRange(SensorAddress3);

  Serial.println("*****************************************");
  Serial.println("*****************************************");
  Serial.print("LEFT: ");
  Serial.println(range_Left);
  Serial.print("RIGHT: ");
  Serial.println(range_Right);
  Serial.print("FRONT: ");
  Serial.println(range_Front);
  Serial.println("*****************************************");
  Serial.println("*****************************************");

  if (range_Left <= 30)
  {
    // Obstacle on the left side: Turn right
    leftMotorForward();
  }
  else if (range_Right <= 30)
  {
    // Obstacle on the right side: Turn left
    rightMotorForward();
  }
  else
  {
    // No obstacle: Turn right
    leftMotorForward();
  }
}


void takeRangeReading(byte sensorAddress)
{
  Wire.beginTransmission(sensorAddress);
  Wire.write(RangeCommand);
  Wire.endTransmission();
}

word requestRange(byte sensorAddress)
{
  Wire.requestFrom(sensorAddress, static_cast<byte>(2));
  if (Wire.available() >= 2)
  {
    byte highByte = Wire.read();
    byte lowByte = Wire.read();
    word range = (highByte << 8) | lowByte;
    return range;
  }
  else
  {
    return 0;
  }
}
