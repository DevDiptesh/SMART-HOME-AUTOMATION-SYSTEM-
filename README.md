# SMART-HOME-AUTOMATION-SYSTEM-
# 🏠 Smart Home Automation System using ESP Microcontroller

> A multi-functional IoT-based Smart Home Automation System developed using an **ESP8266 (NodeMCU ESP-12E)** as part of the **IoT & Robotics Internship** at **LaunchED Global**.

![GitHub](https://img.shields.io/badge/Platform-ESP8266-blue)
![Language](https://img.shields.io/badge/Language-Embedded%20C-green)
![IDE](https://img.shields.io/badge/IDE-Arduino%20IDE-orange)
![Status](https://img.shields.io/badge/Project-Completed-success)

---

## 📖 Overview

This project demonstrates a **Smart Home Automation System** capable of automating household appliances and improving home security using an ESP Microcontroller.

The system integrates **five independent modules** into a single embedded application and continuously monitors environmental conditions using sensors. Depending on the sensor inputs, the controller automatically operates LEDs, a buzzer, and a door control mechanism.

The complete system was first designed and tested using the **Wokwi Simulator** before being implemented on actual hardware.

---

## 🎯 Objectives

- Automate basic home appliances.
- Improve household security.
- Learn Embedded Systems and IoT concepts.
- Interface multiple sensors with a microcontroller.
- Develop a single integrated automation system.

---

# ✨ Features

### 🌡️ Temperature Based Fan Control
- Monitors temperature using an NTC Thermistor Module.
- Turns ON the Fan (LED) automatically when temperature exceeds the threshold.
- Activates the buzzer for 2 seconds.
- Prints Fan ON/OFF status on the Serial Monitor.

### 💡 Automatic Lighting System
- Uses an LDR Module to detect ambient light.
- Automatically turns ON the house light during darkness.
- Automatically turns OFF the light during bright conditions.
- Prints light status only when the LED state changes.

### 🚨 Intruder Alert System
- Uses an HW-870 IR Obstacle Detection Sensor.
- When Security Mode is OFF:
  - Detects an object/person.
  - Turns ON the Intruder LED.
  - Gives a single buzzer beep.

### 🔔 Smart Door Control
- Uses a push button as a Doorbell.
- Generates a triple-beep doorbell sound.
- Turns ON the Welcome LED.
- Controls a Servo Motor to simulate door opening and closing.

### 🔒 Security Mode
- Separate push button enables/disables Security Mode.
- When enabled:
  - IR Sensor continuously monitors the entrance.
  - LED flashes continuously.
  - Buzzer sounds continuously.
  - Serial Monitor prints:
    - Motion Detected
    - No Motion

---

# 🛠 Hardware Components

| Component | Quantity |
|-----------|----------|
| NodeMCU ESP-12E (ESP8266) | 1 |
| NTC Thermistor Module (KY-028) | 1 |
| LDR Sensor Module | 1 |
| HW-870 IR Obstacle Detection Sensor | 1 |
| SG90 Servo Motor | 1 |
| Active Buzzer | 1 |
| LEDs | 4 |
| Push Buttons | 2 |
| 220Ω Resistors | 4 |
| Breadboard | 1 |
| Jumper Wires | As Required |

---

# 💻 Software Used

- Arduino IDE
- Embedded C
- Wokwi Simulator

---

# 🔌 Pin Connections

| Component | ESP8266 Pin |
|------------|-------------|
| Thermistor DO | D0 |
| Fan LED | D1 |
| LDR AO | A0 |
| House LED | D2 |
| Intruder/Security LED | D3 |
| Welcome LED | D4 |
| IR Sensor | D5 |
| Servo Motor | D6 |
| Doorbell Button | D7 |
| Security Button | RX (GPIO3) |
| Active Buzzer | D8 |

---

# 🧠 Working Principle

The ESP8266 continuously reads all connected sensors and buttons.

Based on the sensor values:

- Temperature controls the fan.
- Ambient light controls house lighting.
- IR Sensor detects intrusion.
- Doorbell button opens the door and rings the bell.
- Security Mode provides continuous monitoring and alarm.

A **Master Buzzer Logic** is implemented so that multiple modules can safely share a single buzzer without conflict.

---

# 🖥 Serial Monitor Messages

```text
Smart Home Automation System Ready

High Temperature Detected -> Fan ON
Temperature Normal -> Fan OFF

Darkness Detected -> House Lights ON
Bright Light Detected -> House Lights OFF

Doorbell Pressed -> Opening Door
Door Closed

Security Mode: ON
Motion Detected
No Motion

Security Mode: OFF
