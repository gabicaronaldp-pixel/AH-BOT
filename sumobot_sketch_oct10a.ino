#include <AFMotor.h>

AF_DCMotor MotorL(1);  // Motor for drive Left on M1
AF_DCMotor MotorR(2);  // Motor for drive Right on M2

// ultrasonic setup:
const int trigPin = A0; // trig pin connected to Arduino's pin A0
const int echoPin = A1; // echo pin connected to Arduino's pin A1

// defines variables
long duration;
int distanceCm = 0;

// SumoBot parameters
const int PUSH_DISTANCE = 15; // Distance in cm to start pushing (increased from 7)
const int SEARCH_DISTANCE = 30; // Distance to search for objects
const int PUSH_TIME = 2000; // Time to push forward (ms)

void setup() {
  Serial.begin(115200);      // set up Serial library at 115200 bps
  Serial.println("SMARS SumoBot - Push Mode Activated");
  pinMode(trigPin, OUTPUT);  // Sets the trigPin as an Output
  pinMode(echoPin, INPUT);   // Sets the echoPin as an Input

  // Set the speed to maximum for pushing power
  MotorL.setSpeed(255);
  MotorR.setSpeed(255);
  
  // turn on motor
  MotorL.run(RELEASE);
  MotorR.run(RELEASE);
  
  delay(1000); // Initial delay
}

// main program loop
void loop() {
  distanceCm = getDistance(); // variable to store the distance measured by the sensor
   
  Serial.print("Distance: ");
  Serial.println(distanceCm); // print the distance that was measured

  // If object is within pushing distance, PUSH FORWARD AGGRESSIVELY
  if(distanceCm <= PUSH_DISTANCE && distanceCm > 0){
    Serial.println("OBJECT DETECTED - PUSHING!");
    pushForward();
  }
  // If no object detected nearby, search for objects
  else if(distanceCm > PUSH_DISTANCE || distanceCm == 0){
    searchForOpponent();
  }
}

// PUSH FORWARD AGGRESSIVELY
void pushForward() {
  Serial.println("PUSHING FORWARD!");
  MotorL.run(FORWARD);
  MotorR.run(FORWARD);
  
  // Continue pushing for set time or until object moves
  unsigned long pushStart = millis();
  while(millis() - pushStart < PUSH_TIME) {
    distanceCm = getDistance();
    if(distanceCm > PUSH_DISTANCE + 5) { // If object moves away
      Serial.println("Object moved - stopping push");
      break;
    }
    delay(100);
  }
}

// SEARCH FOR OPPONENT
void searchForOpponent() {
  Serial.println("Searching for opponent...");
  
  // Random search pattern: sometimes spin, sometimes move forward a bit
  int searchPattern = random(0, 3);
  
  switch(searchPattern) {
    case 0:
      // Spin right
      Serial.println("Spinning right");
      MotorL.run(FORWARD);
      MotorR.run(BACKWARD);
      break;
    case 1:
      // Spin left
      Serial.println("Spinning left");
      MotorL.run(BACKWARD);
      MotorR.run(FORWARD);
      break;
    case 2:
      // Move forward briefly
      Serial.println("Moving forward to search");
      MotorL.run(FORWARD);
      MotorR.run(FORWARD);
      break;
  }
  
  delay(300); // Search for 300ms then check again
}

// RETURNS THE DISTANCE MEASURED BY THE HC-SR04 DISTANCE SENSOR
int getDistance() {
  int echoTime;                   // variable to store the time it takes for a ping to bounce off an object
  int calculatedDistance;         // variable to store the distance calculated from the echo time
  
  // send out an ultrasonic pulse that's 10ms long
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10); 
  digitalWrite(trigPin, LOW);

  echoTime = pulseIn(echoPin, HIGH, 30000); // Timeout after 30ms (about 5m)
  
  if(echoTime == 0) {
    // No echo received - return 0 (no object detected)
    return 0;
  }
  
  calculatedDistance = echoTime / 58.26;  // calculate the distance of the object that reflected the pulse
  return calculatedDistance;              // send back the distance that was calculated
}
