/*
  Mechatronic artist

  Parts required:
  for the "arm"
  - dc motor
  - 9V battery
  - H-Bridge
  - 10 kilohm potentiometer
  for the "wrist"
  - servomotor
  - 10 kilohm potentiometer
  - two 100 uF capacitors
  for activation
  - push button
  - one 10 kilohm resistor

  created 20 May 2026
  by Erica Garau

*/


// ------ import the library ------
#include <Servo.h>
// create an instance of the servo library
Servo myServo;

// ------ initialize pins ------
// related to activation
const int switchPin = 4;          // switch
// related to the dc motor
const int dcMotorDirectionPin1 = 12;  // pin 2 on the H-bridge
const int dcMotorDirectionPin2 = 13;  // pin 7 on the H-bridge
const int dcMotorEnablePin = 11;      // pin 1 on the H-bridge
const int dcMotorPotPin = A0;         // potentiometer of the dc motor
// related to the servo motor
const int servoPin = 9;           // pin of thr servo
const int servoPotPin = A1;       // potentiometer of the servo


//------ variables to hold values from your inputs ------
// related to activation
int switchState = 0;          // current state of the on/off switch
// related to the dc motor
int dcMotorEnabled = 0;           // current state of the dc motor (on/off)
int dcMotorSpeed = 0;             // speed of the dc motor
int dcMotorDirection = 1;         // direction of the dc motor
int dcMotorBaseSpeed = 60;        // base speed of the dc motor
int dcMotorBaseSpeedDelta = 30;   // dc motor's allowable speed variation from the base
int dcMotorPotVal;                // current value of the potentiometer related to dc motor's speed (0-1023)
int dcMotorBaseSpeedTuning;       // variable to store the dc motor's speed variation
// time values for running the dc motor
unsigned long currentTime;        // store the current time
unsigned long prevTime = 0;       // store the time the dc motor was turned on
unsigned long currentTimeInterval = 0;    // time interval since the dc motor is on
unsigned long limitTimeInterval = 1500;   // selected time interval to keep the dc motor on
// related to the servo motor
int servoPotVal;      // current value of the potentiometer related to the servo's angle (0-1023)
int servoPotAngle;    // variable to store the angle (0-179 deg)


void setup() {
  //------ initialize the inputs and outputs ------
  // related to activation
  pinMode(switchPin, INPUT);
  // related to the dc motor
  pinMode(dcMotorDirectionPin1, OUTPUT);
  pinMode(dcMotorDirectionPin2, OUTPUT);
  pinMode(dcMotorEnablePin, OUTPUT);
  digitalWrite(dcMotorEnablePin, LOW);
  // related to the servo motor  
  myServo.attach(servoPin);
  Serial.begin(9600);
}

void loop() {

  //------ related to the dc motor ------
  // read the value of the dc motor's potentiometer
  dcMotorPotVal = analogRead(dcMotorPotPin);
  // convert it into a speed in the selected range
  dcMotorBaseSpeedTuning = map(dcMotorPotVal,0,1023,-dcMotorBaseSpeedDelta,dcMotorBaseSpeedDelta);
  // add it to the base speed
  dcMotorSpeed = dcMotorBaseSpeed + dcMotorBaseSpeedTuning;

  //------ related to the servo motor ------
  // read the value of the servo's potentiometer
  servoPotVal = analogRead(servoPotPin);
  // convert it into an angle
  servoPotAngle = map(servoPotVal,0,1023,0,179);
  // rotate the servomotor
  myServo.write(servoPotAngle);


  //------ related to the switch ------
  // read the value of the on/off switch
  switchState = digitalRead(switchPin);
  delay(100);
  // if the switch button is on
  if (switchState == HIGH) {
    // change the state of the dc motor: turn on if it was off, or turn off if it was on
    dcMotorEnabled = !dcMotorEnabled;
    // if you turn on the dc motor, change its directions and store the current time
    if (dcMotorEnabled==1){
      dcMotorDirection = !dcMotorDirection;
      prevTime = millis();
    }
  }

  // set the direction of the dc motor
  if (dcMotorDirection ==1){
    digitalWrite(dcMotorDirectionPin1, HIGH);
    digitalWrite(dcMotorDirectionPin2, LOW);
  } else{
    digitalWrite(dcMotorDirectionPin1, LOW);
    digitalWrite(dcMotorDirectionPin2, HIGH);
  }
  // if the motor is on
  if (dcMotorEnabled==1){
    // read the current time and calculate the time interval since the motor is on
    currentTime = millis();
    currentTimeInterval = currentTime-prevTime;
    // if the time interval is less than the limit, keep the motor on with the selected speed
    if (currentTimeInterval < limitTimeInterval){
      analogWrite(dcMotorEnablePin, dcMotorSpeed);
    }
    else{
      // if the time has passed, set the motor state as off and set the motor speed to 0 to stop the dc motor
      dcMotorEnabled = 0;
      // if the motor state is off, 
      analogWrite(dcMotorEnablePin, 0);
    }
  }
  else{
      // if the motor state is off, set the motor speed to 0
      analogWrite(dcMotorEnablePin, 0);
  } 


}




