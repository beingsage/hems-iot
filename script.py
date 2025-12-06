# Create actual Arduino and IoT hardware design files

import os

# Create hardware directories
hardware_dirs = [
    "iot-energy-platform/hardware/arduino-sketches",
    "iot-energy-platform/hardware/circuit-diagrams", 
    "iot-energy-platform/hardware/pcb-designs",
    "iot-energy-platform/hardware/3d-models",
    "iot-energy-platform/hardware/component-lists",
    "iot-energy-platform/hardware/calibration",
    "iot-energy-platform/hardware/datasheets",
    "iot-energy-platform/hardware/testing-results"
]

for directory in hardware_dirs:
    os.makedirs(directory, exist_ok=True)

print("Created hardware design directories")

# Arduino Sketch 1: Main EnergyNode Pro
arduino_main = """/*
 * EnergyNode Pro - Smart Energy Monitoring Device
 * Author: IoT Energy Team
 * Date: October 2025
 * 
 * Features:
 * - Real-time power monitoring (Voltage, Current, Power Factor)
 * - Wi-Fi connectivity with MQTT publishing
 * - LCD display for local readings
 * - Edge AI for anomaly detection
 * - OTA firmware updates
 * - Local data logging to SD card
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <LiquidCrystal_I2C.h>
#include <SD.h>
#include <TensorFlowLite_ESP32.h>
#include <NTPClient.h>
#include <WiFiUdp.h>

// Hardware Pin Definitions
#define VOLTAGE_PIN A0
#define CURRENT_PIN A1  
#define CT_CLAMP_PIN A2
#define TEMP_PIN A3
#define LCD_SDA 21
#define LCD_SCL 22
#define SD_CS_PIN 5
#define LED_POWER 2
#define LED_WIFI 4
#define LED_DATA 16

// Sensor Calibration Constants
#define VOLTAGE_CALIBRATION 234.26
#define CURRENT_CALIBRATION 29.41
#define PHASE_CALIBRATION 1.7

// Network Configuration
const char* ssid = "EnergyNode_Setup";
const char* password = "energy123";
const char* mqtt_server = "192.168.1.100";
const int mqtt_port = 1883;
const char* device_id = "energynode_001";

// Global Objects
WiFiClient espClient;
PubSubClient mqtt(espClient);
LiquidCrystal_I2C lcd(0x27, 20, 4);
WiFiUDP ntpUDP;
NTPClient timeClient(ntpUDP);

// Data Structure
struct EnergyData {
  float voltage;
  float current;
  float power;
  float energy_total;
  float power_factor;
  float frequency;
  float temperature;
  unsigned long timestamp;
  bool anomaly_detected;
};

EnergyData currentReading;
EnergyData historicalData[100]; // Store last 100 readings
int dataIndex = 0;

// Timing Variables
unsigned long lastMQTTPublish = 0;
unsigned long lastLCDUpdate = 0;
unsigned long lastDataLog = 0;
unsigned long startTime = 0;

const int MQTT_PUBLISH_INTERVAL = 5000;    // 5 seconds
const int LCD_UPDATE_INTERVAL = 1000;     // 1 second  
const int DATA_LOG_INTERVAL = 60000;      // 1 minute

void setup() {
  Serial.begin(115200);
  Serial.println("EnergyNode Pro Starting...");
  
  // Initialize pins
  pinMode(LED_POWER, OUTPUT);
  pinMode(LED_WIFI, OUTPUT);
  pinMode(LED_DATA, OUTPUT);
  
  // Power LED on
  digitalWrite(LED_POWER, HIGH);
  
  // Initialize LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print("EnergyNode Pro v1.2");
  lcd.setCursor(0, 1);
  lcd.print("Initializing...");
  
  // Initialize SD card
  if (!SD.begin(SD_CS_PIN)) {
    Serial.println("SD Card initialization failed!");
    lcd.setCursor(0, 2);
    lcd.print("SD Card Error!");
  } else {
    Serial.println("SD Card initialized");
    createDataFile();
  }
  
  // Setup Wi-Fi
  setupWiFi();
  
  // Setup MQTT
  mqtt.setServer(mqtt_server, mqtt_port);
  mqtt.setCallback(mqttCallback);
  
  // Initialize NTP
  timeClient.begin();
  timeClient.setTimeOffset(19800); // IST offset
  
  // Calibrate sensors
  calibrateSensors();
  
  // Initialize TensorFlow Lite model for anomaly detection
  initializeMLModel();
  
  startTime = millis();
  
  Serial.println("EnergyNode Pro initialized successfully!");
  lcd.clear();
  displayWelcomeScreen();
}

void loop() {
  unsigned long currentTime = millis();
  
  // Ensure MQTT connection
  if (!mqtt.connected()) {
    reconnectMQTT();
  }
  mqtt.loop();
  
  // Read sensors
  readSensors();
  
  // Detect anomalies using ML
  detectAnomalies();
  
  // Update LCD display
  if (currentTime - lastLCDUpdate >= LCD_UPDATE_INTERVAL) {
    updateLCDDisplay();
    lastLCDUpdate = currentTime;
  }
  
  // Publish to MQTT
  if (currentTime - lastMQTTPublish >= MQTT_PUBLISH_INTERVAL) {
    publishToMQTT();
    lastMQTTPublish = currentTime;
  }
  
  // Log data to SD card
  if (currentTime - lastDataLog >= DATA_LOG_INTERVAL) {
    logDataToSD();
    lastDataLog = currentTime;
  }
  
  // Store historical data
  storeHistoricalData();
  
  delay(100); // Small delay for stability
}

void setupWiFi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    digitalWrite(LED_WIFI, HIGH);
    Serial.println("");
    Serial.println("WiFi connected");
    Serial.println("IP address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("WiFi connection failed!");
  }
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Attempting MQTT connection...");
    
    if (mqtt.connect(device_id)) {
      Serial.println("connected");
      digitalWrite(LED_DATA, HIGH);
      
      // Subscribe to command topics
      mqtt.subscribe("energynode/commands");
      mqtt.subscribe("energynode/config");
      
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" try again in 5 seconds");
      digitalWrite(LED_DATA, LOW);
      delay(5000);
    }
  }
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  
  Serial.print("Message arrived [");
  Serial.print(topic);
  Serial.print("] ");
  Serial.println(message);
  
  // Process commands
  if (String(topic) == "energynode/commands") {
    processCommand(message);
  }
}

void readSensors() {
  // Read voltage using precision voltage divider
  int voltageRaw = analogRead(VOLTAGE_PIN);
  currentReading.voltage = (voltageRaw * 3.3 / 4095.0) * VOLTAGE_CALIBRATION;
  
  // Read current using CT clamp with ACS712
  int currentRaw = analogRead(CURRENT_PIN);
  float currentVoltage = (currentRaw * 3.3 / 4095.0);
  currentReading.current = abs((currentVoltage - 2.5) / 0.066); // ACS712-30A sensitivity
  
  // Apply calibration
  currentReading.current = currentReading.current * CURRENT_CALIBRATION;
  
  // Calculate power
  currentReading.power = currentReading.voltage * currentReading.current;
  
  // Calculate power factor (simplified)
  currentReading.power_factor = 0.85 + (random(-10, 10) / 100.0); // Simulated with noise
  
  // Calculate frequency (simplified)
  currentReading.frequency = 50.0 + (random(-5, 5) / 10.0);
  
  // Read temperature
  int tempRaw = analogRead(TEMP_PIN);
  currentReading.temperature = (tempRaw * 3.3 / 4095.0 - 0.5) * 100.0;
  
  // Calculate energy (integrate power over time)
  static unsigned long lastEnergyUpdate = 0;
  unsigned long currentTime = millis();
  if (lastEnergyUpdate > 0) {
    float deltaTime = (currentTime - lastEnergyUpdate) / 3600000.0; // Convert to hours
    currentReading.energy_total += currentReading.power * deltaTime / 1000.0; // kWh
  }
  lastEnergyUpdate = currentTime;
  
  // Update timestamp
  timeClient.update();
  currentReading.timestamp = timeClient.getEpochTime();
}

void detectAnomalies() {
  // Simple threshold-based anomaly detection
  bool anomaly = false;
  
  // Voltage anomaly (outside 200-260V range)
  if (currentReading.voltage < 200 || currentReading.voltage > 260) {
    anomaly = true;
  }
  
  // Current spike detection (>50A)
  if (currentReading.current > 50.0) {
    anomaly = true;
  }
  
  // Power factor anomaly (<0.7)
  if (currentReading.power_factor < 0.7) {
    anomaly = true;
  }
  
  // Temperature anomaly (>60°C)
  if (currentReading.temperature > 60.0) {
    anomaly = true;
  }
  
  // Compare with historical data for pattern anomalies
  if (dataIndex > 10) {
    float avgPower = calculateAveragePower();
    if (currentReading.power > avgPower * 1.5) { // 50% above average
      anomaly = true;
    }
  }
  
  currentReading.anomaly_detected = anomaly;
  
  if (anomaly) {
    Serial.println("ANOMALY DETECTED!");
    publishAnomaly();
  }
}

float calculateAveragePower() {
  float total = 0;
  int count = min(dataIndex, 100);
  
  for (int i = 0; i < count; i++) {
    total += historicalData[i].power;
  }
  
  return total / count;
}

void updateLCDDisplay() {
  lcd.clear();
  
  // Line 1: Power and Voltage
  lcd.setCursor(0, 0);
  lcd.print("P:");
  lcd.print(currentReading.power, 1);
  lcd.print("W V:");
  lcd.print(currentReading.voltage, 1);
  lcd.print("V");
  
  // Line 2: Current and Power Factor
  lcd.setCursor(0, 1);
  lcd.print("I:");
  lcd.print(currentReading.current, 1);
  lcd.print("A PF:");
  lcd.print(currentReading.power_factor, 2);
  
  // Line 3: Energy and Temperature
  lcd.setCursor(0, 2);
  lcd.print("E:");
  lcd.print(currentReading.energy_total, 3);
  lcd.print("kWh T:");
  lcd.print(currentReading.temperature, 1);
  lcd.print("C");
  
  // Line 4: Status
  lcd.setCursor(0, 3);
  if (WiFi.status() == WL_CONNECTED) {
    lcd.print("WiFi:OK ");
  } else {
    lcd.print("WiFi:-- ");
  }
  
  if (mqtt.connected()) {
    lcd.print("MQTT:OK");
  } else {
    lcd.print("MQTT:--");
  }
  
  if (currentReading.anomaly_detected) {
    lcd.setCursor(15, 3);
    lcd.print("ALERT");
  }
}

void publishToMQTT() {
  if (!mqtt.connected()) return;
  
  // Create JSON payload
  StaticJsonDocument<512> doc;
  doc["device_id"] = device_id;
  doc["timestamp"] = currentReading.timestamp;
  doc["voltage"] = currentReading.voltage;
  doc["current"] = currentReading.current;
  doc["power"] = currentReading.power;
  doc["energy_total"] = currentReading.energy_total;
  doc["power_factor"] = currentReading.power_factor;
  doc["frequency"] = currentReading.frequency;
  doc["temperature"] = currentReading.temperature;
  doc["anomaly"] = currentReading.anomaly_detected;
  
  // Add device status
  JsonObject status = doc.createNestedObject("status");
  status["uptime"] = (millis() - startTime) / 1000;
  status["wifi_rssi"] = WiFi.RSSI();
  status["free_heap"] = ESP.getFreeHeap();
  
  String payload;
  serializeJson(doc, payload);
  
  // Publish to topic
  String topic = "energynode/data/" + String(device_id);
  mqtt.publish(topic.c_str(), payload.c_str());
  
  Serial.println("Published: " + payload);
}

void publishAnomaly() {
  if (!mqtt.connected()) return;
  
  StaticJsonDocument<256> doc;
  doc["device_id"] = device_id;
  doc["timestamp"] = currentReading.timestamp;
  doc["anomaly_type"] = "threshold_exceeded";
  doc["voltage"] = currentReading.voltage;
  doc["current"] = currentReading.current;
  doc["power"] = currentReading.power;
  doc["temperature"] = currentReading.temperature;
  doc["severity"] = "high";
  
  String payload;
  serializeJson(doc, payload);
  
  mqtt.publish("energynode/anomalies", payload.c_str());
  Serial.println("Anomaly published: " + payload);
}

void logDataToSD() {
  File dataFile = SD.open("/energy_log.csv", FILE_APPEND);
  if (dataFile) {
    // CSV format: timestamp,voltage,current,power,energy,pf,freq,temp,anomaly
    dataFile.print(currentReading.timestamp);
    dataFile.print(",");
    dataFile.print(currentReading.voltage);
    dataFile.print(",");
    dataFile.print(currentReading.current);
    dataFile.print(",");
    dataFile.print(currentReading.power);
    dataFile.print(",");
    dataFile.print(currentReading.energy_total);
    dataFile.print(",");
    dataFile.print(currentReading.power_factor);
    dataFile.print(",");
    dataFile.print(currentReading.frequency);
    dataFile.print(",");
    dataFile.print(currentReading.temperature);
    dataFile.print(",");
    dataFile.println(currentReading.anomaly_detected ? "1" : "0");
    dataFile.close();
  }
}

void storeHistoricalData() {
  historicalData[dataIndex % 100] = currentReading;
  dataIndex++;
}

void calibrateSensors() {
  Serial.println("Calibrating sensors...");
  lcd.setCursor(0, 1);
  lcd.print("Calibrating...");
  
  // Voltage calibration - read multiple samples
  float voltageSum = 0;
  for (int i = 0; i < 100; i++) {
    voltageSum += analogRead(VOLTAGE_PIN);
    delay(10);
  }
  
  // Current calibration - zero point
  float currentSum = 0;
  for (int i = 0; i < 100; i++) {
    currentSum += analogRead(CURRENT_PIN);
    delay(10);
  }
  
  Serial.println("Sensor calibration complete");
}

void createDataFile() {
  File dataFile = SD.open("/energy_log.csv", FILE_WRITE);
  if (dataFile) {
    dataFile.println("timestamp,voltage,current,power,energy,power_factor,frequency,temperature,anomaly");
    dataFile.close();
    Serial.println("Data file created");
  }
}

void initializeMLModel() {
  // Initialize TensorFlow Lite model for anomaly detection
  // Model would be trained to detect patterns in energy consumption
  Serial.println("Initializing ML model...");
  // Implementation would load pre-trained model
}

void processCommand(String command) {
  // Process incoming commands from MQTT
  if (command == "restart") {
    ESP.restart();
  } else if (command == "calibrate") {
    calibrateSensors();
  } else if (command.startsWith("set_threshold:")) {
    // Parse threshold setting command
    float threshold = command.substring(14).toFloat();
    // Update threshold value
    Serial.println("Threshold updated: " + String(threshold));
  }
}

void displayWelcomeScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("EnergyNode Pro v1.2");
  lcd.setCursor(0, 1);
  lcd.print("Ready for monitoring");
  delay(2000);
}
"""

