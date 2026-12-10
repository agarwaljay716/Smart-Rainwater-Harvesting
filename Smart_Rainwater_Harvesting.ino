/*
   SMART RAINWATER HARVESTING & REUSE SYSTEM
   ESP32

   OLED:
   SDA = GPIO 21
   SCL = GPIO 22

   HC-SR04:
   TRIG = GPIO 5
   ECHO = GPIO 18

   TDS:
   GPIO 35

   PUMP RELAY:
   GPIO 33
   LOW  = Pump ON
   HIGH = Pump OFF

   SERVO:
   GPIO 13
   0°  = CLOSED
   90° = OPEN

   BUZZER:
   GPIO 25

   RED LED:
   GPIO 2

   GREEN LED:
   GPIO 4

   WIFI:
   Device hotspot name/password must be configured below.
   Router Wi-Fi and Blynk credentials are placeholders for GitHub safety.
*/

// =====================================================
// BLYNK
// =====================================================

#define BLYNK_TEMPLATE_ID   "YOUR_BLYNK_TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "SMART RAINWATER HARVESTING"
#define BLYNK_AUTH_TOKEN    "YOUR_BLYNK_AUTH_TOKEN"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <BlynkSimpleEsp32.h>
#include <WebServer.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ESP32Servo.h>

// =====================================================
// OLED
// =====================================================

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_RESET -1
#define OLED_ADDRESS 0x3C

Adafruit_SSD1306 display(
  SCREEN_WIDTH,
  SCREEN_HEIGHT,
  &Wire,
  OLED_RESET
);

// =====================================================
// PINS
// =====================================================

#define TRIG_PIN     5
#define ECHO_PIN     18

#define TDS_PIN      35

#define PUMP_RELAY   33

// Most 1-channel relay modules are active-LOW.
// LOW = relay/pump ON; HIGH = relay/pump OFF.
const int RELAY_ON_LEVEL  = LOW;
const int RELAY_OFF_LEVEL = HIGH;

#define SERVO_PIN    13

#define BUZZER_PIN   25

#define RED_LED      2
#define GREEN_LED    4

// =====================================================
// SERVO
// =====================================================

Servo drainServo;

const int SERVO_CLOSED = 0;
const int SERVO_OPEN   = 90;

// =====================================================
// WATER LEVEL CALIBRATION
// =====================================================

const float EMPTY_DISTANCE = 10.5;
const float FULL_DISTANCE  = 2.0;

// =====================================================
// TDS
// =====================================================

const float TDS_LIMIT = 500.0;

// =====================================================
// WIFI
// =====================================================

const char* AP_SSID = "YOUR_DEVICE_AP_NAME";
const char* AP_PASSWORD = "CHANGE_THIS_AP_PASSWORD";

char WIFI_SSID[] = "YOUR_WIFI_NAME";
char WIFI_PASSWORD[] = "YOUR_WIFI_PASSWORD";

WebServer server(80);
BlynkTimer blynkTimer;

// =====================================================
// SYSTEM STATES
// =====================================================

enum SystemState {
  FILLING,
  CHECKING,
  REUSING,
  DRAINING,
  EMPTY_LOCK
};

SystemState currentState = FILLING;

// =====================================================
// VARIABLES
// =====================================================

bool autoMode = true;

bool pumpOn = false;
bool drainOpen = false;

float waterDistance = 0;
int waterLevel = 0;

float tdsValue = 0;

// =====================================================
// DRAIN EMPTY CONFIRMATION
// =====================================================

int emptyConfirmCount = 0;

// Only one empty detection is required.
// This removes the previous ~2.5 second delay.
const int EMPTY_CONFIRM_REQUIRED = 1;

// =====================================================
// BUZZER
// =====================================================

bool buzzerActive = false;

unsigned long buzzerStartTime = 0;

const unsigned long BUZZER_DURATION = 1000;

// =====================================================
// TIMERS
// =====================================================

