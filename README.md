# 🌧️ Smart Rainwater Harvesting & Reuse System

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge&logo=espressif" />
  <img src="https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge&logo=cplusplus" />
  <img src="https://img.shields.io/badge/IDE-Arduino-00979D?style=for-the-badge&logo=arduino" />
  <img src="https://img.shields.io/badge/IoT-Blynk-23C48E?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Status-Working%20Prototype-success?style=for-the-badge" />
</p>

<p align="center">
  An ESP32-based IoT system that collects rainwater, monitors water levels, checks TDS readings, and automatically decides whether to reuse or drain the stored water.
</p>

<p align="center">
  <img src="images/project_img.jpeg" width="75%" alt="Smart Rainwater Harvesting Project" />
</p>

---

## 📑 Table of Contents

- [🌟 Overview](#-overview)
- [✨ Features](#-features)
- [📸 Project Gallery](#-project-gallery)
- [🏗️ Repository Structure](#️-repository-structure)
- [🧰 Hardware Components](#-hardware-components)
- [🔌 Circuit Connections](#-circuit-connections)
- [⚙️ Working Principle](#️-working-principle)
- [🔄 System Flowcharts](#-system-flowcharts)
- [🧠 State Machine](#-state-machine)
- [💻 Software Requirements](#-software-requirements)
- [🚀 Installation & Setup](#-installation--setup)
- [📱 Local Web Dashboard](#-local-web-dashboard)
- [☁️ Blynk IoT Integration](#️-blynk-iot-integration)
- [📊 Calibration & Configuration](#-calibration--configuration)
- [🧪 Troubleshooting](#-troubleshooting)
- [🎯 Learning Outcomes](#-learning-outcomes)
- [🔮 Future Improvements](#-future-improvements)
- [⚠️ Safety & Disclaimer](#️-safety--disclaimer)
- [📜 License](#-license)

---

## 🌟 Overview

Water conservation is becoming increasingly important. Rainwater harvesting provides a practical way to collect and reuse rainwater instead of allowing it to go to waste.

The **Smart Rainwater Harvesting & Reuse System** is an IoT-based prototype developed using an ESP32 microcontroller.

It monitors the stored water level using an ultrasonic sensor and evaluates the water's Total Dissolved Solids (TDS) reading.

Based on the measured TDS value, the system automatically decides whether the stored water should be sent for reuse or drained.

The project also provides:

- 📟 OLED display for real-time monitoring.
- 🌐 Local web dashboard for monitoring and control.
- ☁️ Blynk IoT integration for remote monitoring.
- 🤖 Automatic and manual operating modes.
- 🚨 LED and buzzer alerts.

The goal is to demonstrate how embedded systems, sensors, automation and IoT can work together to support water conservation.

## ✨ Features

| Feature | Description |
|---|---|
| 💧 Water Level Monitoring | Measures water level using an ultrasonic sensor. |
| 🧪 TDS Monitoring | Measures dissolved-solids readings in stored water. |
| 🤖 Automatic Decision Making | Selects reuse or drainage based on the TDS threshold. |
| 🚰 Pump Automation | Controls the water pump using a relay. |
| 🔄 Automatic Drainage | Controls a drain gate using a servo motor. |
| 📟 OLED Display | Displays live sensor readings and system status. |
| 🌐 Local Web Dashboard | Provides browser-based monitoring and manual controls. |
| ☁️ Blynk Integration | Enables IoT monitoring and control. |
| 🔴🟢 LED Indicators | Indicates drainage and reuse states. |
| 🔔 Buzzer Alerts | Provides audible notifications. |
| 🎛️ Dual Operating Modes | Supports automatic and manual operation. |
| ⚙️ Adjustable Calibration | Allows configuration for different tank dimensions. |

## 📸 Project Gallery

### 🖥️ OLED Display

<p align="center">
  <img src="images/display_img.jpeg" width="70%" alt="OLED Display" />
</p>

Displays important system information, including water level, distance, TDS reading, pump status, drain status and operating state.

### 🔌 ESP32 Hardware Setup

<p align="center">
  <img src="images/esp32_setup.jpg" width="70%" alt="ESP32 Hardware Setup" />
</p>

The ESP32 acts as the central controller, collecting sensor readings and controlling the connected hardware.

### 🌧️ Complete Project

<p align="center">
  <img src="images/project_img.jpeg" width="70%" alt="Complete Rainwater Harvesting Project" />
</p>

---

## 🏗️ Repository Structure

The repository is organized into separate folders for source code, documentation and project images.

```text
Smart-Rainwater-Harvesting/
│
├── docs/
│   └── project_report.pdf
│
├── images/
│   ├── display_img.jpeg
│   ├── esp32_setup.jpg
│   └── project_img.jpeg
│
├── Smart_Rainwater_Harvesting.ino
├── LICENSE
└── README.md
```

### 📂 Folder Description

| File / Folder | Purpose |
|---|---|
| `docs/` | Contains project documentation and report. |
| `project_report.pdf` | Detailed project report. |
| `images/` | Contains project photographs and display images. |
| `display_img.jpeg` | OLED display photograph. |
| `esp32_setup.jpg` | ESP32 hardware setup photograph. |
| `project_img.jpeg` | Complete project photograph. |
| `Smart_Rainwater_Harvesting.ino` | Main Arduino source code. |
| `LICENSE` | Project licensing information. |
| `README.md` | Main project documentation. |

📄 **[View Project Report](docs/project_report.pdf)**

---

## 🧰 Hardware Components

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 1 | Main microcontroller |
| HC-SR04 Ultrasonic Sensor | 1 | Water-level measurement |
| TDS Sensor Module | 1 | Dissolved-solids measurement |
| 5V DC Water Pump | 1 | Water reuse mechanism |
| 5V Relay Module | 1 | Pump switching |
| Servo Motor | 1 | Drain gate control |
| SSD1306 OLED (128×64) | 1 | System information display |
| Buzzer | 1 | Audible alerts |
| Red LED | 1 | Drainage indicator |
| Green LED | 1 | Reuse indicator |
| Resistors | As required | Circuit protection |
| External Power Supply | As required | Pump and servo power |
| Breadboard & Jumper Wires | As required | Circuit connections |
| Water Tank & Pipes | As required | Water collection and movement |

---

## 🔌 Circuit Connections

The following table shows the ESP32 GPIO assignments used in the project.

| Component | Component Pin | ESP32 GPIO |
|---|---|---|
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| Ultrasonic Sensor | TRIG | GPIO 5 |
| Ultrasonic Sensor | ECHO | GPIO 18 |
| TDS Sensor | Analog Output | GPIO 35 |
| Relay Module | IN | GPIO 33 |
| Servo Motor | Signal | GPIO 13 |
| Buzzer | Signal / + | GPIO 25 |
| Red LED | Anode | GPIO 2 |
| Green LED | Anode | GPIO 4 |

### 📟 OLED Display
- VCC → Suitable module supply
- GND → ESP32 GND
- SDA → GPIO 21
- SCL → GPIO 22
- I2C Address: `0x3C`

### 📡 Ultrasonic Sensor
- VCC → 5V
- GND → GND
- TRIG → GPIO 5
- ECHO → GPIO 18 through a voltage divider.

⚠️ The HC-SR04 ECHO output can be 5V. Use a suitable voltage divider because ESP32 GPIO pins are not 5V tolerant.

### 🧪 TDS Sensor
- VCC → According to module specifications
- GND → Common GND
- Analog Output → GPIO 35

Ensure that the analog output voltage stays within the ESP32 ADC input limit.

### 🚰 Relay and Water Pump

**Relay control:**
- VCC → Suitable 5V supply
- GND → Common GND
- IN → GPIO 33

**Pump connections:**
- External supply positive → Relay COM
- Relay NO → Pump positive
- Pump negative → External supply negative

Relay logic:

- `LOW` = Pump ON
- `HIGH` = Pump OFF

### 🔄 Servo Motor
- Signal → GPIO 13
- VCC → Suitable external 5V supply
- GND → Common GND

Servo positions:

- `0°` = Drain CLOSED
- `90°` = Drain OPEN

### 🔴🟢 LEDs
- Red LED anode → GPIO 2 through resistor.
- Green LED anode → GPIO 4 through resistor.
- Both cathodes → GND.

### 🔔 Buzzer
- Positive / Signal → GPIO 25
- Negative → GND

---

## ⚙️ Working Principle

The system operates through a sequence of monitoring, checking and automatic water management.

1. Rainwater is collected in the storage tank.
2. The ultrasonic sensor continuously measures the distance between the sensor and the water surface.
3. The ESP32 calculates the approximate water level percentage.
4. When the water level reaches the configured checking threshold, the system enters the checking state.
5. The TDS sensor reading is evaluated against the configured limit.
6. If TDS is at or below 500 ppm, the system enters REUSING mode.
7. If TDS is above 500 ppm, the system enters DRAINING mode.
8. After the tank becomes empty, the system enters EMPTY_LOCK and waits for another collection cycle.

The OLED, local webpage and Blynk dashboard provide system information.

---

## 🔄 System Flowcharts

The following flowcharts explain the complete workflow of the project.

### 1️⃣ Overall System Workflow

```mermaid
flowchart TD
    A([START]) --> B[Initialize ESP32]
    B --> C[Initialize Sensors and Actuators]
    C --> D[Initialize OLED and Connectivity]
    D --> E[Read Ultrasonic Sensor]
    E --> F[Calculate Water Level]
    F --> G[Update OLED and Dashboards]
    G --> H{Automatic Mode?}

    H -->|Yes| I[Execute Automatic State Machine]
    H -->|No| J[Wait for Manual Commands]

    I --> K[Control Pump / Drain]
    J --> L[Apply Valid Manual Commands]

    K --> M[Update LEDs and Buzzer]
    L --> M
    M --> E
```

### 2️⃣ Automatic Water Management Workflow

```mermaid
flowchart TD
    A([START]) --> B[Monitor Water Level]
    B --> C{Water Level >= 90%?}

    C -->|No| B
    C -->|Yes| D[Enter CHECKING State]

    D --> E[Read TDS Sensor]
    E --> F{TDS <= 500 ppm?}

    F -->|Yes| G[Enter REUSING State]
    F -->|No| H[Enter DRAINING State]

    G --> I[Turn Pump ON]
    I --> J[Monitor Water Level]
    J --> K{Tank Empty?}

    K -->|No| J
    K -->|Yes| L[Turn Pump OFF]

    H --> M[Keep Pump OFF]
    M --> N[Open Drain Using Servo]
    N --> O[Monitor Water Level]
    O --> P{Tank Empty?}

    P -->|No| O
    P -->|Yes| Q[Close Drain]

    L --> R[Enter EMPTY_LOCK]
    Q --> R

    R --> S{New Collection Reached 90%?}
    S -->|No| R
    S -->|Yes| D
```

### 3️⃣ Water Quality Decision Workflow

```mermaid
flowchart TD
    A([Water Reaches Checking Level]) --> B[Read TDS Sensor]
    B --> C[Evaluate TDS Reading]
    C --> D{TDS <= 500 ppm?}

    D -->|Yes| E[Water Meets Project TDS Threshold]
    E --> F[Activate Reuse Mode]
    F --> G[Start Water Pump]
    G --> H[Green LED ON]

    D -->|No| I[Water Exceeds Project TDS Threshold]
    I --> J[Activate Drain Mode]
    J --> K[Keep Pump OFF]
    K --> L[Open Drain Gate]
    L --> M[Red LED ON]
```

### 4️⃣ Monitoring and Control Workflow

```mermaid
flowchart TD
    A([ESP32 Starts]) --> B[Read Sensor Data]
    B --> C[Update OLED Display]
    C --> D[Update Local Web Dashboard]
    D --> E[Update Blynk IoT]

    E --> F{Operating Mode}

    F -->|AUTO| G[Automatic Control]
    F -->|MANUAL| H[Check Manual Commands]

    H --> I{Valid Command Received?}
    I -->|Yes| J[Execute Allowed Action]
    I -->|No| H

    G --> K[Update System Status]
    J --> K
    K --> B
```

---

## 🧠 State Machine

The project uses five primary operating states.

| State | Description |
|---|---|
| 🟡 FILLING | Tank collects water while the pump remains OFF and drain stays closed. |
| 🔵 CHECKING | ESP32 evaluates the TDS reading after the tank reaches the checking threshold. |
| 🟢 REUSING | Pump transfers water for reuse when TDS is within the configured limit. |
| 🔴 DRAINING | Servo opens the drain when TDS exceeds the configured limit. |
| ⚪ EMPTY_LOCK | System waits for the next collection cycle. |

### State Transition Diagram

```mermaid
stateDiagram-v2
    [*] --> FILLING

    FILLING --> CHECKING : Water Level >= 90%

    CHECKING --> REUSING : TDS <= 500 ppm
    CHECKING --> DRAINING : TDS > 500 ppm

    REUSING --> EMPTY_LOCK : Tank Empty
    DRAINING --> EMPTY_LOCK : Tank Empty

    EMPTY_LOCK --> CHECKING : New Collection Reaches 90%
```

---

## 💻 Software Requirements

| Software / Tool | Purpose |
|---|---|
| Arduino IDE | Programming and uploading ESP32 code |
| VS Code | Code editing and project management |
| Git | Version control |
| GitHub | Project hosting |
| Blynk IoT | Remote monitoring and control |

### 📚 Required Arduino Libraries

Install the following libraries through Arduino IDE Library Manager:

1. Adafruit GFX Library
2. Adafruit SSD1306
3. ESP32Servo
4. Blynk Library (if using Blynk-enabled code)

The following libraries are generally included with the ESP32 Arduino core:

- WiFi
- WebServer
- Wire

### Installing ESP32 Board Support

1. Open Arduino IDE.
2. Go to File → Preferences.
3. Find Additional Boards Manager URLs.
4. Add:

```text
https://espressif.github.io/arduino-esp32/package_esp32_index.json
```

5. Open Boards Manager.
6. Search for ESP32.
7. Install the Espressif ESP32 board package.
8. Select the appropriate ESP32 board.

---

## 🚀 Installation & Setup

Follow these steps to build and run the project.

### Step 1: Clone the Repository

Open your terminal and execute:

```bash
git clone https://github.com/YOUR_USERNAME/Smart-Rainwater-Harvesting.git
```

Navigate into the project directory:

```bash
cd Smart-Rainwater-Harvesting
```

### Step 2: Install Required Libraries

Install the Arduino libraries mentioned in the Software Requirements section.

### Step 3: Connect the Hardware

Follow the GPIO connection table and safety instructions.

### Step 4: Open the Arduino Code

Open:

```text
Smart_Rainwater_Harvesting.ino
```

using Arduino IDE.

### Step 5: Configure Credentials

Add your own Wi-Fi and Blynk credentials locally if required by your sketch.

Example:

```cpp
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";
char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
```

Never upload real passwords or authentication tokens to a public repository.

### Step 6: Upload the Code

1. Connect the ESP32 to your computer.
2. Select the correct ESP32 board.
3. Select the correct COM port.
4. Click Verify.
5. Click Upload.
6. Open Serial Monitor at 115200 baud.

### Step 7: Test the Components

Test the ultrasonic sensor, TDS sensor, OLED, relay, pump, servo, LEDs and buzzer individually before testing the complete system.

### Step 8: Run the System

Add water gradually and observe the system's automatic decisions.

Do not leave the prototype unattended during initial testing.

---

## 📱 Local Web Dashboard

The ESP32 creates a Wi-Fi hotspot for local monitoring and control.

### How to Access

1. Power ON the ESP32.
2. Connect your phone or computer to the configured ESP32 Wi-Fi hotspot.
3. Open a web browser.
4. Visit:

```text
http://192.168.4.1
```

### Dashboard Information

The local webpage provides:

- 💧 Water level percentage.
- 📏 Sensor distance.
- 🧪 TDS reading.
- 🚰 Pump status.
- 🔄 Drain status.
- ⚙️ Operating mode.
- 📊 Current system state.

It also supports:

- AUTO / MANUAL mode selection.
- Manual pump control.
- Manual drain control.

Manual controls are blocked while AUTO mode is active.

---

## ☁️ Blynk IoT Integration

The project supports Blynk IoT for remote monitoring and control over the internet.

Configure your own Blynk template, device and authentication token.

### Virtual Pin Configuration

| Virtual Pin | Function |
|---|---|
| V0 | Water Level |
| V1 | Distance |
| V2 | TDS Reading |
| V3 | Pump Status |
| V4 | Drain Status |
| V5 | Operating Mode |
| V6 | System State |
| V7 | Water Quality |
| V9 | Mode Control |
| V10 | Manual Pump Control |
| V11 | Manual Drain Control |

Blynk integration is optional. The hardware and local monitoring features can be tested independently, subject to the configuration in the source code.

---

## 📊 Calibration & Configuration

The following are the starting calibration values used in the project.

| Parameter | Value |
|---|---:|
| Empty Tank Distance | 10.5 cm |
| Full Tank Distance | 2.0 cm |
| Checking Water Level | 90% |
| TDS Decision Threshold | 500 ppm |
| OLED I2C Address | 0x3C |

### Changing Tank Dimensions

Find these definitions in the Arduino sketch:

```cpp
const float EMPTY_DISTANCE = 10.5;
const float FULL_DISTANCE  = 2.0;
```

Change them according to your tank dimensions.

- `EMPTY_DISTANCE`: Distance from the sensor to the water surface when the tank is considered empty.
- `FULL_DISTANCE`: Distance from the sensor to the water surface when the tank is considered full.

The TDS threshold can also be adjusted according to your project requirements and sensor calibration.

**Note:** A TDS reading alone cannot determine whether water is safe for drinking.

---

## 🧪 Troubleshooting

| Problem | Possible Solution |
|---|---|
| OLED is blank | Check I2C wiring, power and address. |
| Ultrasonic readings are incorrect | Check TRIG, ECHO and voltage divider. |
| TDS readings fluctuate | Check sensor wiring, power and calibration. |
| Relay remains ON | Verify active-LOW relay configuration. |
| Pump does not work | Check external power and relay contacts. |
| Servo does not move | Check external power and common GND. |
| ESP32 restarts repeatedly | Check power supply capacity and connections. |
| Blynk does not connect | Check Wi-Fi and authentication settings. |
| Local webpage does not open | Connect to the correct ESP32 hotspot. |

Always disconnect power before modifying circuit connections.

---

## 🎯 Learning Outcomes

Building this project provides practical experience with:

- ESP32 microcontroller programming.
- Arduino IDE and embedded C++.
- Ultrasonic distance measurement.
- Analog sensor interfacing.
- Water-level calculations.
- Relay-based automation.
- Servo motor control.
- OLED display programming.
- State-machine-based automation.
- Local web server development.
- Blynk IoT integration.
- Git and GitHub version control.

---

## 🔮 Future Improvements

Possible upgrades for future versions:

- 🌧️ Rain detection and rainfall measurement.
- 🚰 Water-flow monitoring.
- 🧪 Additional water-quality sensors.
- 🧹 Improved filtration mechanism.
- 📊 Cloud-based sensor data storage.
- 📲 Mobile notifications.
- ☀️ Solar-powered operation.
- 🚨 Leakage detection.
- 📈 Historical water usage analytics.

---

## ⚠️ Safety & Disclaimer

This project is an educational prototype designed to demonstrate rainwater collection, water-level monitoring, TDS-based decision-making and IoT automation.

**Important safety considerations:**

1. Never power the water pump directly from an ESP32 GPIO.
2. Use suitable external power supplies for the pump and servo.
3. Use a voltage divider for the HC-SR04 ECHO signal.
4. Keep water away from exposed electronic connections.
5. Check module voltage and current requirements.
6. Do not allow the pump to run dry.
7. Disconnect power before modifying the circuit.

⚠️ **Water Quality Disclaimer:** TDS measurement alone does not establish that water is safe for drinking. Proper water testing and treatment are necessary before drinking-water use.

---

## 📜 License

This project is distributed under the license specified in the [`LICENSE`](LICENSE) file.

Please review the license before using, modifying or redistributing the project.

---

## ⭐ Support the Project

If you find this project useful:

- ⭐ Star this repository.
- 🍴 Fork it and experiment with improvements.
- 🐛 Report bugs or suggest improvements through Issues.
- 🤝 Contribute to making the project better.

<p align="center">
  Made with ❤️ using ESP32, Arduino and IoT.
</p>

<p align="center">
  <b>🌱 Save Water. Reuse Smartly. Build Sustainably. 🌧️</b>
</p>
