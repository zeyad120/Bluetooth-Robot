1const int leftIR  = 2;
const int rightIR = 3;

const int ENA = 6;
const int ENB = 11;
const int IN1 = 10;
const int IN2 = 9;
const int IN3 = 8;
const int IN4 = 7;

char command;
bool autoMode = false;

void setup() {
  pinMode(leftIR, INPUT);
  pinMode(rightIR, INPUT);

  pinMode(ENA, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  Serial.begin(9600); // Bluetooth
}

void loop() {

  if (Serial.available()) {
    command = Serial.read();

    if (command == 'A') autoMode = true;
    if (command == 'M') autoMode = false;

    if (!autoMode) {
      if (command == 'F') moveForward();
      else if (command == 'B') moveBackward();
      else if (command == 'L') turnLeft();
      else if (command == 'R') turnRight();
      else if (command == 'S') stopMotors();
    }
  }

  // =======================
  // Auto Mode (Line Follower)
  // =======================
  if (autoMode) {
    int leftSensor  = digitalRead(leftIR);
    int rightSensor = digitalRead(rightIR);

    if (leftSensor == HIGH && rightSensor == HIGH) {
      stopMotors();
    } 
    else if (leftSensor == LOW && rightSensor == HIGH) {
      turnLeft();
    } 
    else if (leftSensor == HIGH && rightSensor == LOW) {
      turnRight();
    } 
    else {
      moveForward();
    }
  }
}

// =======================
// Motor Functions
// =======================

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 120);
  analogWrite(ENB, 120);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 120);
  analogWrite(ENB, 120);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  analogWrite(ENA, 150);
  analogWrite(ENB, 150);
}

void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}