unsigned long lastSensorRead = 0;

const unsigned long SENSOR_INTERVAL = 500;

// =====================================================
// SMALL OLED ICONS
// =====================================================

// Water drop
const unsigned char waterIcon[] PROGMEM = {
  0b00011000,
  0b00111100,
  0b01111110,
  0b01111110,
  0b11111111,
  0b11111111,
  0b01111110,
  0b00111100
};

// Distance/ruler
const unsigned char distanceIcon[] PROGMEM = {
  0b11111111,
  0b10010001,
  0b10010001,
  0b10010001,
  0b10010001,
  0b10010001,
  0b10010001,
  0b11111111
};

// TDS / test icon
const unsigned char tdsIcon[] PROGMEM = {
  0b00111100,
  0b01000010,
  0b10100101,
  0b10000001,
  0b10100101,
  0b10011001,
  0b01000010,
  0b00111100
};

// Pump icon
const unsigned char pumpIcon[] PROGMEM = {
  0b00011000,
  0b00111100,
  0b01111110,
  0b00011000,
  0b00011000,
  0b01111110,
  0b00111100,
  0b00011000
};

// Drain icon
const unsigned char drainIcon[] PROGMEM = {
  0b00011000,
  0b00011000,
  0b00011000,
  0b11111111,
  0b11111111,
  0b00111100,
  0b00111100,
  0b00011000
};

// Status icon
const unsigned char statusIcon[] PROGMEM = {
  0b00111100,
  0b01000010,
  0b10011001,
  0b10111101,
  0b10111101,
  0b10011001,
  0b01000010,
  0b00111100
};

// =====================================================
// DRAW OLED ICON + TEXT
// =====================================================

void drawIconText(
  const unsigned char* icon,
  const char* text,
  int y
) {

  display.drawBitmap(
    0,
    y,
    icon,
    8,
    8,
    SSD1306_WHITE
  );

  display.setCursor(12, y);
  display.print(text);
}

// =====================================================
// GET STATE NAME
// =====================================================

String getStateName() {

  switch (currentState) {

    case FILLING:
      return "FILLING";

    case CHECKING:
      return "CHECK TDS";

    case REUSING:
      return "REUSING";

    case DRAINING:
      return "DRAINING";

    case EMPTY_LOCK:
      return "EMPTY";

    default:
      return "UNKNOWN";
  }
}

// =====================================================
// BUZZER
// =====================================================

void startBuzzer() {

  if (!buzzerActive) {

    tone(BUZZER_PIN, 2000);

    buzzerActive = true;

    buzzerStartTime = millis();
  }
}

void updateBuzzer() {

  if (buzzerActive) {

    if (millis() - buzzerStartTime >= BUZZER_DURATION) {

      noTone(BUZZER_PIN);

      buzzerActive = false;
    }
  }
}

// =====================================================
// PUMP CONTROL
// =====================================================

void pumpON() {

  if (!pumpOn) {

    digitalWrite(PUMP_RELAY, RELAY_ON_LEVEL);

    pumpOn = true;

    startBuzzer();

    Serial.println("PUMP ON");
  }
}

void pumpOFF() {

  if (pumpOn) {

    digitalWrite(PUMP_RELAY, RELAY_OFF_LEVEL);

    pumpOn = false;

    Serial.println("PUMP OFF");
  }
}

// =====================================================
// SERVO CONTROL
// =====================================================

void openDrain() {

  if (!drainOpen) {

    drainServo.write(SERVO_OPEN);

    drainOpen = true;

    startBuzzer();

    Serial.println("DRAIN SERVO OPEN");
  }
}

void closeDrain() {

  if (drainOpen) {

    drainServo.write(SERVO_CLOSED);

    drainOpen = false;

    Serial.println("DRAIN SERVO CLOSED");
  }
}

// =====================================================
// LED CONTROL
// =====================================================

