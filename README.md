# BikeLeanGuard – Motorcycle Lean Angle Safety System

BikeLeanGuard is an ESP32-based motorcycle safety monitoring system that continuously measures the lean angle of a motorcycle using an MPU6050 IMU (Inertial Measurement Unit). The system provides real-time visual and audible warnings whenever unsafe leaning conditions are detected.

The project uses sensor fusion through a complementary filter to combine accelerometer and gyroscope data, resulting in stable and accurate lean angle estimation.

---

## Features

- Real-time lean angle monitoring
- MPU6050 accelerometer and gyroscope integration
- Complementary filter for sensor fusion
- Three-level risk indication using LEDs
- Audible warning system using buzzer
- Low-cost and compact design
- Suitable for educational and embedded systems projects

---

## Hardware Requirements

- ESP32 Development Board
- MPU6050 IMU Sensor
- Active Buzzer
- Green LED
- Yellow LED
- Red LED
- 3 × 220Ω Resistors
- Breadboard
- Jumper Wires

---

## Circuit Connections

### MPU6050 → ESP32

| MPU6050 Pin | ESP32 Pin |
|-------------|-----------|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

### LEDs → ESP32

| Component | ESP32 Pin |
|-----------|-----------|
| Green LED | GPIO 25 |
| Yellow LED | GPIO 26 |
| Red LED | GPIO 27 |

Connection for each LED:

GPIO → 220Ω Resistor → LED Anode (+)

LED Cathode (-) → GND

### Buzzer → ESP32

| Buzzer Pin | ESP32 Pin |
|------------|-----------|
| Positive (+) | GPIO 18 |
| Negative (-) | GND |

---

## Working Principle

### 1. Sensor Data Acquisition

The MPU6050 continuously measures:

- Linear acceleration (Accelerometer)
- Angular velocity (Gyroscope)

The ESP32 reads this data through the I2C interface.

### 2. Roll Angle Calculation

Accelerometer-based roll angle:

```
Roll = atan2(Ay, sqrt(Ax² + Az²))
```

### 3. Gyroscope Integration

Gyroscope angular velocity:

```
GyroX = gx / 131.0
```

Angular displacement:

```
Angle = Angular Velocity × Time
```

### 4. Complementary Filter

The accelerometer and gyroscope are fused using:

```
Angle = α(Angle + Gyro × dt) + (1 − α)(Accelerometer Angle)
```

Where:

```
α = 0.96
```

This gives:

- 96% weight to gyroscope data
- 4% weight to accelerometer data

Benefits:

- Smooth measurements
- Reduced vibration noise
- Drift correction
- Improved stability

---

## Risk Levels

| Lean Angle | Status | LED | Buzzer |
|------------|--------|------|---------|
| < 20° | Safe | Green | OFF |
| 20° – 35° | Moderate Risk | Yellow | Slow Beep |
| 35° – 50° | High Risk | Red | Fast Beep |
| > 50° | Extreme Risk | All LEDs ON | Continuous Alarm |

---

## Software Requirements

### Arduino IDE

Install:

- ESP32 Board Package
- MPU6050 Library
- Wire Library

### Board Settings

```
Board: ESP32 Dev Module
Baud Rate: 115200
```

---

## Required Libraries

```cpp
#include <Wire.h>
#include <MPU6050.h>
```

---

## Pin Configuration

```cpp
#define BUZZER 18

#define GREEN_LED 25
#define YELLOW_LED 26
#define RED_LED 27

Wire.begin(21, 22);   // SDA, SCL
```

---

## Sample Serial Output

```
MPU6050 Connected

Roll Angle: 4.82
Roll Angle: 15.67
Roll Angle: 28.13
Roll Angle: 41.55
```

---

## Project Workflow

```
MPU6050
   │
   ▼
Read Accelerometer Data
   │
   ▼
Read Gyroscope Data
   │
   ▼
Calculate Roll Angle
   │
   ▼
Apply Complementary Filter
   │
   ▼
Determine Risk Level
   │
   ▼
Activate LEDs and Buzzer
```

---

## Applications

- Motorcycle safety systems
- Lean angle monitoring
- Rider assistance systems
- Educational embedded projects
- IMU sensor fusion learning
- Real-time tilt detection

---

## Future Enhancements

- OLED display for live lean angle visualization
- Servo-based lean angle gauge
- Bluetooth monitoring
- Mobile application integration
- GPS tracking
- Cloud-based ride analytics
- Accident detection and emergency alerts

---

## Project Structure

```
BikeLeanGuard/
│
├── BikeLeanGuard.ino
├── README.md

```

---

## Authors

**Ishita Shivhare**

**BikeLeanGuard – Motorcycle Lean Angle Safety System**

Built using ESP32 and MPU6050 to provide a low-cost, real-time motorcycle lean angle monitoring and rider warning system.
