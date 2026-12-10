# 🌧️ Smart Rainwater Harvesting and Reuse System

An ESP32-based IoT project that collects rainwater, monitors its level and dissolved-solids reading, and automatically decides whether to reuse or drain the stored water.

This project is designed for beginners who want to learn about Arduino, ESP32, sensors, automation, and IoT.

---

## 📌 1. Project Overview

Water is one of our most important natural resources. A lot of rainwater gets wasted because it is not collected or stored properly.

This project aims to collect rainwater, monitor its level, check its TDS reading, and control its reuse automatically.

The system uses an ESP32 as its main controller.

### How does it work?

1. Rainwater is collected and stored in a tank.
2. An ultrasonic sensor measures the water level.
3. A TDS sensor measures the dissolved-solids reading.
4. When the tank reaches the checking level, the ESP32 checks the TDS value.
5. If the TDS reading is below the selected limit, the pump starts and sends water for reuse.
6. If the TDS reading is above the selected limit, the pump remains OFF and a servo motor opens the drain.
7. When the tank becomes empty, the system resets and waits for the next collection cycle.

The system also includes an OLED display, a local webpage, and Blynk IoT monitoring.

---

## ✨ 2. Features

- Automatic water-level monitoring.
- TDS-based water quality checking.
- Automatic pump control using a relay.
- Automatic drain control using a servo motor.
- OLED display for live sensor information.
- Red and green LED status indicators.
- Buzzer alerts.
- Local webpage for monitoring and manual control.
- Blynk IoT monitoring and control.
- Automatic and manual operating modes.
- Adjustable tank-distance calibration.

---

## 🧰 3. Components Required

| Component | Quantity | Purpose |
|---|---:|---|
| ESP32 Development Board | 1 | Main controller |
| HC-SR04 Ultrasonic Sensor | 1 | Measures water level |
| TDS Sensor Module | 1 | Measures dissolved solids |
| 5V DC Water Pump | 1 | Pumps water for reuse |
| 5V Relay Module | 1 | Controls the pump |
| Servo Motor | 1 | Opens and closes the drain |
| SSD1306 OLED Display (128x64) | 1 | Displays system information |
| Buzzer | 1 | Gives alerts |
| Red LED | 1 | Indicates draining |
| Green LED | 1 | Indicates reuse |
| Resistors | As required | LED current limiting and voltage divider |
| External Power Supply | As required | Powers the pump and servo |
| Jumper Wires | As required | Connections |
| Breadboard | 1 | Prototyping |
| Water Tank and Pipes | As required | Water collection and movement |

You will also need a suitable rainwater collection arrangement and a basic filtration arrangement if your physical setup includes one.

---

## 🔌 4. ESP32 Pin Connections

Follow this table carefully while connecting your components.

| Component | Component Pin | ESP32 Pin |
|---|---|---|
| OLED | SDA | GPIO 21 |
| OLED | SCL | GPIO 22 |
| HC-SR04 | TRIG | GPIO 5 |
| HC-SR04 | ECHO | GPIO 18 |
| TDS Sensor | Analog Output | GPIO 35 |
| Relay Module | IN | GPIO 33 |
| Servo Motor | Signal | GPIO 13 |
| Buzzer | Signal / + | GPIO 25 |
| Red LED | Anode | GPIO 2 |
| Green LED | Anode | GPIO 4 |

### OLED Connections

- VCC → Suitable module supply
- GND → ESP32 GND
- SDA → GPIO 21
- SCL → GPIO 22

OLED I2C address: `0x3C`

### Ultrasonic Sensor Connections

- VCC → 5V
- GND → GND
- TRIG → GPIO 5
- ECHO → GPIO 18 through a voltage divider

**Important:** The HC-SR04 ECHO pin can output 5V. ESP32 GPIO pins are not 5V tolerant. Use a suitable voltage divider before connecting ECHO to GPIO 18.

### TDS Sensor Connections

- VCC → According to your TDS module's specifications
- GND → Common GND
- Analog Output → GPIO 35

Make sure the analog output voltage never exceeds the ESP32 ADC input limit.

### Relay and Pump Connections

Relay control side:

- Relay VCC → Suitable 5V supply
- Relay GND → Common GND
- Relay IN → GPIO 33

Pump side:

- External supply positive → Relay COM
- Relay NO → Pump positive
- Pump negative → External supply negative

The relay used in this project is configured as active LOW:

- LOW = Pump ON
- HIGH = Pump OFF

### Servo Connections

- Servo signal → GPIO 13
- Servo VCC → Suitable external 5V supply
- Servo GND → Common GND

Servo positions:

- 0° = Drain closed
- 90° = Drain open

### LED Connections

- Red LED anode → GPIO 2 through a resistor
- Green LED anode → GPIO 4 through a resistor
- Both LED cathodes → GND

### Buzzer Connections

- Positive / Signal → GPIO 25
- Negative → GND

---

## ⚡ 5. Important Power and Safety Instructions

Please read this section before powering the circuit.

