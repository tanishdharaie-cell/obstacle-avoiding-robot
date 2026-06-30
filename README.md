# 🤖 Obstacle Avoiding Robot with Telematics Feature

> An autonomous, ultrasonic-guided robot with real-time environmental telematics, fully designed and simulated using **Wokwi + PlatformIO** inside **VS Code** — no physical hardware required.

![Platform](https://img.shields.io/badge/platform-Arduino%20Uno-00979D?logo=arduino&logoColor=white)
![Simulator](https://img.shields.io/badge/simulator-Wokwi-orange)
![Toolchain](https://img.shields.io/badge/toolchain-PlatformIO-blue?logo=platformio&logoColor=white)
![IDE](https://img.shields.io/badge/IDE-VS%20Code-007ACC?logo=visualstudiocode&logoColor=white)
![Status](https://img.shields.io/badge/status-simulation%20verified-success)

---

## 📋 Table of Contents

- [Overview](#-overview)
- [Objectives](#-objectives)
- [Components Used](#-components-used)
- [Pin Configuration](#-pin-configuration)
- [System Architecture & Working](#-system-architecture--working)
  - [Obstacle Avoidance Logic](#obstacle-avoidance-logic)
  - [Telematics Feature](#telematics-feature)
  - [Motor Control Logic](#motor-control-logic)
- [Circuit Wiring](#-circuit-wiring)
- [Code Summary](#-code-summary)
- [Evidence of Functionality](#-evidence-of-functionality)
- [Sample Serial Output](#-sample-serial-output)
- [Results](#-results)
- [Conclusion](#-conclusion)
- [Future Enhancements](#-future-enhancements)
- [Project Metadata](#-project-metadata)

---

## 🧭 Overview

This repository contains the design, firmware, and simulation of an **Autonomous Obstacle Avoiding Robot** integrated with a **telematics data pipeline**. The robot combines two independent sensing subsystems running on a single Arduino Uno:

- An **HC-SR04 ultrasonic sensor** for real-time distance measurement and obstacle avoidance.
- A **DHT22 sensor** that continuously samples ambient temperature and humidity, streaming the readings to the serial monitor in a structured log format that emulates a real-world vehicle telematics feed.

The entire system — circuit, firmware, and runtime behavior — is built and validated through the **Wokwi simulator**, driven by **PlatformIO** inside **VS Code**, eliminating the need for physical components during development and testing.

---

## 🎯 Objectives

- Design an autonomous robot capable of detecting and avoiding obstacles in real time.
- Implement an environmental telematics layer using a DHT22 temperature and humidity sensor.
- Stream live sensor data through the serial monitor in a structured, log-style format.
- Simulate and validate the complete system end-to-end using Wokwi and PlatformIO inside VS Code.
- Demonstrate correct motor control behavior across forward, stop, and turn states.

---

## 🔩 Components Used

| Component | Quantity | Role in Project |
|---|---|---|
| Arduino Uno | 1 | Main microcontroller — executes all control logic |
| HC-SR04 Ultrasonic Sensor | 1 | Measures distance to obstacles |
| DHT22 Sensor | 1 | Reads temperature and humidity (telematics) |
| Servo Motor | 2 | Simulates left and right drive motors |
| Wokwi Simulator | — | Circuit and firmware simulation environment |
| PlatformIO | — | Compiles Arduino code to firmware inside VS Code |

---

## 🔌 Pin Configuration

| Component | Pin | Arduino Pin |
|---|---|---|
| HC-SR04 | TRIG | D9 |
| HC-SR04 | ECHO | D10 |
| HC-SR04 / DHT22 | VCC | 5V |
| HC-SR04 / DHT22 | GND | GND |
| DHT22 | DATA | D2 |
| Left Motor (Servo A) | PWM | D5 |
| Right Motor (Servo B) | PWM | D6 |

---

## ⚙️ System Architecture & Working


### Obstacle Avoidance Logic

The HC-SR04 fires a 10-microsecond ultrasonic pulse on every loop cycle. The echo return time is converted into a distance value using the standard speed-of-sound formula:
If the computed distance falls below the **30 cm threshold**, the robot executes the following sequence:

1. **Stop** for 300 ms
2. **Turn right** for 600 ms
3. **Resume forward movement**

### Telematics Feature

Every **5 loop cycles**, the DHT22 sensor samples temperature and humidity. Readings are written to the serial monitor in a structured log format, simulating a real-world telematics data stream that could later be transmitted to a remote dashboard or mobile app.

### Motor Control Logic

| Robot Action | Left Motor | Right Motor |
|---|---|---|
| Move Forward | `write(180)` | `write(0)` |
| Turn Right | `write(180)` | `write(180)` |
| Stop | `write(90)` | `write(90)` |

---

## 🔗 Circuit Wiring

| Wire Color | From | To | Signal |
|---|---|---|---|
| Red | HC-SR04 VCC | Arduino 5V | Power |
| Black | HC-SR04 GND | Arduino GND | Ground |
| Green | HC-SR04 TRIG | Arduino D9 | Trigger pulse |
| Yellow | HC-SR04 ECHO | Arduino D10 | Echo return |
| Red | DHT22 VCC | Arduino 5V | Power |
| Black | DHT22 GND | Arduino GND | Ground |
| Blue | DHT22 DATA | Arduino D2 | Sensor data |
| Orange | Servo A PWM | Arduino D5 | Left motor |
| Purple | Servo B PWM | Arduino D6 | Right motor |

---

## 🧠 Code Summary

### Libraries Used

- **`DHT.h`** — Adafruit DHT sensor library for temperature and humidity readings
- **`Servo.h`** — Arduino built-in library for servo motor control

### Key Functions

| Function | Purpose |
|---|---|
| `getDistance()` | Fires the HC-SR04 pulse and returns the measured distance in cm |
| `moveForward()` | Sets both servos to spin forward |
| `turnRight()` | Sets both servos to the same direction to execute a right turn |
| `stopMotors()` | Sets both servos to 90° — full stop |
| `loop()` | Main execution cycle — reads sensors, decides action, logs telematics |

---

## 🖥️ Evidence of Functionality

The simulation was executed and validated entirely within **Wokwi running inside VS Code via PlatformIO**, with the full circuit (Arduino Uno, HC-SR04, DHT22, and dual servo motors) active and the serial monitor streaming live telematics output throughout the run.

> *Fig 1: Wokwi Simulator running in VS Code — circuit active, serial monitor showing live output*

---

## 📡 Sample Serial Output

Captured directly from the Wokwi serial monitor during simulation:
---

## ✅ Results

- Robot successfully detects obstacles within the 30 cm threshold using the HC-SR04.
- Robot stops, turns right, and resumes forward movement upon detection, confirming correct state-machine behavior.
- DHT22 telematics data (temperature and humidity) prints reliably every 5 loop cycles.
- Both servo motors respond correctly to all movement commands (forward, turn, stop).
- Full simulation verified end-to-end in Wokwi inside VS Code.

---

## 🏁 Conclusion

The Obstacle Avoiding Robot with Telematics Feature was successfully designed, coded, and simulated. The project demonstrates core embedded systems concepts — autonomous navigation, real-time ultrasonic sensing, environmental monitoring, and telematics data logging — using an Arduino-based platform.

The Wokwi + PlatformIO + VS Code simulation pipeline provided a complete, realistic testing environment functionally equivalent to physical hardware testing. All components — HC-SR04, DHT22, and the dual servo motors — performed as expected, with live telematics output continuously visible on the serial monitor.

---

## 🚀 Future Enhancements

- [ ] Integrate an **HC-05 Bluetooth module** to transmit telematics data wirelessly to a mobile app
- [ ] Implement smarter navigation with left-turn logic to avoid dead-end traps
- [ ] Add **PWM-based speed control** using an L298N motor driver for real hardware deployment
- [ ] Mount the design on a physical chassis with real DC motors
- [ ] Add an LCD display for live on-board distance and temperature readout

---

## 📁 Project Metadata

| Field | Detail |
|---|---|
| **Project Title** | Obstacle Avoiding Robot with Telematics Feature |
| **Category** | Electronic and Electrical Project — Project Submission Report |
| **Simulation Platform** | Wokwi Simulator + PlatformIO + VS Code |
| **Submitted By** | Tanish Dharaie |
| **Submission Date** | 13 May 2026 |

---

<p align="center">Built and simulated entirely with Arduino, Wokwi, and PlatformIO — zero physical hardware required.</p>