void updateLEDs() {

  if (currentState == REUSING) {

    digitalWrite(GREEN_LED, HIGH);
    digitalWrite(RED_LED, LOW);
  }

  else if (currentState == DRAINING) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, HIGH);
  }

  else if (currentState == CHECKING) {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
  }

  else {

    digitalWrite(GREEN_LED, LOW);
    digitalWrite(RED_LED, LOW);
  }
}

// =====================================================
// READ WATER DISTANCE
// =====================================================

float readDistance() {

  digitalWrite(TRIG_PIN, LOW);

  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);

  delayMicroseconds(10);

  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(
    ECHO_PIN,
    HIGH,
    30000
  );

  if (duration == 0) {

    return 999;
  }

  float distance =
    duration * 0.0343 / 2.0;

  return distance;
}

// =====================================================
// CALCULATE WATER LEVEL
// =====================================================

int calculateWaterLevel(float distance) {

  if (distance >= EMPTY_DISTANCE) {

    return 0;
  }

  if (distance <= FULL_DISTANCE) {

    return 100;
  }

  float level =
    ((EMPTY_DISTANCE - distance) /
     (EMPTY_DISTANCE - FULL_DISTANCE)) * 100.0;

  return constrain(
    (int)level,
    0,
    100
  );
}

// =====================================================
// READ TDS
// =====================================================

float readTDS() {

  int rawValue =
    analogRead(TDS_PIN);

  float voltage =
    rawValue * 3.3 / 4095.0;

  /*
     Simple project-level TDS estimation.

     This is suitable for demonstrating the
     automatic decision system.

     It is NOT a laboratory water-quality reading.
  */

  float tds =
    (133.42 * voltage * voltage * voltage
     - 255.86 * voltage * voltage
     + 857.39 * voltage) * 0.5;

  if (tds < 0) {

    tds = 0;
  }

  return tds;
}

// =====================================================
// READ ALL SENSORS
// =====================================================

void readSensors() {

  waterDistance =
    readDistance();

  waterLevel =
    calculateWaterLevel(
      waterDistance
    );

  tdsValue =
    readTDS();
}

// =====================================================
// OLED DISPLAY
// =====================================================

void updateOLED() {

  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(
    SSD1306_WHITE
  );

  // TITLE

  display.setCursor(12, 0);

  display.print(
    "SMART RAINWATER"
  );

  display.drawLine(
    0,
    10,
    127,
    10,
    SSD1306_WHITE
  );

  // WATER LEVEL

  char buffer[30];

  sprintf(
    buffer,
    "Level: %d%%",
    waterLevel
  );

  drawIconText(
    waterIcon,
    buffer,
    14
  );

  // DISTANCE

  sprintf(
    buffer,
    "Dist: %.1fcm",
    waterDistance
  );

  drawIconText(
    distanceIcon,
    buffer,
    24
  );

  // TDS

  sprintf(
    buffer,
    "TDS: %.0f",
    tdsValue
  );

  drawIconText(
    tdsIcon,
    buffer,
    34
  );

  // PUMP

  sprintf(
    buffer,
    "Pump: %s",
    pumpOn ? "ON" : "OFF"
  );

  drawIconText(
    pumpIcon,
    buffer,
    44
  );

  // DRAIN + STATE

  display.drawBitmap(
    0,
    54,
    drainIcon,
    8,
    8,
    SSD1306_WHITE
  );

  display.setCursor(
    12,
    54
  );

  display.print(
    drainOpen ? "OPEN " : "CLOSE"
  );

  display.print(" ");

  display.print(
    getStateName()
  );

  display.display();
}

// =====================================================
// AUTOMATIC SYSTEM
// =====================================================