1. Do not power the water pump directly from an ESP32 GPIO pin.
2. Use a suitable external power supply for the pump.
3. Use a suitable external supply for the servo.
4. Connect the ESP32 GND and external supply GND together where required by the circuit.
5. Never connect a 5V HC-SR04 ECHO signal directly to an ESP32 GPIO.
6. Keep water away from exposed electronics and electrical connections.
7. Test the relay before connecting the pump.
8. Do not allow the pump to run dry.
9. Check the voltage and current requirements of every module before connecting it.

**Safety note:** This is an educational water-monitoring and reuse prototype. A TDS reading alone cannot confirm that water is safe to drink.

---

## 💻 6. Software Requirements

Install the following software:

| Software | Purpose |
|---|---|
| Arduino IDE | Writing and uploading ESP32 code |
| VS Code | Editing and managing project files |
| Git | Version control |
| GitHub Account | Hosting the project online |
| Blynk IoT | Remote monitoring and control |

### Required Arduino Libraries

Install these libraries through the Arduino IDE Library Manager:

1. Adafruit GFX Library
2. Adafruit SSD1306
3. ESP32Servo
4. Blynk library, if using the Blynk-enabled sketch

The following libraries are normally included with the ESP32 Arduino core:

- WiFi
- WebServer
- Wire

### Installing ESP32 Board Support

1. Open Arduino IDE.
2. Go to Preferences.
3. Find Additional Boards Manager URLs.
4. Add the official Espressif ESP32 board package URL:

   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`

5. Open Boards Manager.
6. Search for ESP32.
7. Install the ESP32 board package.
8. Select your ESP32 board from Tools → Board.

---

## 🚀 7. How to Build This Project

Follow these steps in order.

### Step 1: Collect the Components

Arrange all the components listed in the Components Required section.

Check the voltage and current requirements of each module.

### Step 2: Understand the Connections

Use the ESP32 pin connection table in this README.

Connect the sensors, OLED, LEDs, buzzer, relay, and servo.

Do not connect the pump until you have tested the relay.

### Step 3: Connect the ESP32

Connect your ESP32 board to your computer using a USB cable.

Open Arduino IDE and select the correct ESP32 board and COM port.

### Step 4: Install the Libraries

Install all the required libraries mentioned above.

Restart the Arduino IDE if needed.

### Step 5: Open the Project Code

Open the `.ino` file available in this repository.

Read the code and check the pin definitions.

### Step 6: Configure Your Credentials

The GitHub version does not contain personal Wi-Fi or Blynk credentials.

If you want to use Blynk Cloud or connect the ESP32 to your router, enter your own credentials locally.

For example:

```cpp
char ssid[] = "YOUR_WIFI_NAME";
char pass[] = "YOUR_WIFI_PASSWORD";
char auth[] = "YOUR_BLYNK_AUTH_TOKEN";
```

Use your own Blynk Template ID and other required settings if your sketch asks for them.

**Never commit your real passwords or authentication tokens to a public GitHub repository.**

### Step 7: Upload the Code

1. Connect the ESP32 to your computer.
2. Select the correct board.
3. Select the correct COM port.
4. Click Verify to compile the code.
5. Click Upload.
6. Open Serial Monitor at 115200 baud to check the output.

### Step 8: Test the Sensors

Before running the automatic system, check:

- Does the ultrasonic sensor show the correct distance?
- Does the water-level percentage change?
- Does the TDS sensor give a reading?
- Does the OLED display the information correctly?

### Step 9: Test the Relay and Pump

Test the relay with the pump disconnected first.

Confirm that the relay switches OFF and ON as expected.

Then connect the pump using its external power supply and relay contacts.

### Step 10: Test the Servo

Check whether the servo:

- Moves to 0° when the drain is closed.
- Moves to 90° when the drain is open.

Make sure the mechanical drain gate is not blocked.

### Step 11: Test the Complete System

Add water gradually and observe the automatic process.

Do not leave the system unattended during initial testing.

---

## ⚙️ 8. Understanding the Automatic Working Logic

The system uses five main states.

| State | What Happens |
|---|---|
| FILLING | Tank collects water. Pump remains OFF and drain stays closed. |
| CHECKING | ESP32 checks the TDS reading after the tank reaches the checking level. |
| REUSING | If TDS is below the selected 500 ppm limit, the pump starts and green LED turns ON. |
| DRAINING | If TDS is above 500 ppm, the pump remains OFF, the servo opens the drain, and red LED turns ON. |
| EMPTY_LOCK | Pump and drain remain OFF/closed until the next collection cycle. |

### Project Calibration Values

These are the starting values used in the project code:

| Setting | Value |
|---|---:|
| Empty Tank Distance | 10.5 cm |
| Full Tank Distance | 2.0 cm |
| Checking Water Level | 90% |
| TDS Decision Limit | 500 ppm |
| OLED I2C Address | 0x3C |

### 🛠️ Changing the Tank Size or Height

You do not have to use exactly the same tank dimensions as this project. You can use a tank of a different height by changing the distance calibration values in the ESP32 code.

Find these lines in your `.ino` file:

```cpp
const float EMPTY_DISTANCE = 10.5;
const float FULL_DISTANCE  = 2.0;
```

Change the values according to your tank:

- `EMPTY_DISTANCE`: Distance from the ultrasonic sensor to the water level when the tank is considered empty.
- `FULL_DISTANCE`: Distance from the ultrasonic sensor to the water level when the tank is considered full.

**How to calibrate your tank:**

1. Mount the ultrasonic sensor at the top of your tank, facing down towards the water.
2. Measure the distance from the sensor to the bottom of the empty tank.
3. Use this measurement for `EMPTY_DISTANCE`.
4. Fill the tank to the maximum safe water level.
5. Measure the distance from the sensor to the water surface.
6. Use this measurement for `FULL_DISTANCE`.
7. Upload the updated code and test the displayed water-level percentage.

**Example:** If your empty tank distance is 20 cm and your full tank distance is 3 cm, use:

```cpp
const float EMPTY_DISTANCE = 20.0;
const float FULL_DISTANCE  = 3.0;
```

Make sure the sensor is mounted securely and that the water surface is within its reliable measuring range. Keep the full-water measurement above the actual maximum water level to avoid overflow.

The checking threshold and other distance-related logic may also need adjustment if you change the tank design.

You may need to change the TDS calibration according to your sensor as well. The 500 ppm value is a project decision threshold, not a guarantee of drinking-water safety.

---

## 📱 9. Local Webpage

The ESP32 creates its own Wi-Fi hotspot for local monitoring and control.

1. Power ON the ESP32.
2. Connect your phone or computer to the Wi-Fi hotspot configured in the code.
3. Open a browser.
4. Enter:

   `http://192.168.4.1`

