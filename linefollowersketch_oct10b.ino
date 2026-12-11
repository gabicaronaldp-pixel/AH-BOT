// =======================
// IR Sensors
// =======================
#define LEFT_SENSOR   A3
#define CENTER_SENSOR A4
#define RIGHT_SENSOR  A5

// =======================
// L298P Motor Pins
// =======================
// Motor A (Left)
#define ENA 3
#define IN1 12
#define IN2 13

// Motor B (Right)
#define ENB 11
#define IN3 8
#define IN4 9

int threshold = 400;

// Speed control
int fastSpeed     = 200;
int turnSpeed     = 140;
int hardTurnSpeed = 110;

void setup() {

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(LEFT_SENSOR, INPUT);
  pinMode(CENTER_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  Serial.begin(9600);
}

// =======================
// MOTOR FUNCTIONS
// =======================
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, fastSpeed);
  analogWrite(ENB, fastSpeed);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, turnSpeed);
  analogWrite(ENB, turnSpeed);
}

void hardLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, hardTurnSpeed);
  analogWrite(ENB, hardTurnSpeed);
}

void hardRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, hardTurnSpeed);
  analogWrite(ENB, hardTurnSpeed);
}

void stopMotors() {
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// =======================
// MAIN LOOP
// =======================
void loop() {

  bool left   = analogRead(LEFT_SENSOR)   <= threshold;
  bool center = analogRead(CENTER_SENSOR) <= threshold;
  bool right  = analogRead(RIGHT_SENSOR)  <= threshold;

  // ❌ ✅ ❌ → Forward
  if (!left && center && !right) {
    forward();
  }

  // ✅ ✅ ❌ → Slow Left Turn
  else if (left && center && !right) {
    turnLeft();
  }

  // ❌ ✅ ✅ → Slow Right Turn
  else if (!left && center && right) {
    turnRight();
  }

  // ✅ ✅ ✅ → Forward
  else if (left && center && right) {
    forward();
  }

  // ✅ ❌ ❌ → Hard Left
  else if (left && !center && !right) {
    hardLeft();
  }

  // ❌ ❌ ✅ → Hard Right
  else if (!left && !center && right) {
    hardRight();
  }

  // ❌ ❌ ❌ → Stop
  else {
    stopMotors();
  }
}