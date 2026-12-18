// Self-balancing two-wheeled robot
// PID control loop running at 200 Hz on an Arduino Leonardo

// PID gains (Tyreus-Luyben tuning)
float Kp = 60.0;
float Ki = 5.0;
float Kd = 1.7;

// Raw IMU reading (0-1023) when the robot is upright, found by testing
int balance_point = 562;

// PID variables
float error = 0, integral = 0, derivative = 0, prevError = 0;
float dt;

// Timing
unsigned long lastMicros = 0;
const unsigned long LOOP_INTERVAL = 5000;  // microseconds, 200 Hz
unsigned long lastPrint = 0;

// Motor driver pins (L293B)
#define ENA 9
#define IN1 7
#define IN2 8
#define ENB 10
#define IN3 12
#define IN4 13

// Release both motors so they coast
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  analogWrite(ENA, 0);
  analogWrite(ENB, 0);
}

// Positive pwm drives forward, negative drives backward, zero coasts
void setBothMotors(int pwm) {
  if (pwm > 0) {
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW);
    digitalWrite(IN3, HIGH);
    digitalWrite(IN4, LOW);
    analogWrite(ENA, constrain(pwm, 0, 255));
    analogWrite(ENB, constrain(pwm, 0, 255));
  } else if (pwm < 0) {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, HIGH);
    digitalWrite(IN3, LOW);
    digitalWrite(IN4, HIGH);
    analogWrite(ENA, constrain(-pwm, 0, 255));
    analogWrite(ENB, constrain(-pwm, 0, 255));
  } else {
    stopMotors();
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(ENA, OUTPUT);
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(ENB, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  lastMicros = micros();
}

void loop() {
  // Wait until the next 5 ms step
  unsigned long nowMicros = micros();
  if (nowMicros - lastMicros < LOOP_INTERVAL) return;
  dt = (nowMicros - lastMicros) * 1e-6;
  lastMicros += LOOP_INTERVAL;

  // Read tilt from the IMU board
  int raw = analogRead(A1);

  // PID
  error = raw - balance_point;
  integral += error * dt;
  integral = constrain(integral, -50, 50);  // limit integral windup
  derivative = (error - prevError) / dt;
  prevError = error;
  float output = Kp * error + Ki * integral + Kd * derivative;

  // Convert to a motor command
  int speed = constrain(abs(output), 0, 255);
  if (output > 0) {
    setBothMotors(speed);
  } else if (output < 0) {
    setBothMotors(-speed);
  } else {
    stopMotors();
  }

  // Failsafe: the robot has fallen over
  if (abs(error) > 300) {
    stopMotors();
  }

  // Debug output at 20 Hz
  if (millis() - lastPrint >= 50) {
    lastPrint = millis();
    Serial.print("raw:");
    Serial.print(raw);
    Serial.print("\tout:");
    Serial.print(output);
    Serial.print("\tspd:");
    Serial.print(speed);
    Serial.print("\tdt:");
    Serial.println(dt, 6);
  }
}
