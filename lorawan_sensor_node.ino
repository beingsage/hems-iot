/*
 * LoRaWAN Environmental Sensor Node
 * Author: IoT Energy Team
 * Date: September 2025
 *
 * Long-range wireless sensor for remote monitoring
 * Battery-powered with sleep modes for extended life
 * 
 * Sensors:
 * - DS18B20 Temperature
 * - BME280 (Temp, Humidity, Pressure)
 * - Solar panel voltage monitoring
 * - Battery voltage monitoring
 */

#include <LoRaWan-RAK4630.h>
#include <SPI.h>
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_BME280.h>
#include <ArduinoLowPower.h>

// Pin definitions
#define ONE_WIRE_BUS 2
#define BATTERY_PIN A0
#define SOLAR_PIN A1  
#define LED_STATUS 13
#define POWER_ENABLE 3

// Sensor setup
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature ds18b20(&oneWire);
Adafruit_BME280 bme;

// LoRaWAN parameters
static uint8_t m_lora_app_data_buffer[64];
static lmh_app_data_t m_lora_app_data = {m_lora_app_data_buffer, 0, 0, 0, 0};

// Device EUI (8 bytes) - Replace with your device EUI
uint8_t nodeDeviceEUI[8] = {0x70, 0xB3, 0xD5, 0x7E, 0xD0, 0x02, 0x01, 0x23};

// Application EUI (8 bytes) - Replace with your application EUI
uint8_t nodeAppEUI[8] = {0x52, 0x69, 0x73, 0x69, 0x6E, 0x67, 0x48, 0x46};

// Application Key (16 bytes) - Replace with your application key
uint8_t nodeAppKey[16] = {0x2B, 0x7E, 0x15, 0x16, 0x28, 0xAE, 0xD2, 0xA6,
                          0xAB, 0xF7, 0x15, 0x88, 0x09, 0xCF, 0x4F, 0x3C};

// Data structure
struct SensorReading {
  float temperature_ds18b20;
  float temperature_bme;
  float humidity;
  float pressure;
  float battery_voltage;
  float solar_voltage;
  uint16_t sequence_number;
};

SensorReading sensorData;
uint16_t sequenceCounter = 0;

// Timing configuration
const uint32_t SLEEP_TIME_MS = 300000;  // 5 minutes
const uint32_t TX_INTERVAL_MS = 600000; // 10 minutes

// LoRaWAN region
lmh_param_t lora_param_init = {LORAMAC_REGION_US915};

// LoRaWAN callbacks
static lmh_callback_t lora_callbacks = {
    BoardGetBatteryLevel, BoardGetUniqueId, BoardGetRandomSeed,
    lorawan_rx_handler, lorawan_has_joined_handler, lorawan_confirm_class_handler, lorawan_join_failed_handler
};

void setup() {
  pinMode(LED_STATUS, OUTPUT);
  pinMode(POWER_ENABLE, OUTPUT);
  digitalWrite(POWER_ENABLE, HIGH); // Enable sensor power

  Serial.begin(115200);
  time_t timeout = millis();
  while (!Serial) {
    if ((millis() - timeout) < 2000) {
      delay(100);
    } else {
      break;
    }
  }

  Serial.println("LoRaWAN Environmental Sensor Node");
  Serial.println("Initializing...");

  // Initialize sensors
  ds18b20.begin();

  if (!bme.begin(0x76)) {
    Serial.println("Could not find BME280 sensor!");
  } else {
    Serial.println("BME280 initialized");
  }

  // Initialize LoRaWAN
  lora_rak4630_init();

  // Setup LoRaWAN parameters
  lmh_setDevEui(nodeDeviceEUI);
  lmh_setAppEui(nodeAppEUI);
  lmh_setAppKey(nodeAppKey);

  // Initialize LoRaWAN stack
  uint32_t err_code = lmh_init(&lora_callbacks, lora_param_init, true, CLASS_A, LORAMAC_REGION_US915);
  if (err_code != 0) {
    Serial.printf("lmh_init failed - %d\n", err_code);
    return;
  }

  // Start joining network
  lmh_join();

  Serial.println("Setup complete!");
}

void loop() {
  // Read sensors
  readSensors();

  // Prepare LoRaWAN packet
  prepareLoRaPacket();

  // Send data
  if (lmh_join_status_get() == LMH_SET) {
    sendLoRaPacket();
  } else {
    Serial.println("Not joined to LoRaWAN network yet");
  }

  // Increment sequence counter
  sequenceCounter++;

  // Enter sleep mode
  Serial.println("Entering sleep mode...");
  Serial.flush();

  digitalWrite(POWER_ENABLE, LOW); // Disable sensor power
  LowPower.sleep(SLEEP_TIME_MS);
  digitalWrite(POWER_ENABLE, HIGH); // Re-enable sensor power

  delay(2000); // Allow sensors to stabilize
}

