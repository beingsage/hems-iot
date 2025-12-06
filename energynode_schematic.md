# 🔌 EnergyNode Pro - Circuit Diagrams & Schematics

## 📐 Main Circuit Schematic

### Power Supply Circuit
```
    12V DC INPUT
         │
    ┌────┴────┐
    │ LM2596  │ Buck Converter (12V → 5V)
    │ Module  │
    └────┬────┘
         │ 5V
    ┌────┴────┐
    │ AMS1117 │ Linear Regulator (5V → 3.3V)
    │   3.3V  │
    └────┬────┘
         │ 3.3V
    ┌────┴────┐
    │  ESP32  │ Main MCU
    │  -S3    │
    └─────────┘
```

### Voltage Sensing Circuit
```
    AC INPUT (230V)        ┌─────────────── To ESP32 A0
         │                 │
         │ 230V       ┌────┴────┐
    ┌────┴────┐       │  10kΩ   │
    │ ZMPT101B│  2.5V │         │    ┌─────────┐
    │ Voltage │ ──────┼─────────┼────┤ 0-3.3V  │
    │ Sensor  │       │         │    │ Range   │
    └─────────┘       │  4.7kΩ  │    └─────────┘
                      │         │
                      └─────────┴─── GND
                           │
                        Voltage Divider

    Component Values:
    - ZMPT101B: 1000:1000 transformer
    - R1: 10kΩ precision resistor (±1%)
    - R2: 4.7kΩ precision resistor (±1%)  
    - C1: 100nF filter capacitor
```

### Current Sensing Circuit (CT Clamp)
```
    MAIN WIRE (Load Current)
         │
    ┌────┴────┐
    │   CT    │ Current Transformer 100A:50mA
    │  Clamp  │ 
    └────┬────┘
         │ 50mA max
         │
    ┌────┴────┐    2.5V bias    ┌─────────────── To ESP32 A1
    │  33Ω    │ ───────┬────────┤
    │ Burden  │        │        │    ┌─────────┐
    │Resistor │        │ 10kΩ   │    │ ACS712  │ Alternative
    └─────────┘     ───┼────    │    │ 30A     │ Hall Sensor
                    ───┼────    │    │ Module  │
                       │ 10kΩ   │    └─────────┘
                    ───┴─── GND │
                               │
                          Bias Network

    CT Clamp Specifications:
    - Ratio: 100A:50mA (2000:1)
    - Accuracy: ±1% from 5A to 100A
    - Frequency: 50/60Hz ±0.1Hz
    - Burden Resistor: 33Ω ±1%
```

### Temperature Sensing
```
    3.3V ────┬──────────────── To ESP32 A3
             │
        ┌────┴────┐
        │ DS18B20 │ Digital Temperature
        │ Sensor  │ (Alternative)
        └────┬────┘
             │
          4.7kΩ Pull-up
             │
           GND

    OR Analog Option:

    3.3V ────┬──────────────── To ESP32 A3  
             │
        ┌────┴────┐
        │ LM35DZ  │ Analog Temperature
        │ Sensor  │ 10mV/°C
        └─────────┘
             │
           GND
```

### LCD Display Interface (I2C)
```
    ESP32-S3          LCD 20x4 (I2C)
    ┌─────────┐       ┌─────────────┐
    │  GPIO21 ├───────┤ SDA         │
    │  (SDA)  │       │             │
    │  GPIO22 ├───────┤ SCL         │
    │  (SCL)  │       │             │
    │   3.3V  ├───────┤ VCC         │
    │   GND   ├───────┤ GND         │
    └─────────┘       └─────────────┘

    Pull-up resistors: 4.7kΩ on SDA/SCL lines
    LCD Address: 0x27 (default PCF8574)
```

### SD Card Interface (SPI)
```
    ESP32-S3          MicroSD Module
    ┌─────────┐       ┌─────────────┐
    │  GPIO23 ├───────┤ MOSI        │
    │  GPIO19 ├───────┤ MISO        │
    │  GPIO18 ├───────┤ SCK         │
    │  GPIO5  ├───────┤ CS          │
    │   3.3V  ├───────┤ VCC         │
    │   GND   ├───────┤ GND         │
    └─────────┘       └─────────────┘

    Max SPI Speed: 25MHz
    Card Support: Up to 32GB SDHC
```

### LED Indicators
```
    ESP32-S3
    ┌─────────┐
    │  GPIO2  ├─── 220Ω ──┬── LED (Power) ──── GND
    │  GPIO4  ├─── 220Ω ──┬── LED (WiFi)  ──── GND  
    │  GPIO16 ├─── 220Ω ──┬── LED (Data)  ──── GND
    └─────────┘

    LED Colors:
    - Power: Green (always on when powered)
    - WiFi: Blue (on when connected)
    - Data: Red (blinks during MQTT transmission)
```

## 🔧 PCB Layout Concept