void automaticSystem() {

  switch (currentState) {

    // =================================================
    // FILLING
    // =================================================

    case FILLING:

      pumpOFF();

      closeDrain();

      // Start quality checking only when the tank reaches 100%.
      if (waterLevel >= 100) {

        Serial.println();
        Serial.println("TANK FULL");
        Serial.println("CHECKING WATER QUALITY");

        currentState = CHECKING;
      }

      break;

    // =================================================
    // CHECKING
    // =================================================

    case CHECKING:

      pumpOFF();

      closeDrain();

      if (tdsValue < TDS_LIMIT) {

        Serial.println();
        Serial.println("TDS BELOW 500 - WATER ACCEPTABLE");
        Serial.println("STARTING REUSE");

        currentState = REUSING;
      }
      else if (tdsValue > TDS_LIMIT) {

        Serial.println();
        Serial.println("TDS ABOVE 500 - WATER NOT ACCEPTABLE");
        Serial.println("STARTING DRAIN");

        emptyConfirmCount = 0;
        currentState = DRAINING;
      }
      else {
        // Exactly 500 ppm: keep both actuators OFF and check again
        // on the next sensor cycle.
        pumpOFF();
        closeDrain();
        Serial.println("TDS IS EXACTLY 500 - WAITING AND RECHECKING");
      }

      break;

    // =================================================
    // REUSING
    // =================================================

    case REUSING:

      closeDrain();

      /*
         A timeout (999 cm) is an invalid echo, not proof that
         the tank is empty. Only a valid calibrated distance
         can stop the pump.
      */
      if (waterDistance != 999 && waterDistance >= EMPTY_DISTANCE) {

        pumpOFF();

        Serial.println();
        Serial.println(
          "TANK EMPTY"
        );

        Serial.println(
          "WAITING FOR NEXT RAIN"
        );

        currentState = EMPTY_LOCK;
      }
      else if (waterDistance != 999) {
        pumpON();
      }
      else {
        pumpOFF();
        Serial.println("ULTRASONIC ERROR - PUMP KEPT OFF FOR SAFETY");
      }

      break;

    // =================================================
    // DRAINING
    // =================================================

    case DRAINING:

      pumpOFF();

      /*
         Open the drain servo.

         It remains open while water is present.
         As soon as the ultrasonic sensor detects
         the calibrated empty distance, close it.
      */

      if (waterDistance != 999 && waterDistance >= EMPTY_DISTANCE) {

        Serial.println();
        Serial.println(
          "TANK COMPLETELY EMPTY"
        );

        closeDrain();

        currentState =
          EMPTY_LOCK;

        emptyConfirmCount = 0;
      }
      else if (waterDistance != 999) {
        openDrain();
      }
      else {
        closeDrain();
        Serial.println("ULTRASONIC ERROR - DRAIN KEPT CLOSED FOR SAFETY");
      }

      break;

    // =================================================
    // EMPTY LOCK
    // =================================================

    case EMPTY_LOCK:

      pumpOFF();

      closeDrain();

      /*
         Wait until a new amount of rainwater
         fills the tank again.
      */

      if (waterLevel >= 100) {

        Serial.println();
        Serial.println(
          "NEW WATER DETECTED"
        );

        currentState =
          CHECKING;
      }

      break;
  }
}

// =====================================================
// BLYNK CLOUD COMMUNICATION
// =====================================================

// V0 Water Level
// V1 Water Distance
// V2 TDS
// V3 Pump Status
// V4 Drain Status
// V5 System Mode
// V6 System State
// V7 Water Quality
// V8 Empty Confirmation Count
// V9 Mode Control
// V10 Pump Control
// V11 Drain Control

void sendBlynkData() {

  if (!Blynk.connected()) return;

  Blynk.virtualWrite(
    V0,
    waterLevel
  );

  Blynk.virtualWrite(
    V1,
    waterDistance
  );

  Blynk.virtualWrite(
    V2,
    tdsValue
  );

  Blynk.virtualWrite(
    V3,
    pumpOn ? 1 : 0
  );

  Blynk.virtualWrite(
    V4,
    drainOpen ? 1 : 0
  );

  Blynk.virtualWrite(
    V5,
    autoMode ? "AUTO" : "MANUAL"
  );

  Blynk.virtualWrite(
    V6,
    getStateName()
  );

  Blynk.virtualWrite(
    V7,
    tdsValue < TDS_LIMIT
      ? "ACCEPTABLE"
      : (tdsValue > TDS_LIMIT ? "HIGH" : "EXACTLY 500")
  );

  Blynk.virtualWrite(
    V8,
    emptyConfirmCount
  );
}