void readSensors() {
  Serial.println("Reading sensors...");

  // Request temperature from DS18B20
  ds18b20.requestTemperatures();
  sensorData.temperature_ds18b20 = ds18b20.getTempCByIndex(0);

  // Read BME280
  sensorData.temperature_bme = bme.readTemperature();
  sensorData.humidity = bme.readHumidity();
  sensorData.pressure = bme.readPressure() / 100.0F;

  // Read battery voltage (voltage divider: 3.3V -> 2.2V max)
  int batteryRaw = analogRead(BATTERY_PIN);
  sensorData.battery_voltage = (batteryRaw * 3.3 * 2.0) / 4095.0;

  // Read solar panel voltage
  int solarRaw = analogRead(SOLAR_PIN);
  sensorData.solar_voltage = (solarRaw * 3.3 * 3.0) / 4095.0;

  sensorData.sequence_number = sequenceCounter;

  // Debug output
  Serial.printf("DS18B20 Temp: %.2f°C\n", sensorData.temperature_ds18b20);
  Serial.printf("BME Temp: %.2f°C, Humidity: %.2f%%, Pressure: %.2f hPa\n",
                sensorData.temperature_bme, sensorData.humidity, sensorData.pressure);
  Serial.printf("Battery: %.2fV, Solar: %.2fV\n", 
                sensorData.battery_voltage, sensorData.solar_voltage);
  Serial.printf("Sequence: %d\n", sensorData.sequence_number);
}

void prepareLoRaPacket() {
  // Pack sensor data into efficient binary format
  uint8_t *buffer = m_lora_app_data_buffer;
  uint8_t index = 0;

  // Temperature DS18B20 (2 bytes, 0.1°C resolution)
  int16_t temp_ds = (int16_t)(sensorData.temperature_ds18b20 * 10);
  buffer[index++] = (temp_ds >> 8) & 0xFF;
  buffer[index++] = temp_ds & 0xFF;

  // Temperature BME (2 bytes, 0.1°C resolution)
  int16_t temp_bme = (int16_t)(sensorData.temperature_bme * 10);
  buffer[index++] = (temp_bme >> 8) & 0xFF;
  buffer[index++] = temp_bme & 0xFF;

  // Humidity (1 byte, 0.5% resolution)
  buffer[index++] = (uint8_t)(sensorData.humidity * 2);

  // Pressure (2 bytes, 0.1 hPa resolution, offset by 900 hPa)
  uint16_t pressure = (uint16_t)((sensorData.pressure - 900.0) * 10);
  buffer[index++] = (pressure >> 8) & 0xFF;
  buffer[index++] = pressure & 0xFF;

  // Battery voltage (1 byte, 0.02V resolution)
  buffer[index++] = (uint8_t)(sensorData.battery_voltage * 50);

  // Solar voltage (1 byte, 0.1V resolution)
  buffer[index++] = (uint8_t)(sensorData.solar_voltage * 10);

  // Sequence number (2 bytes)
  buffer[index++] = (sensorData.sequence_number >> 8) & 0xFF;
  buffer[index++] = sensorData.sequence_number & 0xFF;

  m_lora_app_data.buffsize = index;
  m_lora_app_data.port = 2;

  Serial.printf("LoRa packet prepared, size: %d bytes\n", index);
}

void sendLoRaPacket() {
  lmh_error_status error = lmh_send(&m_lora_app_data, LMH_UNCONFIRMED_MSG);
  if (error == LMH_SUCCESS) {
    Serial.println("LoRa packet sent successfully");
    digitalWrite(LED_STATUS, HIGH);
    delay(100);
    digitalWrite(LED_STATUS, LOW);
  } else {
    Serial.printf("LoRa send failed: %d\n", error);
  }
}

// LoRaWAN callback functions
static void lorawan_rx_handler(lmh_app_data_t *app_data) {
  Serial.printf("LoRa Packet received on port %d, size:%d, rssi:%d, snr:%d\n",
                app_data->port, app_data->buffsize, app_data->rssi, app_data->snr);

  // Process downlink commands if any
  if (app_data->buffsize > 0) {
    processDownlinkCommand(app_data->buffer, app_data->buffsize);
  }
}

static void lorawan_has_joined_handler(void) {
  Serial.println("Network Joined!");

  // Blink LED to indicate successful join
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_STATUS, HIGH);
    delay(200);
    digitalWrite(LED_STATUS, LOW);
    delay(200);
  }
}

static void lorawan_join_failed_handler(void) {
  Serial.println("Join failed!");
}

static void lorawan_confirm_class_handler(DeviceClass_t Class) {
  Serial.printf("Switch to class %c done\n", "ABC"[Class]);
}

void processDownlinkCommand(uint8_t *buffer, uint8_t size) {
  if (size >= 1) {
    switch (buffer[0]) {
      case 0x01: // Request immediate reading
        Serial.println("Immediate reading requested");
        // Force immediate sensor reading and transmission
        break;

      case 0x02: // Change transmission interval
        if (size >= 3) {
          uint16_t newInterval = (buffer[1] << 8) | buffer[2];
          Serial.printf("New TX interval: %d minutes\n", newInterval);
          // Update transmission interval
        }
        break;

      case 0x03: // Reset sequence counter
        sequenceCounter = 0;
        Serial.println("Sequence counter reset");
        break;

      default:
        Serial.printf("Unknown command: 0x%02X\n", buffer[0]);
        break;
    }
  }
}

// Board-specific functions for LoRaWAN stack
uint8_t BoardGetBatteryLevel(void) {
  // Return battery level as percentage (0-254)
  float batteryPercent = ((sensorData.battery_voltage - 3.0) / (4.2 - 3.0)) * 100.0;
  batteryPercent = constrain(batteryPercent, 0, 100);
  return (uint8_t)(batteryPercent * 2.54); // Convert to 0-254 range
}

void BoardGetUniqueId(uint8_t *id) {
  // Generate unique ID based on ESP32 chip ID
  uint64_t chipid = ESP.getEfuseMac();
  for (int i = 0; i < 8; i++) {
    id[i] = (chipid >> (i * 8)) & 0xFF;
  }
}

uint32_t BoardGetRandomSeed(void) {
  return analogRead(A3); // Use floating analog pin as random seed
}
