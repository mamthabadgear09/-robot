// Two BTS7960 drivers with Arduino UNO
// Driver 1 -> Left side motors (paralleled)
// Driver 2 -> Right side motors (paralleled)

// Driver 1 (Left)
const int RPWM1 = 5; // PWM - forward (must be PWM pin)
const int LPWM1 = 6; // PWM - reverse (must be PWM pin)
const int REN1  = 7; // Enable (digital)
const int LEN1  = 8; // Enable (digital)

// Driver 2 (Right)
const int RPWM2 = 9;  // PWM - forward (must be PWM pin)
const int LPWM2 = 10; // PWM - reverse (must be PWM pin)
const int REN2  = 11; // Enable (digital)
const int LEN2  = 12; // Enable (digital)

void setup() {
  Serial.begin(9600);

  // Left driver pins
  pinMode(RPWM1, OUTPUT);
  pinMode(LPWM1, OUTPUT);
  pinMode(REN1, OUTPUT);
  pinMode(LEN1, OUTPUT);

  // Right driver pins
  pinMode(RPWM2, OUTPUT);
  pinMode(LPWM2, OUTPUT);
  pinMode(REN2, OUTPUT);
  pinMode(LEN2, OUTPUT);

  // Enable both drivers (active HIGH)
  digitalWrite(REN1, HIGH);
  digitalWrite(LEN1, HIGH);
  digitalWrite(REN2, HIGH);
  digitalWrite(LEN2, HIGH);

  // Ensure motors stopped initially
  analogWrite(RPWM1, 0);
  analogWrite(LPWM1, 0);
  analogWrite(RPWM2, 0);
  analogWrite(LPWM2, 0);
}

void driveLeft(int speed) {
  // speed range: -255 .. 255
  if (speed > 0) {
    analogWrite(RPWM1, speed);
    analogWrite(LPWM1, 0);
  } else if (speed < 0) {
    analogWrite(RPWM1, 0);
    analogWrite(LPWM1, -speed);
  } else {
    analogWrite(RPWM1, 0);
    analogWrite(LPWM1, 0);
  }
}

void driveRight(int speed) {
  // speed range: -255 .. 255
  if (speed > 0) {
    analogWrite(RPWM2, speed);
    analogWrite(LPWM2, 0);
  } else if (speed < 0) {
    analogWrite(RPWM2, 0);
    analogWrite(LPWM2, -speed);
  } else {
    analogWrite(RPWM2, 0);
    analogWrite(LPWM2, 0);
  }
}

void loop() {
  // Forward at half speed
  driveLeft(180);
  driveRight(180);
  delay(3000);

  // Stop
  driveLeft(0);
  driveRight(0);
  delay(1000);

  // Reverse at half speed
  driveLeft(-180);
  driveRight(-180);
  delay(3000);

  // Stop
  driveLeft(0);
  driveRight(0);
  delay(1000);

  // Spin in place: left reverse, right forward
  driveLeft(-200);
  driveRight(200);
  delay(1500);

  // Stop
  driveLeft(0);
  driveRight(0);
  delay(1000);
}