#include "TRSensors.h"

#define NUM_SENSORS 5

#define PWMA 5
#define AIN2 A0
#define AIN1 A1
#define PWMB 6
#define BIN1 A2
#define BIN2 A3

TRSensors trs =   TRSensors();
unsigned int sensorValues[NUM_SENSORS];

float Kp = 2.0;
float Ki = 0.5;
float Kd = 0.5;

void setup()
{

  pinMode(PWMA, OUTPUT);
 pinMode(AIN1, OUTPUT);
 pinMode(AIN2, OUTPUT);
 pinMode(PWMB, OUTPUT);
 pinMode(BIN1, OUTPUT);
 pinMode(BIN2, OUTPUT);
  Serial.begin(115200);
  Serial.println("TRSensor example");
  for (int i = 0; i < 400; i++)  // make the calibration take about 10 seconds
  {
    trs.calibrate();       // reads all sensors 10 times
  }
  Serial.println("calibrate done");
  // print the calibration minimum values measured when emitters were on
  for (int i = 0; i < NUM_SENSORS; i++)
  {
    Serial.print(trs.calibratedMin[i]);
    Serial.print(' ');
  }
  Serial.println();

  // print the calibration maximum values measured when emitters were on
  for (int i = 0; i < NUM_SENSORS; i++)
  {
    Serial.print(trs.calibratedMax[i]);
    Serial.print(' ');
  }
  Serial.println();
  delay(1000);
}


void loop()
{
  // read calibrated sensor values and obtain a measure of the line position from 0 to 5000
  // To get raw sensor values, call:
  // trs.AnalogRead(sensorValues);
  // trs.readCalibrated(sensorValues);
  unsigned int position = trs.readLine(sensorValues);

  // print the sensor values as numbers from 0 to 1000, where 0 means maximum reflectance and
  // 1000 means minimum reflectance, followed by the line position
  for (unsigned char i = 0; i < NUM_SENSORS; i++)
  {
    Serial.print(sensorValues[i]);
    Serial.print('\t');
  }

  Serial.println(position);
  int pwm = 110;
  analogWrite(PWMA, pwm);
    analogWrite(PWMB, pwm);
   // comment this line out if you are using raw values
  if (position < 2500 && position > 1500){
    digitalWrite(AIN1, LOW);
   digitalWrite(AIN2, HIGH);
   digitalWrite(BIN1, LOW);
   digitalWrite(BIN2, HIGH);
  }
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  delay(250);
}