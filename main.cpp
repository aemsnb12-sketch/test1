#include <Arduino.h>
#include "eeprom_functions.h"
#include "ir_sensor.h"
#include "ultrasonic.h"
#include "follow_wall.h"
#include "follow_line.h"
#include "dfs_solve.h"

// ------------------------------------------------- HARDWARE PINS ---------------------------------------------------------------------------------------
// #define PRIORITY_SWITCH_PIN 48

#define MAZE_OBSERVE_OR_OPTIMIZED_PATH_FOLLOWING 49 // high = optimized path following, low = maze observe

// Process Flow Control Variables
bool fullyObserved = false;
bool isPathOptimized = false;
bool stop = false;
bool started_process = false;
int currentPriority = 0;

// --------------------------------------------------------- SETUP ---------------------------------------------------------------------------------------
void setup()
{
  // encoder pins
  pinMode(rightEncoderPinA, INPUT_PULLUP);
  pinMode(rightEncoderPinB, INPUT_PULLUP);
  pinMode(leftEncoderPinA, INPUT_PULLUP);
  pinMode(leftEncoderPinB, INPUT_PULLUP);

  attachInterrupt(digitalPinToInterrupt(rightEncoderPinA), rightEncoderISR, CHANGE);
  attachInterrupt(digitalPinToInterrupt(leftEncoderPinA), leftEncoderISR, CHANGE);

  // motor pins
  pinMode(RIGHT_MOTOR_FORWARD, OUTPUT);
  pinMode(RIGHT_MOTOR_BACKWARD, OUTPUT);
  pinMode(LEFT_MOTOR_FORWARD, OUTPUT);
  pinMode(LEFT_MOTOR_BACKWARD, OUTPUT);

  // ultrasonic pins
  pinMode(LEFT_TRIG, OUTPUT);
  pinMode(LEFT_ECHO, INPUT);
  pinMode(FRONT_TRIG, OUTPUT);
  pinMode(FRONT_ECHO, INPUT);
  pinMode(RIGHT_TRIG, OUTPUT);
  pinMode(RIGHT_ECHO, INPUT);

  pinMode(MAZE_OBSERVE_OR_OPTIMIZED_PATH_FOLLOWING, INPUT_PULLUP);

  Serial.begin(9600);
  stopMotors();

  leftEncoderCount = 0;
  rightEncoderCount = 0;

  // IR sensor pins - set as INPUT
  for (int i = 0; i < SensorCount; i++)
  {
    pinMode(sensorPins[i], INPUT);
  }

  delay(800);
}

// -------------------------------------------------------------- MAIN LOGIC ------------------------------------------------------------------------------------
// Small Maze Observation and Escape
void observe_Small_Maze()
{
  Small_Maze_Left_Right_Front_Following();
}

void escape_Small_Maze()
{
  Small_Maze_Left_Right_Front_Following();
}

// Big Maze Observation and Priority Management
void change_priority()
{
  if (currentPriority == 0)
  {

    currentPriority = 1;
  }
  else if (currentPriority == 1)
  {
    currentPriority = 2;
  }

  else
  {
    currentPriority = 0;
  }
}

void observe_Big_Maze()

{
  if (currentPriority == 0)
  {
    Left_Right_Front_Following();
  }
  else if (currentPriority == 1)
  {

    Left_Front_Right_following();
  }
  else if (currentPriority == 2)
  {
    Right_Front_Left_following();
  }

  if (path[pathIndex - 1] == 'U')
  {
    change_priority();
  }
}

// Full Maze Observation Function
void observeMaze()
{
  bool smallMazeExited = false;
  bool bigMazeEntered = false;
  bool goalFound = false;
  // observe small maze and exit
  while (!smallMazeExited)
  {
    observe_Small_Maze();
    readIRSensors();
    if (!allSensorsBlack())
    {
      stopMotors();
      smallMazeExited = true;
      delay(100);
    }
  }
  moveDistanceCm(30, 45); // move forward a bit before next check

  // Follow line until big maze entry
  while (!bigMazeEntered)
  {
    followLine();
    readIRSensors();
    if (allSensorsBlack() && checkWallOnLeft() && checkWallOnRight())
    {
      stopMotors();
      bigMazeEntered = true;
      delay(100);
    }
  }
  moveDistanceCm(30, 45); // move forward a bit before starting wall following

  // Observe big maze until goal found
  while (!goalFound)
  {
    observe_Big_Maze();
    readIRSensors();
    if (!allSensorsBlack())
    {
      goalFound = true;
      // optimizedPath = optimizePath(path); // Edit for No U Turns
      // saveOptimizedPathToEEPROM(optimizedPath, ADDR_MAZE_1);
      stopMotors();
    }
  }
  fullyObserved = true;
}

// Optimized Path Following Function
void followOptimizedPath()
{
  bool smallMazeExited = false;
  bool bigMazeEntered = false;
  bool goalFound = false;

  while (!smallMazeExited)
  {
    escape_Small_Maze();
    readIRSensors();
    if (!allSensorsBlack())
    {
      stopMotors();
      smallMazeExited = true;
      delay(100);
    }
  }
  moveDistanceCm(25, 45); // move forward a bit before next check

  while (!bigMazeEntered)
  {
    followLine();
    readIRSensors();
    if (allSensorsBlack() && checkWallOnLeft() && checkWallOnRight())
    {
      stopMotors();
      bigMazeEntered = true;
      delay(100);
    }
  }
  moveDistanceCm(30, 45); // move forward a bit before starting wall following

  while (!goalFound)
  {
    observe_Big_Maze();
    goalFound = true;
  }
  stop = true;
}

//-------------------------------------------------------------- PROCESS CONTROL ------------------------------------------------------------------------------------
void process()
{
  readIRSensors();
  if (!allSensorsBlack() && started_process == false)
  {
    started_process = true;
    moveDistanceCm(15, 45); // move forward a bit before next check
  }

  if (digitalRead(MAZE_OBSERVE_OR_OPTIMIZED_PATH_FOLLOWING) == HIGH && started_process == true)
  {
    while (!stop)
    {
      followOptimizedPath();
    }
  }

  else if (digitalRead(MAZE_OBSERVE_OR_OPTIMIZED_PATH_FOLLOWING) == LOW && started_process == true)
  {
    while (!fullyObserved)
    {
      observeMaze();
    }
  }
}

bool started = false;
unsigned long start_time = millis();

void loop()

{
  testIRSensors();
  delay(500);
}