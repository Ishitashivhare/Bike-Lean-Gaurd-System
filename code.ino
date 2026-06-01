#include <Wire.h>
#include <MPU6050.h>

MPU6050 mpu;

// LED Pins
#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27

// Buzzer Pin
#define BUZZER 18

// Variables
int16_t ax, ay, az;
int16_t gx, gy, gz;

float accelRoll;
float gyroRoll;
float rollAngle = 0;

float dt;
unsigned long previousTime;

const float alpha = 0.96;

void setup() {

  Serial.begin(115200);

  Wire.begin(21, 22);

  mpu.initialize();

  if (mpu.testConnection()) {
    Serial.println("MPU6050 Connected");
  } else {
    Serial.println("MPU6050 Connection Failed");
  }

  pinMode(GREEN_LED, OUTPUT);
  pinMode(YELLOW_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);

  pinMode(BUZZER, OUTPUT);

  previousTime = millis();
}

void loop() {

  // Time calculation
  unsigned long currentTime = millis();
  dt = (currentTime - previousTime) / 1000.0;
  previousTime = currentTime;

  // Read MPU6050 data
  mpu.getMotion6(&ax, &ay, &az, &gx, &gy, &gz);

  // Convert accelerometer values
  float Ax = ax / 16384.0;
  float Ay = ay / 16384.0;
  float Az = az / 16384.0;

  // Convert gyroscope values
  float GyroX = gx / 131.0;

  // Accelerometer Roll Calculation
  accelRoll = atan2(Ay, sqrt(Ax * Ax + Az * Az)) * 180 / PI;

  // Gyroscope integration
  gyroRoll = rollAngle + GyroX * dt;

  // Complementary Filter
  rollAngle = alpha * gyroRoll + (1 - alpha) * accelRoll;

  Serial.print("Roll Angle: ");
  Serial.println(rollAngle);

  float angle = abs(rollAngle);

  // SAFE
  if (angle < 20) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, LOW);

    digitalWrite(BUZZER, LOW);
  }

  // MODERATE
  else if (angle >= 20 && angle < 35) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, LOW);

    digitalWrite(BUZZER, HIGH);
    delay(250);
    digitalWrite(BUZZER, LOW);
    delay(250);
  }

  // HIGH RISK
  else if (angle >= 35 && angle < 50) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(YELLOW_LED, LOW);
    digitalWrite(RED_LED, HIGH);

    digitalWrite(BUZZER, HIGH);
    delay(100);
    digitalWrite(BUZZER, LOW);
    delay(100);
  }

  // EXTREME
  else {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(YELLOW_LED, HIGH);
    digitalWrite(RED_LED, HIGH);

    digitalWrite(BUZZER, HIGH);
  }

  delay(10);
}
