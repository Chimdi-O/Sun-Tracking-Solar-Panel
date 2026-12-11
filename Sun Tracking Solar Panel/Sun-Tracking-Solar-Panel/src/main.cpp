
//#define POWERTEST
 #define MAIN
// #define SERVOTEST

#include <Arduino.h>
#include "power_monitor.h"
#include "servo_driver.h"
#include "task.h"
#include "solar_tracker.h"
#include "lcd_driver.h"
#include <Wire.h>


ServoDriver servodriver;
PowerMonitor powermonitor;
SolarTracker solartracker;
LcdDriver lcddriver;


// Existing tasks

Task<ServoDriver> servo_task = {100,0, &servodriver, &ServoDriver::set,0};
Task<PowerMonitor> power_task = {500,0, &powermonitor, &PowerMonitor::takeReading,0};
Task<SolarTracker> track_task = {200,0, &solartracker, &SolarTracker::findAngle,0};
Task<LcdDriver> lcd_task = {500,0, &lcddriver};


template <typename T>
int executeTask(Task <T> &task, int argument){
  if(millis() - task.last_run_time >= task.interval){
     task.last_run_time = millis();

     task.last_output = (task.object->*task.execute)(argument);
     return task.last_output;

  }
  return task.last_output;
}


template <typename T>
int output(Task <T> &task,int sun_angle, float ina_readings[3]){

  if(millis() - task.last_run_time >= task.interval){
     task.last_run_time = millis();
     task.last_output = task.object->update(sun_angle,ina_readings);
     return 1;

  }
  return 0;
}


unsigned long moveservotime = 0;
unsigned long readingtime = 0;
int sun_angle = 0;


// --------------------------------------------------
// TEST CONFIGURATION
// --------------------------------------------------

#define SERVO_MIN_ANGLE 30
#define SERVO_MAX_ANGLE 150


// --------------------------------------------------
// NORMAL OPERATION
// --------------------------------------------------

#ifdef MAIN

void setup() {
  Serial.begin(115200);

  Serial.println("setup");
  servodriver.begin();
  powermonitor.begin();
  solartracker.begin();
  lcddriver.begin();

  delay(2000);
}

void loop() {

  executeTask(power_task,0);
  sun_angle = executeTask(track_task,0);
  executeTask(servo_task,sun_angle);

  float readings[4] = {0,0,0,0};

  for (int i = 0; i < 4; i++){
    readings[i] = powermonitor.readings[i];
  }

  output(lcd_task,sun_angle-90,readings);

}

#endif


// --------------------------------------------------
// SERVO TEST
// --------------------------------------------------

#ifdef SERVOTEST


// Moves the servo to a requested position.
// Keeps calling set() until the position is reached.

void moveServo(int target){

  while(!servodriver.set(target)){
    delay(20);
  }

}


// Moves the servo through its operating range,
// pausing at every 5 degree increment.

void runServoTest(){

  Serial.println();
  Serial.println("Starting servo test");

  // Move to the starting position.

  moveServo(SERVO_MIN_ANGLE);

  Serial.println("Angle,Position reached");

  // Move upwards.

  for(int angle = SERVO_MIN_ANGLE;
      angle <= SERVO_MAX_ANGLE;
      angle += 5){

    moveServo(angle);

    Serial.print(angle);
    Serial.println(",1");

    // Allow time to read the inclinometer.

    delay(3000);

  }


  // Move downwards.

  for(int angle = SERVO_MAX_ANGLE - 5;
      angle >= SERVO_MIN_ANGLE;
      angle -= 5){

    moveServo(angle);

    Serial.print(angle);
    Serial.println(",1");

    delay(3000);

  }

  Serial.println("Servo test complete");

}


void setup(){

  Serial.begin(115200);

  servodriver.begin();

  delay(2000);

}


void loop(){

  runServoTest();

  // Prevent the test from repeating.

  while(true){
    delay(1000);
  }

}

#endif


// --------------------------------------------------
// POWER TEST
// --------------------------------------------------

#ifdef POWERTEST


// Number of readings used when measuring holding power.

#define HOLD_SAMPLES 10

// Time between holding power measurements.

#define HOLD_INTERVAL 200

// Time between servo movements during the moving test.

#define MOVE_INTERVAL 50


// Store holding power measurements.

float holding_power[13];

// Store moving power measurements.

float moving_power[12];


// Move the servo without recording power consumption.
// Used to reach the initial test position.

void moveServo(int target){

  while(!servodriver.set(target)){
    delay(20);
  }

}


// Measure average power while the servo is stationary.

float measureHoldingPower(){

  float total_power = 0;

  for(int i = 0; i < HOLD_SAMPLES; i++){

    delay(HOLD_INTERVAL);

    powermonitor.takeReading(0);

    total_power += powermonitor.readings[1];

  }

  return total_power / HOLD_SAMPLES;

}


// Move the servo while recording power consumption.
//
// The servo moves in 1 degree increments internally.
// A measurement is taken after each increment.

float measureMovingPower(int target){

  float total_power = 0;

  int samples = 0;

  while(!servodriver.set(target)){

    delay(MOVE_INTERVAL);

    powermonitor.takeReading(0);

    total_power += powermonitor.readings[1];

    samples++;

  }

  if(samples == 0){
    return 0;
  }

  return total_power / samples;

}


// Run the complete power test.

void runPowerTest(){

  Serial.println();
  Serial.println("Starting power test");

  // First move to the minimum angle.

  moveServo(SERVO_MIN_ANGLE);


  // Measure holding and moving power.

  int index = 0;

  for(int angle = SERVO_MIN_ANGLE;
      angle <= SERVO_MAX_ANGLE;
      angle += 10){

    Serial.print("Testing angle: ");
    Serial.println(angle);


    // Measure holding power.

    holding_power[index] = measureHoldingPower();


    // Measure moving power to the next position.

    if(angle < SERVO_MAX_ANGLE){

      moving_power[index] = measureMovingPower(angle + 10);

    }

    index++;

  }


  // Print all results in CSV format.

  Serial.println();
  Serial.println("POWER_TEST_RESULTS_START");

  Serial.println("HOLDING_POWER");
  Serial.println("Angle,Power_mW");

  for(int i = 0; i < 13; i++){

    Serial.print(SERVO_MIN_ANGLE + (i * 10));
    Serial.print(",");

    Serial.println(holding_power[i], 3);

  }


  Serial.println();

  Serial.println("MOVING_POWER");
  Serial.println("From_Angle,To_Angle,Power_mW");

  for(int i = 0; i < 12; i++){

    Serial.print(SERVO_MIN_ANGLE + (i * 10));
    Serial.print(",");

    Serial.print(SERVO_MIN_ANGLE + ((i + 1) * 10));
    Serial.print(",");

    Serial.println(moving_power[i], 3);

  }

  Serial.println("POWER_TEST_RESULTS_END");

}


void setup(){

  Serial.begin(115200);

  servodriver.begin();

  powermonitor.begin();

  delay(2000);

}


void loop(){

  runPowerTest();

  // Prevent the test from repeating.

  while(true){
    delay(1000);
  }

}

#endif