// =====================================================
// BLYNK CONNECTED
// =====================================================

BLYNK_CONNECTED() {

  Blynk.virtualWrite(
    V9,
    autoMode ? 1 : 0
  );

  Blynk.virtualWrite(
    V10,
    pumpOn ? 1 : 0
  );

  Blynk.virtualWrite(
    V11,
    drainOpen ? 1 : 0
  );

  sendBlynkData();
}

// =====================================================
// BLYNK MODE
// =====================================================

BLYNK_WRITE(V9) {

  int value =
    param.asInt();

  if (value == 1) {

    autoMode = true;

    pumpOFF();

    closeDrain();

    emptyConfirmCount = 0;

    currentState =
      FILLING;

    Serial.println(
      "BLYNK: AUTO MODE"
    );
  }

  else {

    autoMode = false;

    pumpOFF();

    closeDrain();

    currentState =
      FILLING;

    Serial.println(
      "BLYNK: MANUAL MODE"
    );
  }

  Blynk.virtualWrite(
    V10,
    pumpOn ? 1 : 0
  );

  Blynk.virtualWrite(
    V11,
    drainOpen ? 1 : 0
  );

  sendBlynkData();
}

// =====================================================
// BLYNK PUMP
// =====================================================

BLYNK_WRITE(V10) {

  int value =
    param.asInt();

  if (!autoMode) {

    if (value == 1) {

      pumpON();

    }

    else {

      pumpOFF();
    }
  }

  Blynk.virtualWrite(
    V10,
    pumpOn ? 1 : 0
  );

  sendBlynkData();
}

// =====================================================
// BLYNK DRAIN
// =====================================================

BLYNK_WRITE(V11) {

  int value =
    param.asInt();

  if (!autoMode) {

    if (value == 1) {

      openDrain();

    }

    else {

      closeDrain();
    }
  }

  Blynk.virtualWrite(
    V11,
    drainOpen ? 1 : 0
  );

  sendBlynkData();
}

// =====================================================
// WEBPAGE
// =====================================================

