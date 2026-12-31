/*
  Arduino Rover Prototype — drivetrain test
  Kaleb Azene, October 2026 build

  Reconstructed from the documented pin map and bench-test settings
  (the original sketch file was not recovered).

  Hardware:
    Arduino UNO R4 Minima
    TB6612FNG dual motor driver
    2x geared DC motors on a 2WD chassis
    4xAA battery pack for motor power (VM), Arduino 5V for logic (VCC),
    shared ground.

  Behavior: forward 2s -> stop 1s -> reverse 2s -> stop 1s, repeating.
  Test speed PWM 150, matching the bench notes.

  Note: Motor B is intentionally reversed in software. The motors face
  opposite directions on the chassis, so opposite electrical direction
  settings produce the same vehicle travel direction.
*/

// Motor A (TB6612FNG channel A)
const int AIN1 = 2;
const int AIN2 = 3;
const int PWMA = 5;

// Motor B (TB6612FNG channel B)
const int BIN1 = 7;
const int BIN2 = 8;
const int PWMB = 6;

// Driver enable
const int STBY = 4;

const int DRIVE_SPEED = 150;  // PWM value used in bench testing

void setMotorA(bool forward, int speed) {
  digitalWrite(AIN1, forward ? HIGH : LOW);
  digitalWrite(AIN2, forward ? LOW : HIGH);
  analogWrite(PWMA, speed);
}

void setMotorB(bool forward, int speed) {
  // Reversed relative to Motor A: see note above.
  digitalWrite(BIN1, forward ? LOW : HIGH);
  digitalWrite(BIN2, forward ? HIGH : LOW);
  analogWrite(PWMB, speed);
}

void driveForward(int speed) {
  setMotorA(true, speed);
  setMotorB(true, speed);
}

void driveReverse(int speed) {
  setMotorA(false, speed);
  setMotorB(false, speed);
}

void stopMotors() {
  analogWrite(PWMA, 0);
  analogWrite(PWMB, 0);
  digitalWrite(AIN1, LOW);
  digitalWrite(AIN2, LOW);
  digitalWrite(BIN1, LOW);
  digitalWrite(BIN2, LOW);
}

void setup() {
  pinMode(AIN1, OUTPUT);
  pinMode(AIN2, OUTPUT);
  pinMode(PWMA, OUTPUT);
  pinMode(BIN1, OUTPUT);
  pinMode(BIN2, OUTPUT);
  pinMode(PWMB, OUTPUT);
  pinMode(STBY, OUTPUT);

  digitalWrite(STBY, HIGH);  // enable the motor driver
  stopMotors();
}

void loop() {
  driveForward(DRIVE_SPEED);
  delay(2000);

  stopMotors();
  delay(1000);

  driveReverse(DRIVE_SPEED);
  delay(2000);

  stopMotors();
  delay(1000);
}