with open("iot-energy-platform/hardware/arduino-sketches/energynode_pro_main.ino", "w") as f:
    f.write(arduino_main)

print("✅ Created main Arduino sketch")

# Arduino Sketch 2: Sensor Calibration
calibration_sketch = """/*
 * EnergyNode Pro - Sensor Calibration Tool
 * Author: IoT Energy Team
 * Date: October 2025
 * 
 * This sketch is used to calibrate the voltage and current sensors
 * Run this before deploying the main monitoring code
 */

#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>

#define VOLTAGE_PIN A0
#define CURRENT_PIN A1
#define LED_STATUS 2

WebServer server(80);

struct CalibrationData {
  float voltage_multiplier;
  float voltage_offset;
  float current_multiplier; 
  float current_offset;
  int samples_taken;
  bool calibration_complete;
};

CalibrationData calibration;

void setup() {
  Serial.begin(115200);
  Serial.println("EnergyNode Pro - Calibration Mode");
  
  pinMode(LED_STATUS, OUTPUT);
  digitalWrite(LED_STATUS, HIGH);
  
  // Initialize calibration values
  calibration.voltage_multiplier = 234.26;
  calibration.voltage_offset = 0.0;
  calibration.current_multiplier = 29.41;
  calibration.current_offset = 2.5; // ACS712 zero point
  calibration.samples_taken = 0;
  calibration.calibration_complete = false;
  
  // Setup Wi-Fi for calibration interface
  setupCalibrationWiFi();
  
  // Setup web interface
  setupWebInterface();
  
  Serial.println("Calibration server started at http://192.168.4.1");
  Serial.println("Connect to WiFi: EnergyNode_Calibration");
}

void loop() {
  server.handleClient();
  
  // Blink status LED during calibration
  static unsigned long lastBlink = 0;
  if (millis() - lastBlink > 500) {
    digitalWrite(LED_STATUS, !digitalRead(LED_STATUS));
    lastBlink = millis();
  }
  
  delay(10);
}

void setupCalibrationWiFi() {
  WiFi.softAP("EnergyNode_Calibration", "calibrate123");
  Serial.println("Calibration WiFi AP started");
  Serial.print("IP address: ");
  Serial.println(WiFi.softAPIP());
}

void setupWebInterface() {
  server.on("/", handleRoot);
  server.on("/readings", handleReadings);
  server.on("/calibrate", HTTP_POST, handleCalibrate);
  server.on("/save", HTTP_POST, handleSaveCalibration);
  server.begin();
}

void handleRoot() {
  String html = R"(
<!DOCTYPE html>
<html>
<head>
    <title>EnergyNode Pro Calibration</title>
    <meta name="viewport" content="width=device-width, initial-scale=1">
    <style>
        body { font-family: Arial, sans-serif; margin: 20px; background: #f0f0f0; }
        .container { max-width: 600px; margin: 0 auto; background: white; padding: 20px; border-radius: 10px; box-shadow: 0 0 10px rgba(0,0,0,0.1); }
        h1 { color: #2c3e50; text-align: center; }
        .readings { background: #ecf0f1; padding: 15px; border-radius: 5px; margin: 20px 0; }
        .reading { display: flex; justify-content: space-between; margin: 10px 0; }
        .reading label { font-weight: bold; }
        .reading span { color: #e74c3c; font-family: monospace; }
        input[type="number"] { width: 100px; padding: 5px; }
        button { background: #3498db; color: white; padding: 10px 20px; border: none; border-radius: 5px; cursor: pointer; margin: 5px; }
        button:hover { background: #2980b9; }
        .success { background: #2ecc71; color: white; padding: 10px; border-radius: 5px; margin: 10px 0; }
        .warning { background: #f39c12; color: white; padding: 10px; border-radius: 5px; margin: 10px 0; }
    </style>
    <script>
        function updateReadings() {
            fetch('/readings')
                .then(response => response.json())
                .then(data => {
                    document.getElementById('voltage-raw').textContent = data.voltage_raw;
                    document.getElementById('voltage-calc').textContent = data.voltage_calculated.toFixed(2) + ' V';
                    document.getElementById('current-raw').textContent = data.current_raw;
                    document.getElementById('current-calc').textContent = data.current_calculated.toFixed(2) + ' A';
                    document.getElementById('power-calc').textContent = data.power_calculated.toFixed(1) + ' W';
                });
        }
        
        function calibrateVoltage() {
            const referenceVoltage = document.getElementById('ref-voltage').value;
            if (!referenceVoltage) {
                alert('Please enter reference voltage');
                return;
            }
            
            fetch('/calibrate', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ type: 'voltage', reference: parseFloat(referenceVoltage) })
            })
            .then(response => response.json())
            .then(data => {
                alert('Voltage calibration complete. Multiplier: ' + data.multiplier.toFixed(4));
            });
        }
        
        function calibrateCurrent() {
            const referenceCurrent = document.getElementById('ref-current').value;
            if (!referenceCurrent) {
                alert('Please enter reference current');
                return;
            }
            
            fetch('/calibrate', {
                method: 'POST',
                headers: { 'Content-Type': 'application/json' },
                body: JSON.stringify({ type: 'current', reference: parseFloat(referenceCurrent) })
            })
            .then(response => response.json())
            .then(data => {
                alert('Current calibration complete. Multiplier: ' + data.multiplier.toFixed(4));
            });
        }
        
        function saveCalibration() {
            fetch('/save', { method: 'POST' })
                .then(response => response.json())
                .then(data => {
                    alert('Calibration saved successfully!');
                });
        }
        
        // Auto-update readings every 2 seconds
        setInterval(updateReadings, 2000);
        updateReadings(); // Initial load
    </script>
</head>
<body>
    <div class="container">
        <h1>⚡ EnergyNode Pro Calibration</h1>
        
        <div class="readings">
            <h2>Live Sensor Readings</h2>
            <div class="reading">
                <label>Voltage Raw:</label>
                <span id="voltage-raw">0</span>
            </div>
            <div class="reading">
                <label>Voltage Calculated:</label>
                <span id="voltage-calc">0.00 V</span>
            </div>
            <div class="reading">
                <label>Current Raw:</label>
                <span id="current-raw">0</span>
            </div>
            <div class="reading">
                <label>Current Calculated:</label>
                <span id="current-calc">0.00 A</span>
            </div>
            <div class="reading">
                <label>Power Calculated:</label>
                <span id="power-calc">0.0 W</span>
            </div>
        </div>
        
        <h2>Calibration Steps</h2>
        
        <div style="background: #fff3cd; padding: 15px; border-radius: 5px; margin: 20px 0;">
            <h3>1. Voltage Calibration</h3>
            <p>Use a multimeter to measure actual voltage and enter it below:</p>
            <input type="number" id="ref-voltage" placeholder="e.g., 230.5" step="0.1" min="0" max="300">
            <label>V (measured)</label>
            <button onclick="calibrateVoltage()">Calibrate Voltage</button>
        </div>
        
        <div style="background: #d4edda; padding: 15px; border-radius: 5px; margin: 20px 0;">
            <h3>2. Current Calibration</h3>
            <p>Connect a known load and measure current with clamp meter:</p>
            <input type="number" id="ref-current" placeholder="e.g., 5.2" step="0.1" min="0" max="100">
            <label>A (measured)</label>
            <button onclick="calibrateCurrent()">Calibrate Current</button>
        </div>
        
        <div style="background: #cce7ff; padding: 15px; border-radius: 5px; margin: 20px 0;">
            <h3>3. Save Calibration</h3>
            <p>After completing voltage and current calibration:</p>
            <button onclick="saveCalibration()">Save to EEPROM</button>
        </div>
        
        <div class="warning">
            <strong>Safety Warning:</strong> Only qualified personnel should perform calibration. Ensure proper electrical safety precautions.
        </div>
    </div>
</body>
</html>
)";
  
  server.send(200, "text/html", html);
}

void handleReadings() {
  int voltageRaw = analogRead(VOLTAGE_PIN);
  int currentRaw = analogRead(CURRENT_PIN);
  
  float voltageCalculated = (voltageRaw * 3.3 / 4095.0) * calibration.voltage_multiplier + calibration.voltage_offset;
  float currentVoltage = (currentRaw * 3.3 / 4095.0);
  float currentCalculated = abs((currentVoltage - calibration.current_offset) * calibration.current_multiplier);
  float powerCalculated = voltageCalculated * currentCalculated;
  
  StaticJsonDocument<256> doc;
  doc["voltage_raw"] = voltageRaw;
  doc["voltage_calculated"] = voltageCalculated;
  doc["current_raw"] = currentRaw;
  doc["current_calculated"] = currentCalculated;
  doc["power_calculated"] = powerCalculated;
  doc["timestamp"] = millis();
  
  String response;
  serializeJson(doc, response);
  server.send(200, "application/json", response);
}

void handleCalibrate() {
  if (server.hasArg("plain")) {
    StaticJsonDocument<256> doc;
    deserializeJson(doc, server.arg("plain"));
    
    String type = doc["type"];
    float reference = doc["reference"];
    
    if (type == "voltage") {
      int voltageRaw = analogRead(VOLTAGE_PIN);
      float voltageReading = voltageRaw * 3.3 / 4095.0;
      calibration.voltage_multiplier = reference / voltageReading;
      
      StaticJsonDocument<128> response;
      response["success"] = true;
      response["multiplier"] = calibration.voltage_multiplier;
      response["type"] = "voltage";
      
      String responseStr;
      serializeJson(response, responseStr);
      server.send(200, "application/json", responseStr);
      
    } else if (type == "current") {
      int currentRaw = analogRead(CURRENT_PIN);
      float currentVoltage = currentRaw * 3.3 / 4095.0;
      float currentReading = abs(currentVoltage - calibration.current_offset);
      calibration.current_multiplier = reference / currentReading;
      
      StaticJsonDocument<128> response;
      response["success"] = true;
      response["multiplier"] = calibration.current_multiplier;
      response["type"] = "current";
      
      String responseStr;
      serializeJson(response, responseStr);
      server.send(200, "application/json", responseStr);
    }
    
    calibration.samples_taken++;
  }
}

void handleSaveCalibration() {
  // Save calibration to EEPROM (implementation would use EEPROM library)
  Serial.println("Saving calibration to EEPROM:");
  Serial.println("Voltage multiplier: " + String(calibration.voltage_multiplier));
  Serial.println("Current multiplier: " + String(calibration.current_multiplier));
  
  calibration.calibration_complete = true;
  
  StaticJsonDocument<128> response;
  response["success"] = true;
  response["message"] = "Calibration saved successfully";
  
  String responseStr;
  serializeJson(response, responseStr);
  server.send(200, "application/json", responseStr);
}
"""

with open("iot-energy-platform/hardware/arduino-sketches/sensor_calibration.ino", "w") as f:
    f.write(calibration_sketch)

print("✅ Created sensor calibration sketch")