### Layer Stack-up (4-layer PCB)
```
Layer 1: Top Components & Routing
Layer 2: Ground Plane (GND)
Layer 3: Power Plane (3.3V/5V)
Layer 4: Bottom Routing & Components

PCB Specifications:
- Size: 100mm x 80mm
- Thickness: 1.6mm
- Copper: 1oz (35μm)
- Via: 0.2mm drill, 0.4mm pad
- Minimum trace width: 0.1mm
- Minimum spacing: 0.1mm
```

### Component Placement (Top View)
```
    ┌─────────────────────────────────────────────────────────────┐
    │                    EnergyNode Pro v1.0                     │
    │  ┌─────────────┐  ┌────────────────┐  ┌─────────────────┐  │
    │  │   Power     │  │     ESP32-S3   │  │   Voltage       │  │
    │  │  Supply     │  │      MCU       │  │   Sensor        │  │
    │  │   (Buck)    │  │                │  │   Circuit       │  │
    │  └─────────────┘  └────────────────┘  └─────────────────┘  │
    │                                                           │
    │  ┌─────────────┐  ┌────────────────┐  ┌─────────────────┐  │
    │  │  Current    │  │   LCD Header   │  │   SD Card       │  │
    │  │  Sensor     │  │   (I2C)        │  │   Module        │  │
    │  │  (ACS712)   │  │                │  │   (SPI)         │  │
    │  └─────────────┘  └────────────────┘  └─────────────────┘  │
    │                                                           │
    │  ┌─────────────┐  ┌────────────────┐  ┌─────────────────┐  │
    │  │   Temp      │  │   Terminal     │  │    LED          │  │
    │  │  Sensor     │  │    Blocks      │  │   Indicators    │  │
    │  │  (LM35)     │  │   (Input)      │  │   (3x LEDs)     │  │
    │  └─────────────┘  └────────────────┘  └─────────────────┘  │
    └─────────────────────────────────────────────────────────────┘
```

### Power Distribution
```
    12V Input → Buck Converter → 5V Rail
                                   ↓
                              Linear Reg → 3.3V Rail
                                           ↓
                                      ESP32 + Sensors

    Current Consumption:
    - ESP32-S3 (WiFi active): ~160mA
    - LCD Display: ~20mA  
    - Sensors: ~15mA
    - LED Indicators: ~15mA
    - Total: ~210mA @ 3.3V

    Power Budget: 12V @ 1A max input
```

## ⚡ Component Specifications

### Primary Components
| Component | Part Number | Specifications | Purpose |
|-----------|-------------|----------------|---------|
| MCU | ESP32-S3-WROOM-1 | 240MHz, WiFi 6, Bluetooth 5.0, 8MB Flash | Main controller |
| Voltage Sensor | ZMPT101B | 1000:1000, ±1%, 50/60Hz | AC voltage measurement |
| Current Sensor | ACS712-30A | Hall effect, ±30A, 66mV/A | AC current measurement |
| Temperature | LM35DZ | ±0.5°C, 10mV/°C, TO-92 | Ambient temperature |
| Display | LCD2004 I2C | 20x4 characters, blue backlight | Local display |
| Storage | MicroSD | Up to 32GB, SPI interface | Data logging |
| Power Supply | LM2596 | Buck, 12V→5V, 3A max | Primary power conversion |
| Regulator | AMS1117-3.3 | Linear, 5V→3.3V, 1A | MCU power supply |

### Passive Components  
| Type | Value | Package | Tolerance | Quantity |
|------|-------|---------|-----------|----------|
| Resistor | 10kΩ | 0805 | ±1% | 8 |
| Resistor | 4.7kΩ | 0805 | ±1% | 4 |
| Resistor | 220Ω | 0805 | ±5% | 3 |
| Resistor | 33Ω | 0805 | ±1% | 2 |
| Capacitor | 100nF | 0805 | ±10% | 10 |
| Capacitor | 22μF | 1206 | ±20% | 4 |
| Capacitor | 1000μF | Electrolytic | ±20% | 2 |
| Inductor | 220μH | Power | ±20% | 1 |

## 🔌 Terminal Block Wiring

### Main Input Terminal Block (5-pin)
```
Pin 1: L1 (Live 1) ────── Red Wire ────── Panel L1
Pin 2: L2 (Live 2) ────── Black Wire ───── Panel L2  
Pin 3: L3 (Live 3) ────── Blue Wire ────── Panel L3
Pin 4: N (Neutral) ────── White Wire ───── Panel Neutral
Pin 5: GND (Earth) ────── Green Wire ───── Panel Ground

Terminal Rating: 16A, 600V, Screw Type
Wire Gauge: 12-16 AWG recommended
Torque: 5-7 in-lbs
```

### CT Clamp Connection (2-pin)
```
Pin 1: CT+ ────── Positive from CT clamp
Pin 2: CT- ────── Negative from CT clamp

CT Clamp Specs:
- Opening: 20mm (0.8 inch)
- Current Range: 0-100A
- Accuracy: ±1% (>5A)
- Output: 0-50mA
```

### External Connections
```
Power Input: 12V DC, 2.1mm barrel jack
USB-C: Configuration & firmware updates
Ethernet: RJ45 (optional for industrial version)
Antenna: External WiFi antenna (SMA connector)
```