The webpage can show:

- Water level
- Water distance
- TDS reading
- Pump status
- Drain status
- Operating mode
- System state

It also provides AUTO/MANUAL mode and manual pump and drain controls.

Manual controls are blocked while AUTO mode is active.

---

## ☁️ 10. Blynk IoT Integration

The project can also use Blynk IoT for monitoring and control over the internet.

Configure your own Blynk template, device, authentication token, and virtual pins.

| Virtual Pin | Function |
|---|---|
| V0 | Water Level |
| V1 | Distance |
| V2 | TDS |
| V3 | Pump Status |
| V4 | Drain Status |
| V5 | Operating Mode |
| V6 | System State |
| V7 | Water Quality |
| V9 | Mode Control |
| V10 | Manual Pump Control |
| V11 | Manual Drain Control |

Blynk setup is optional for anyone who only wants to test the basic hardware and local webpage features. Follow the configuration required by the particular sketch in this repository.

---

## 🧪 11. Troubleshooting

| Problem | Things to Check |
|---|---|
| OLED is blank | Check SDA, SCL, VCC, GND and I2C address. |
| Ultrasonic sensor shows incorrect distance | Check TRIG, ECHO and the voltage divider. |
| TDS reading is unstable | Check sensor wiring, power, calibration and water sample conditions. |
| Relay is always ON | Check relay polarity, IN connection and control logic. |
| Pump does not run | Check external power, relay contacts and pump polarity. |
| Servo does not move | Check signal pin, external supply and common GND. |
| ESP32 keeps restarting | Check power supply capacity and loose connections. |
| Blynk does not connect | Check internet access, Wi-Fi credentials, template settings and token. |
| Local webpage does not open | Connect to the ESP32 hotspot and check the configured IP address. |

Always disconnect power before changing hardware connections.

---

## 📂 12. Project Folder Structure

A simple repository structure can look like this:

```text
Smart-Rainwater-Harvesting/
│
├── Smart_Rainwater_Harvesting.ino
│
├── README.md
│
├── circuit_diagram/
│   └── connections.png
│
├── images/
│   ├── prototype.jpg
│   ├── esp32_setup.jpg
│   └── final_project.jpg
│
└── docs/
    └── project_report.pdf
```

Add the images and documents as you create them.

---

## 🎯 13. Learning Outcomes

By building this project, beginners can learn:

- ESP32 programming.
- Reading analog and digital sensors.
- Ultrasonic distance measurement.
- Water-level calculations.
- Relay-based pump control.
- Servo motor control.
- OLED display programming.
- Basic IoT concepts.
- Web server development.
- Blynk IoT integration.
- Git and GitHub project management.

---

## 🔮 14. Future Improvements

Some possible improvements include:

- Adding rain detection.
- Improving the filtration system.
- Adding more water-quality sensors.
- Adding water-flow measurement.
- Storing sensor readings in a database.
- Adding mobile notifications.
- Improving the tank design.
- Adding solar power.
- Adding leakage detection.

---

## 📜 15. Disclaimer

This is an educational prototype created to demonstrate rainwater collection, water-level monitoring, basic TDS-based decisions, automation, and IoT.

The system does not certify water as safe for drinking. Proper water testing and treatment are required before any drinking-water use.

Always follow electrical and water safety precautions while building the project.

---

## ⭐ Support

If you find this project useful, consider giving the repository a star on GitHub!

Happy Building! 🌱