String makeWebPage() {

  String html = "";

  html += "<!DOCTYPE html>";
  html += "<html>";

  html += "<head>";

  html += "<meta name='viewport' ";
  html += "content='width=device-width, initial-scale=1'>";

  html += "<title>Smart Rainwater</title>";

  html += "<style>";

  html += "body{";
  html += "font-family:Arial;";
  html += "background:#f5f7fa;";
  html += "text-align:center;";
  html += "margin:0;";
  html += "padding:20px;";
  html += "}";

  html += ".box{";
  html += "max-width:500px;";
  html += "margin:auto;";
  html += "background:white;";
  html += "padding:20px;";
  html += "border-radius:18px;";
  html += "box-shadow:0 4px 15px rgba(0,0,0,.1);";
  html += "}";

  html += "h1{color:#1769aa;}";

  html += ".value{";
  html += "font-size:20px;";
  html += "margin:10px;";
  html += "}";

  html += "button{";
  html += "border:0;";
  html += "padding:12px 18px;";
  html += "margin:6px;";
  html += "border-radius:10px;";
  html += "font-size:15px;";
  html += "cursor:pointer;";
  html += "}";

  html += ".auto{background:#1976d2;color:white;}";
  html += ".manual{background:#555;color:white;}";
  html += ".pump{background:#2e7d32;color:white;}";
  html += ".stop{background:#c62828;color:white;}";
  html += ".open{background:#ef6c00;color:white;}";
  html += ".close{background:#6a1b9a;color:white;}";

  html += "</style>";

  html += "</head>";

  html += "<body>";

  html += "<div class='box'>";

  html += "<h1>SMART RAINWATER</h1>";

  html += "<div class='value'>";
  html += "💧 Water Level: ";
  html += String(waterLevel);
  html += "%";
  html += "</div>";

  html += "<div class='value'>";
  html += "📏 Distance: ";
  html += String(waterDistance, 1);
  html += " cm";
  html += "</div>";

  html += "<div class='value'>";
  html += "🧪 TDS: ";
  html += String(tdsValue, 0);
  html += "</div>";

  html += "<div class='value'>";
  html += "Pump: ";
  html += pumpOn ? "ON" : "OFF";
  html += "</div>";

  html += "<div class='value'>";
  html += "Drain: ";
  html += drainOpen ? "OPEN" : "CLOSED";
  html += "</div>";

  html += "<div class='value'>";
  html += "Mode: ";
  html += autoMode ? "AUTO" : "MANUAL";
  html += "</div>";

  html += "<div class='value'>";
  html += "State: ";
  html += getStateName();
  html += "</div>";

  html += "<hr>";

  html += "<h3>MODE</h3>";

  html += "<a href='/auto'>";
  html += "<button class='auto'>";
  html += "AUTO MODE";
  html += "</button>";
  html += "</a>";

  html += "<a href='/manual'>";
  html += "<button class='manual'>";
  html += "MANUAL MODE";
  html += "</button>";
  html += "</a>";

  html += "<hr>";

  html += "<h3>PUMP CONTROL</h3>";

  html += "<a href='/pump/on'>";
  html += "<button class='pump'>";
  html += "PUMP ON";
  html += "</button>";
  html += "</a>";

  html += "<a href='/pump/off'>";
  html += "<button class='stop'>";
  html += "PUMP OFF";
  html += "</button>";
  html += "</a>";

  html += "<hr>";

  html += "<h3>DRAIN SERVO</h3>";

  html += "<a href='/servo/open'>";
  html += "<button class='open'>";
  html += "SERVO OPEN";
  html += "</button>";
  html += "</a>";

  html += "<a href='/servo/close'>";
  html += "<button class='close'>";
  html += "SERVO CLOSE";
  html += "</button>";
  html += "</a>";

  html += "<hr>";

  html += "<p>";
  html += "AUTO mode controls the system automatically.";
  html += "</p>";

  html += "<p>";
  html += "Use MANUAL mode to control the pump and drain servo.";
  html += "</p>";

  html += "</div>";

  html += "</body>";

  html += "</html>";

  return html;
}

// =====================================================
// HOME
// =====================================================

void handleRoot() {

  server.send(
    200,
    "text/html",
    makeWebPage()
  );
}

// =====================================================
// PUMP ON
// =====================================================

void handlePumpOn() {

  if (!autoMode) {

    pumpON();

    server.send(
      200,
      "text/html",
      "<h2>Pump ON</h2>"
      "<a href='/'>Back</a>"
    );
  }

  else {

    server.send(
      200,
      "text/html",
      "<h2>AUTO MODE ACTIVE</h2>"
      "<p>Pump is controlled automatically.</p>"
      "<a href='/'>Back</a>"
    );
  }
}

// =====================================================
// PUMP OFF
// =====================================================

void handlePumpOff() {

  if (!autoMode) {

    pumpOFF();

    server.send(
      200,
      "text/html",
      "<h2>Pump OFF</h2>"
      "<a href='/'>Back</a>"
    );
  }

  else {

    server.send(
      200,
      "text/html",
      "<h2>AUTO MODE ACTIVE</h2>"
      "<a href='/'>Back</a>"
    );
  }
}

// =====================================================
// SERVO OPEN
// =====================================================

