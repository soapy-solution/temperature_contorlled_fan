# 🌬️ Automatic Temperature-Based Fan Control System

## 📌 Project Overview
This project is an **automatic fan control system** using **Arduino** and a **DHT11 temperature sensor**.  
The fan is turned **ON or OFF automatically** based on the surrounding temperature, and system status is displayed on the **Serial Monitor**.

---

## ⚙️ Components Used
- Arduino Uno / Nano
- DHT11 Temperature Sensor
- Relay Module / Transistor
- DC Fan
- Jumper Wires
- Breadboard (optional)

---

## 🔌 Pin Configuration

| Component | Arduino Pin |
|---------|-------------|
| DHT11 Data | D6 |
| Fan Control | D7 |
| DHT11 VCC | 5V |
| DHT11 GND | GND |

---

## 🌡️ Temperature Control Logic

| Temperature Range | Fan State |
|------------------|-----------|
| Below 18°C | OFF |
| 18°C – 25°C | ON (Normal Mode) |
| 25°C – 35°C | ON (Cooling Mode) |
| Above 35°C | Overheat Protection |

---

## 🧠 Features
- Automatic temperature-based fan control
- Overheat protection mode
- Sensor failure handling
- Non-blocking timing using `millis()`
- Detailed Serial Monitor logging

---

## 🖥️ Serial Monitor Output
Displays:
- Current temperature
- Fan status
- Environment condition
- System timestamp

---

## 📚 Libraries Required
- DHT Sensor Library (Adafruit)
- Adafruit Unified Sensor

---

## 🚀 How to Run
1. Connect hardware as per pin configuration
2. Install required libraries
3. Upload the code to Arduino
4. Open Serial Monitor
5. Set baud rate to **9600**

---

## ⚠️ Safety Precautions
- Do not connect fan directly to Arduino
- Use relay or transistor for fan control
- Ensure proper power supply

---

## 📈 Future Enhancements
- LCD display
- Humidity-based control
- PWM speed control
- IoT integration

---

## 👨‍💻 Author
**Sashank**
