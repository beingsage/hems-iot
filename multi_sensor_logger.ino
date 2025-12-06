/*
 * Multi-Sensor IoT Data Logger
 * Author: IoT Energy Team  
 * Date: September 2025
 *
 * Sensors supported:
 * - DHT22 (Temperature & Humidity)
 * - BMP280 (Pressure & Temperature)
 * - LDR (Light level)
 * - PIR (Motion detection) 
 * - MQ135 (Air quality)
 * - Ultrasonic (Distance)
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include <Wire.h>
#include <SD.h>

// Pin Definitions
#define DHT_PIN 4
#define DHT_TYPE DHT22
#define BMP_SDA 21
#define BMP_SCL 22
#define LDR_PIN A0
#define PIR_PIN 2
#define MQ135_PIN A1
#define TRIG_PIN 5
#define ECHO_PIN 18
#define SD_CS 15
#define LED_STATUS 16

// Sensor Objects
DHT dht(DHT_PIN, DHT_TYPE);
Adafruit_BMP280 bmp;

// WiFi & MQTT
const char* ssid = "IoT_Sensors_WiFi";
const char* password = "sensors123";
const char* mqtt_server = "192.168.1.50";
WiFiClient espClient;
PubSubClient mqtt(espClient);

// Data Structure
struct SensorData {
  float temperature_dht;
  float temperature_bmp;
  float humidity;
  float pressure;
  int light_level;
  bool motion_detected;
  int air_quality;
  float distance_cm;
  unsigned long timestamp;
  String device_id;
};

SensorData currentData;
const String DEVICE_ID = "multisensor_001";

// Timing
unsigned long lastReading = 0;
unsigned long lastMQTTPublish = 0;
const int READING_INTERVAL = 2000;  // 2 seconds
const int MQTT_INTERVAL = 10000;    // 10 seconds

void setup() {
  Serial.begin(115200);
  Serial.println("Multi-Sensor IoT Data Logger Starting...");

  pinMode(PIR_PIN, INPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_STATUS, OUTPUT);

  // Initialize sensors
  dht.begin();

  if (!bmp.begin(0x76)) {
    Serial.println("Could not find BMP280 sensor!");
  } else {
    Serial.println("BMP280 sensor initialized");
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16,
                    Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
  }

  // Initialize SD card
  if (!SD.begin(SD_CS)) {
    Serial.println("SD Card initialization failed!");
  } else {
    Serial.println("SD Card initialized");
    createLogFile();
  }

  // Setup WiFi and MQTT
  setupWiFi();
  mqtt.setServer(mqtt_server, 1883);

  currentData.device_id = DEVICE_ID;

  Serial.println("Multi-sensor setup complete!");
  digitalWrite(LED_STATUS, HIGH);
}

void loop() {
  unsigned long currentTime = millis();

  // Read sensors
  if (currentTime - lastReading >= READING_INTERVAL) {
    readAllSensors();
    logDataToSD();
    lastReading = currentTime;
  }

  // Publish to MQTT
  if (currentTime - lastMQTTPublish >= MQTT_INTERVAL) {
    if (!mqtt.connected()) {
      reconnectMQTT();
    }
    publishSensorData();
    lastMQTTPublish = currentTime;
  }

  mqtt.loop();

  // Blink status LED
  digitalWrite(LED_STATUS, (currentTime % 1000) < 100);

  delay(100);
}

void readAllSensors() {
  // DHT22 - Temperature and Humidity
  currentData.temperature_dht = dht.readTemperature();
  currentData.humidity = dht.readHumidity();

  // BMP280 - Pressure and Temperature
  currentData.temperature_bmp = bmp.readTemperature();
  currentData.pressure = bmp.readPressure() / 100.0F; // Convert to hPa

  // LDR - Light Level (0-4095)
  int ldrRaw = analogRead(LDR_PIN);
  currentData.light_level = map(ldrRaw, 0, 4095, 0, 100); // Convert to percentage

  // PIR - Motion Detection
  currentData.motion_detected = digitalRead(PIR_PIN);

  // MQ135 - Air Quality
  int aqRaw = analogRead(MQ135_PIN);
  currentData.air_quality = map(aqRaw, 0, 4095, 0, 500); // Simplified PPM conversion

  // Ultrasonic - Distance
  currentData.distance_cm = readUltrasonic();

  // Timestamp
  currentData.timestamp = millis();

  // Debug output
  Serial.println("=== Sensor Readings ===");
  Serial.printf("DHT Temp: %.2f°C, Humidity: %.2f%%\n", 
                currentData.temperature_dht, currentData.humidity);
  Serial.printf("BMP Temp: %.2f°C, Pressure: %.2f hPa\n", 
                currentData.temperature_bmp, currentData.pressure);
  Serial.printf("Light: %d%%, Motion: %s\n", 
                currentData.light_level, currentData.motion_detected ? "YES" : "NO");
  Serial.printf("Air Quality: %d PPM, Distance: %.2f cm\n", 
                currentData.air_quality, currentData.distance_cm);
  Serial.println("=====================");
}

float readUltrasonic() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout

  if (duration == 0) {
    return -1; // No echo received
  }

  float distance = (duration * 0.034) / 2; // Convert to cm
  return distance;
}

void setupWiFi() {
  delay(10);
  Serial.println();
  Serial.print("Connecting to ");
  Serial.println(ssid);

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("");
  Serial.println("WiFi connected");
  Serial.println("IP address: ");
  Serial.println(WiFi.localIP());
}

void reconnectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Attempting MQTT connection...");

    if (mqtt.connect(DEVICE_ID.c_str())) {
      Serial.println("connected");

      // Subscribe to commands
      mqtt.subscribe("sensors/commands");

    } else {
      Serial.print("failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" try again in 5 seconds");
      delay(5000);
    }
  }
}

void publishSensorData() {
  StaticJsonDocument<512> doc;

  doc["device_id"] = currentData.device_id;
  doc["timestamp"] = currentData.timestamp;

  // Temperature readings
  JsonObject temp = doc.createNestedObject("temperature");
  temp["dht22"] = currentData.temperature_dht;
  temp["bmp280"] = currentData.temperature_bmp;
  temp["unit"] = "celsius";

  // Other sensor data
  doc["humidity"] = currentData.humidity;
  doc["pressure"] = currentData.pressure;
  doc["light_level"] = currentData.light_level;
  doc["motion_detected"] = currentData.motion_detected;
  doc["air_quality_ppm"] = currentData.air_quality;
  doc["distance_cm"] = currentData.distance_cm;

  // Device status
  JsonObject status = doc.createNestedObject("status");
  status["wifi_rssi"] = WiFi.RSSI();
  status["free_heap"] = ESP.getFreeHeap();
  status["uptime"] = millis() / 1000;

  String payload;
  serializeJson(doc, payload);

  mqtt.publish("sensors/data", payload.c_str());
  Serial.println("Data published to MQTT");
}

void logDataToSD() {
  File dataFile = SD.open("/sensor_log.csv", FILE_APPEND);
  if (dataFile) {
    // CSV format: timestamp,temp_dht,temp_bmp,humidity,pressure,light,motion,airq,distance
    dataFile.print(currentData.timestamp);
    dataFile.print(",");
    dataFile.print(currentData.temperature_dht);
    dataFile.print(",");
    dataFile.print(currentData.temperature_bmp);
    dataFile.print(",");
    dataFile.print(currentData.humidity);
    dataFile.print(",");
    dataFile.print(currentData.pressure);
    dataFile.print(",");
    dataFile.print(currentData.light_level);
    dataFile.print(",");
    dataFile.print(currentData.motion_detected ? 1 : 0);
    dataFile.print(",");
    dataFile.print(currentData.air_quality);
    dataFile.print(",");
    dataFile.println(currentData.distance_cm);
    dataFile.close();
  }
}

void createLogFile() {
  File dataFile = SD.open("/sensor_log.csv", FILE_WRITE);
  if (dataFile) {
    dataFile.println("timestamp,temp_dht,temp_bmp,humidity,pressure,light,motion,air_quality,distance");
    dataFile.close();
    Serial.println("Log file created");
  }
}