void handleServoOpen() {

  if (!autoMode) {

    openDrain();

    server.send(
      200,
      "text/html",
      "<h2>Drain Servo OPEN</h2>"
      "<a href='/'>Back</a>"
    );
  }

  else {

    server.send(
      200,
      "text/html",
      "<h2>AUTO MODE ACTIVE</h2>"
      "<p>Servo is controlled automatically.</p>"
      "<a href='/'>Back</a>"
    );
  }
}

// =====================================================
// SERVO CLOSE
// =====================================================

void handleServoClose() {

  if (!autoMode) {

    closeDrain();

    server.send(
      200,
      "text/html",
      "<h2>Drain Servo CLOSED</h2>"
      "<a href='/'>Back</a>"
    );
  }

  else {

    server.send(
      200,
      "text/html",
      "<h2>AUTO MODE ACTIVE</h2>"
      "<p>Servo is controlled automatically.</p>"
      "<a href='/'>Back</a>"
    );
  }
}

// =====================================================
// AUTO MODE
// =====================================================

void handleAuto() {

  autoMode = true;

  pumpOFF();

  closeDrain();

  emptyConfirmCount = 0;

  currentState =
    FILLING;

  server.send(
    200,
    "text/html",
    "<h2>AUTO MODE ENABLED</h2>"
    "<a href='/'>Back</a>"
  );

  Serial.println();
  Serial.println("AUTO MODE");
}

// =====================================================
// MANUAL MODE
// =====================================================

void handleManual() {

  autoMode = false;

  pumpOFF();

  closeDrain();

  currentState =
    FILLING;

  server.send(
    200,
    "text/html",
    "<h2>MANUAL MODE ENABLED</h2>"
    "<a href='/'>Back</a>"
  );

  Serial.println();
  Serial.println("MANUAL MODE");
}

// =====================================================
// SETUP
// =====================================================

