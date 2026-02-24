# Advanced IoT-Enabled Water Monitoring System

![Project Prototype](prototype.jpg)
> *Smart water quality and level monitoring system powered by IoT.*

---

## Overview
The **Advanced IoT-Enabled Water Monitoring System** is a real-time IoT-based solution that monitors critical water parameters such as **turbidity**, **flow rate**, and **water level**.  
It utilizes a **NodeMCU ESP8266** to collect sensor data, upload it to the **Blynk IoT Cloud**, and allow remote monitoring and control through smartphone or web interfaces.  

This project addresses water conservation challenges and ensures quality assurance while enabling automation and data-driven decisions.

---

## Hardware Components

| Component | Description |
|-----------|-------------|
| **NodeMCU ESP8266** | Microcontroller with Wi-Fi capability |
| **Turbidity Sensor** | Measures water cleanliness (NTU) |
| **Ultrasonic Sensor (HC-SR04)** | Measures water level |
| **Water Flow Sensor (YF-S201)** | Measures flow rate |
| **Proximity Sensor** | Detects water presence |
| **4-Channel Relay Module** | Controls devices remotely via Blynk |
| **Power Supply** | 5V DC for sensors and microcontroller |
| **Jumper Wires & Breadboard** | For circuit assembly |

---

## Features
- Real-time water quality, flow, and level monitoring  
- Remote data visualization using **Blynk IoT**  
- Automated sensor/device control via **relay module**  
- Alerts and live updates over Wi-Fi  
- Low-cost, scalable, and easy to build  

---

## Working Principle
- **Turbidity sensor** measures cleanliness.  
- **Flow sensor** tracks consumption rate.  
- **Ultrasonic sensor** measures tank water level.  
- **NodeMCU ESP8266** reads sensor values, uploads data to the Blynk Cloud, and enables relay-based automation.  

Potential extensions:
- Trigger alerts when:
  - Turbidity is high (poor quality)
  - Water level is critically low
  - No flow is detected

---

## Circuit Schematic
![Schematic Diagram](Schematic.jpg)


---

## Arduino Code
Code is available in this repository:  
 [NodeMCU_ESP8266_Code.ino](NodeMCU_ESP8266_Code.ino)

**Upload Steps:**
1. Open the `.ino` file in Arduino IDE  
2. Install required libraries:
   - ESP8266WiFi.h
   - BlynkSimpleEsp8266.h
   - HCSR04.h
3. Enter your Wi-Fi SSID, password, and **Blynk Auth Token** in the code.  
4. Connect NodeMCU via USB.  
5. Select:
   - Board: NodeMCU 1.0 (ESP-12E Module)  
   - Port: COMx  
6. Click **Upload**.

---

## Blynk App Setup
1. Install **Blynk IoT** from Play Store or App Store.  
2. Create a new template.  
3. Add widgets:
   - Gauge (Turbidity)
   - Graph (Flow Rate)
   - Level Indicator (Water level)
   - Switch (Relay control)  
4. Copy the **Auth Token** and paste it into your Arduino code.

---

## Prototype
![Prototype Image](prototype.jpg)  
Working hardware demo of the **Advanced IoT-Enabled Water Monitoring System**.

---









