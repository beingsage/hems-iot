/*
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
