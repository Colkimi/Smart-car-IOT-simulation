
// ===================================
// ESP32 AUTONOMOUS ROBOT CAR
// Obstacle Avoidance
// ===================================

// L298N motor driver pins (matches your wiring)
const int ENA = 14;
const int IN1 = 27;
const int IN2 = 26;

const int ENB = 12;
const int IN3 = 25;
const int IN4 = 33;

// Ultrasonic sensor pins
const int TRIG = 5;
const int ECHO = 18;

// Configuration
const int STOP_DISTANCE = 25;  // cm
const int SPEED = 180;         // 0 - 255

// Control one motor
void motor(int enablePin, int pinA,
           int pinB, int speed) {

  if (speed > 0) {
    digitalWrite(pinA, HIGH);
    digitalWrite(pinB, LOW);
  }
  else if (speed < 0) {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, HIGH);
  }
  else {
    digitalWrite(pinA, LOW);
    digitalWrite(pinB, LOW);
  }

  analogWrite(enablePin, abs(speed));
}

// Control both motors
void drive(int leftSpeed, int rightSpeed) {

  motor(ENA, IN1, IN2, leftSpeed);
  motor(ENB, IN3, IN4, rightSpeed);
}

void stopCar() {
  drive(0, 0);
}

void forward() {
  drive(SPEED, SPEED);
}

void reverseCar() {
  drive(-SPEED, -SPEED);
}

void turnRight() {
  drive(SPEED, -SPEED);
}

// Read ultrasonic distance
float readDistance() {

  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);

  digitalWrite(TRIG, LOW);

  unsigned long duration =
      pulseIn(ECHO, HIGH, 30000);

  if (duration == 0) {
    return 0;
  }

  return duration * 0.0343 / 2;
}

void setup() {

  Serial.begin(115200);

  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);

  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  stopCar();

  Serial.println("ESP32 SMART CAR READY");

  delay(1000);
}

void loop() {

  float distance = readDistance();

  Serial.print("Distance: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance > 0 &&
      distance < STOP_DISTANCE) {

    Serial.println("OBSTACLE DETECTED!");

    stopCar();
    delay(200);

    Serial.println("Reversing...");
    reverseCar();
    delay(400);

    stopCar();
    delay(150);

    Serial.println("Turning right...");
    turnRight();
    delay(450);

    stopCar();
    delay(150);

  } else {

    Serial.println("Path clear. Moving forward.");
    forward();
  }

  delay(60);
}
