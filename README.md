# 📶 Wi-Fi Signal Strength Mapper using ESP32

A low-cost IoT-based **Wi-Fi Signal Strength Mapper** developed using an **ESP32**. The device scans nearby Wi-Fi networks, measures their signal strength using RSSI, calculates an estimated signal quality, and displays the results on a **0.96-inch OLED display**.

---

## 📌 Project Overview

Wi-Fi signal strength varies depending on distance, walls, obstacles, and wireless interference.

This project uses the built-in Wi-Fi capability of the ESP32 to scan nearby wireless networks and determine their signal strength. The strongest detected network is identified and its information is displayed on the OLED display and Serial Monitor.

The device can be used to identify areas with strong and weak Wi-Fi coverage.

---

## ✨ Features

- 📡 Scans nearby Wi-Fi networks
- 📶 Measures Wi-Fi signal strength using RSSI
- 📊 Calculates estimated signal quality
- 🔎 Identifies the strongest Wi-Fi network
- 📺 Displays information on an OLED
- 🔄 Automatically refreshes the scan
- 📡 Displays Wi-Fi channel information
- 🔐 Detects Wi-Fi security type
- 💻 Provides Serial Monitor output
- 🔋 Can be powered using a power bank

---

## 🛠️ Hardware Components

| Component | Quantity |
|---|---:|
| ESP32 Development Board | 1 |
| 0.96-inch I2C OLED Display | 1 |
| Breadboard | 1 |
| Jumper Wires | As required |
| USB Cable | 1 |


---

## 💻 Software Requirements

- Arduino IDE
- ESP32 Board Package
- Adafruit GFX Library
- Adafruit SSD1306 Library

---

## 🔌 Circuit Connections

### OLED → ESP32

| OLED Pin | ESP32 Pin |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SDA | GPIO 21 |
| SCL | GPIO 22 |

The OLED communicates with the ESP32 using the **I2C communication protocol**.

---

## ⚙️ Working Principle

The project works in the following sequence:

1. ESP32 is powered on.
2. ESP32 initializes its Wi-Fi interface.
3. Nearby Wi-Fi networks are scanned.
4. RSSI values are collected for the detected networks.
5. The network with the strongest signal is identified.
6. The RSSI value is converted into an estimated signal-quality percentage.
7. Wi-Fi information is displayed on the OLED and Serial Monitor.
8. The scanning process repeats automatically.


## 📊 RSSI and Signal Quality

RSSI stands for **Received Signal Strength Indicator**.

It represents the strength of the received wireless signal and is measured in **dBm**.

RSSI values are generally negative. A value closer to **0 dBm** indicates a stronger signal.

| RSSI Range | Signal Status |
|------------|---------------|
| -50 dBm or higher | Excellent |
| -51 to -60 dBm | Very Good |
| -61 to -70 dBm | Good |
| -71 to -80 dBm | Fair |
| Below -80 dBm | Weak |

## 📊 Example Output

Serial Monitor
WiFi Mapper
----------------
SSID: Airtel_yadu

RSSI: -68 dBm

Quality: 64%

Good

OLED Screen Output
================================
Wi-Fi Signal Strength Mapper
================================

SSID            : Airtel_yadu_8068
RSSI            : -68 dBm
Signal Quality  : 64%
Status          : GOOD
Channel         : 6
Networks Found  : 41

================================


### Data Flow
  
   Nearby Wi-Fi Networks
                 ↓
          ESP32 Wi-Fi Scanner
                 ↓
           RSSI Measurement
                 ↓
       Strongest Network Selection
                 ↓
       Signal Quality Calculation
                 ↓
       ┌────────────────────────┐
       ↓                        ↓
   OLED Display            Serial Monitor