void setup() {

  Serial.begin(115200);

  // -------------------------------
  // PIN MODES
  // -------------------------------

  pinMode(TRIG_PIN, OUTPUT);

  pinMode(ECHO_PIN, INPUT);

  pinMode(TDS_PIN, INPUT);

  pinMode(PUMP_RELAY, OUTPUT);

  pinMode(BUZZER_PIN, OUTPUT);

  pinMode(RED_LED, OUTPUT);

  pinMode(GREEN_LED, OUTPUT);

  // -------------------------------
  // INITIAL OUTPUTS
  // -------------------------------

  digitalWrite(
    PUMP_RELAY,
    RELAY_OFF_LEVEL
  );

  digitalWrite(
    RED_LED,
    LOW
  );

  digitalWrite(
    GREEN_LED,
    LOW
  );

  noTone(
    BUZZER_PIN
  );

  // -------------------------------
  // SERVO
  // -------------------------------

  drainServo.attach(
    SERVO_PIN
  );

  drainServo.write(
    SERVO_CLOSED
  );

  drainOpen = false;

  // -------------------------------
  // OLED
  // -------------------------------

  Wire.begin(
    21,
    22
  );

  if (!display.begin(
        SSD1306_SWITCHCAPVCC,
        OLED_ADDRESS
      )) {

    Serial.println(
      "OLED NOT FOUND"
    );

    while (true) {

      delay(1000);
    }
  }

  display.clearDisplay();

  display.setTextSize(1);

  display.setTextColor(
    SSD1306_WHITE
  );

  display.setCursor(
    20,
    20
  );

  display.println(
    "SMART"
  );

  display.setCursor(
    20,
    35
  );

  display.println(
    "RAINWATER"
  );

  display.display();

  delay(2000);

  // -------------------------------
  // WIFI
  // -------------------------------

  WiFi.mode(
    WIFI_AP_STA
  );

  bool apStarted =
    WiFi.softAP(
      AP_SSID,
      AP_PASSWORD
    );

  if (apStarted) {

    Serial.println(
      "SmartRain hotspot started"
    );

    Serial.print(
      "Local webpage: http://"
    );

    Serial.println(
      WiFi.softAPIP()
    );
  }

  else {

    Serial.println(
      "WARNING: SmartRain hotspot could not start"
    );
  }

  WiFi.begin(
    WIFI_SSID,
    WIFI_PASSWORD
  );

  Serial.print(
    "Connecting to router"
  );

  unsigned long wifiStart =
    millis();

  while (
    WiFi.status() != WL_CONNECTED &&
    millis() - wifiStart < 15000
  ) {

    delay(300);

    Serial.print(".");
  }

  Serial.println();

  if (
    WiFi.status() ==
    WL_CONNECTED
  ) {

    Serial.print(
      "Router connected. ESP32 IP: "
    );

    Serial.println(
      WiFi.localIP()
    );

    Blynk.config(
      BLYNK_AUTH_TOKEN
    );

    if (
      Blynk.connect(10000)
    ) {

      Serial.println(
        "Connected to Blynk Cloud"
      );
    }

    else {

      Serial.println(
        "Blynk connection pending; it will retry in loop"
      );
    }
  }

  else {

    Serial.println(
      "Router Wi-Fi not connected. Local hotspot still works."
    );

    Serial.println(
      "Blynk will connect after router Wi-Fi becomes available."
    );

    Blynk.config(
      BLYNK_AUTH_TOKEN
    );
  }

  blynkTimer.setInterval(
    1000L,
    sendBlynkData
  );

  Serial.println();
  Serial.println(
    "=============================="
  );

  Serial.println(
    "SMART RAINWATER SYSTEM"
  );

  Serial.println(
    "=============================="
  );

  // -------------------------------
  // WEB ROUTES
  // -------------------------------

  server.on(
    "/",
    handleRoot
  );

  server.on(
    "/pump/on",
    handlePumpOn
  );

  server.on(
    "/pump/off",
    handlePumpOff
  );

  server.on(
    "/servo/open",
    handleServoOpen
  );

  server.on(
    "/servo/close",
    handleServoClose
  );

  server.on(
    "/auto",
    handleAuto
  );

  server.on(
    "/manual",
    handleManual
  );

  server.begin();

  Serial.println(
    "Web server started"
  );

  Serial.println();

  Serial.println(
    "Open:"
  );

  Serial.println(
    "http://192.168.4.1"
  );
}

// =====================================================
// LOOP
// =====================================================

void loop() {

  server.handleClient();

  Blynk.run();

  blynkTimer.run();

  static unsigned long lastBlynkReconnectAttempt = 0;

  if (
    WiFi.status() == WL_CONNECTED &&
    !Blynk.connected() &&
    millis() - lastBlynkReconnectAttempt >= 10000UL
  ) {

    lastBlynkReconnectAttempt =
      millis();

    Blynk.connect(1000);
  }

  updateBuzzer();

  // -------------------------------
  // SENSOR UPDATE
  // -------------------------------

  if (
    millis() - lastSensorRead >=
    SENSOR_INTERVAL
  ) {

    lastSensorRead =
      millis();

    readSensors();

    if (autoMode) {

      automaticSystem();
    }

    updateLEDs();

    updateOLED();

    // -------------------------------
    // SERIAL MONITOR
    // -------------------------------

    Serial.print(
      "Level: "
    );

    Serial.print(
      waterLevel
    );

    Serial.print(
      "% | Distance: "
    );

    Serial.print(
      waterDistance
    );

    Serial.print(
      " cm | TDS: "
    );

    Serial.print(
      tdsValue
    );

    Serial.print(
      " | Pump: "
    );

    Serial.print(
      pumpOn ? "ON" : "OFF"
    );

    Serial.print(
      " | Drain: "
    );

    Serial.print(
      drainOpen ? "OPEN" : "CLOSED"
    );

    Serial.print(
      " | State: "
    );

    Serial.println(
      getStateName()
    );
  }
}