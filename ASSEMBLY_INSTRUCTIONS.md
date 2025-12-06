# 🔧 EnergyNode Pro Assembly Instructions

## 📋 Assembly Overview

These instructions guide you through assembling the EnergyNode Pro smart energy monitoring device from individual components. This is for prototype and small-batch production.

**Estimated Assembly Time**: 45 minutes per unit  
**Skill Level**: Intermediate electronics assembly  
**Tools Required**: Soldering station, multimeter, screwdrivers

---

## 🛠️ Required Tools & Equipment

### Essential Tools
- **Soldering Station** (temperature controlled, 300-350°C)
- **Soldering Iron Tips** (fine point, chisel tip)
- **Solder** (60/40 or SAC305 lead-free, 0.8mm diameter)
- **Flux** (no-clean rosin flux)
- **Desoldering Wick** (for error correction)
- **Digital Multimeter** (for continuity and voltage testing)
- **Hot Air Station** (for SMD component rework if needed)

### Hand Tools
- **Phillips screwdriver** (PH1, PH2)
- **Flat screwdriver** (2mm, 4mm)
- **Needle-nose pliers**
- **Wire strippers** (18-22 AWG)
- **Torque screwdriver** (5-7 in-lbs range)

### Test Equipment
- **Oscilloscope** (for signal verification)
- **Function Generator** (for calibration)
- **Precision Multimeter** (Fluke 87V or equivalent)
- **Clamp meter** (for current calibration)

---

## 📦 Component Preparation

### Step 1: Inventory Check
Verify all components against the BOM:

```
Primary Components:
□ ESP32-S3-WROOM-1 module
□ ZMPT101B voltage sensor module  
□ ACS712-30A current sensor
□ LM2596 buck converter module
□ AMS1117-3.3V regulator
□ LCD2004 I2C display
□ MicroSD card module
□ PCB (4-layer, v1.2)

Electronic Components:
□ Resistors: 10kΩ (8x), 4.7kΩ (4x), 220Ω (3x), 33Ω (2x)
□ Capacitors: 100nF (10x), 22μF (4x), 1000μF (2x), 10μF (2x)
□ LEDs: Red (1x), Blue (1x), Green (1x)
□ Push button switch (1x)
□ Inductor: 220μH (1x)

Mechanical:
□ ABS enclosure (top + bottom)
□ Terminal blocks: 5-pin (1x), 2-pin (1x)
□ Screws: M3x8 (4x)
□ Standoffs: M3x10 (4x)
□ Gasket (1x)
```

### Step 2: PCB Inspection
Examine the PCB for defects:
- Check for broken traces or scratches
- Verify all via holes are properly plated
- Confirm silkscreen markings are clear
- Test continuity between power planes

---

## ⚡ PCB Assembly Sequence

### Phase 1: SMD Components (Bottom Side)

#### Step 3: Solder SMD Resistors
**Order**: Smallest to largest components

1. **10kΩ Resistors (R1-R8)**:
   - Apply flux to pads
   - Pre-tin one pad per resistor
   - Place resistor with tweezers
   - Solder first end, then second end
   - Check values with multimeter

2. **4.7kΩ Resistors (R9-R12)**:
   - Same procedure as above
   - Double-check component orientation

3. **220Ω Resistors (R13-R15)**:
   - For LED current limiting
   - Verify correct placement near LED positions

4. **33Ω Resistors (R16-R17)**:
   - Critical for CT clamp burden circuit
   - Use ±1% tolerance components only

#### Step 4: Solder SMD Capacitors
1. **100nF Capacitors (C1-C10)**:
   - Bypass capacitors for power supply filtering
   - Place near power pins of ICs
   - Check for proper seating

2. **22μF Capacitors (C11-C14)**:
   - Larger 1206 package
   - Mind polarity markings if applicable
   - Test ESR if equipment available

3. **10μF Capacitors (C17-C18)**:
   - High-frequency bypass
   - Place close to ESP32 power pins

#### Step 5: Solder Inductor
1. **220μH Power Inductor (L1)**:
   - Part of buck converter circuit
   - Handle carefully to avoid damage to ferrite core
   - Check inductance value if LCR meter available

### Phase 2: Through-Hole Components

#### Step 6: Install Electrolytic Capacitors
1. **1000μF Capacitors (C15-C16)**:
   - **CRITICAL**: Observe polarity markings
   - Negative stripe aligns with PCB marking
   - Insert fully and solder from bottom
   - Trim leads to 2mm length

#### Step 7: Install LEDs
1. **Status LEDs (LED1-LED3)**:
   - **Red LED (LED1)**: Power indicator
   - **Blue LED (LED2)**: WiFi status  
   - **Green LED (LED3)**: Data transmission
   - **CRITICAL**: Observe polarity (flat side = cathode)
   - Install with 2mm standoff from PCB surface

#### Step 8: Install Push Button
1. **Reset Switch (SW1)**:
   - 4-pin tactile switch
   - Press firmly until flush with PCB
   - Test mechanical action before soldering

---

## 🔌 Module Installation

### Phase 3: Sensor Modules

#### Step 9: ESP32-S3 Module
```
Installation Procedure:
1. Align module with castellated edges over pads
2. Check pin alignment carefully (39 pins total)
3. Tack opposite corners first
4. Solder all pins with consistent temperature
5. Visual inspection for bridges or cold joints
6. Continuity test on power and ground pins
```

**Power Test**: Apply 3.3V and verify current draw <100mA

#### Step 10: ZMPT101B Voltage Sensor
```
Installation Notes:
• High-voltage isolation module
• Mount with proper clearance from other components
• Primary side connects to terminal block
• Secondary side provides 0-5V AC output
• Test isolation with megohm meter (>10MΩ)
```

#### Step 11: ACS712 Current Sensor  
```
Mounting:
• Hall-effect based, electrically isolated
• IP+ and IP- connect to load path
• VIOUT provides analog voltage proportional to current
• Calibration: 2.5V = 0A, ±66mV/A sensitivity
```

#### Step 12: Power Supply Modules
1. **LM2596 Buck Converter**:
   - Input: 7-35V DC
   - Output: Preset to 5V ±0.1V
   - Test with load before final installation

2. **AMS1117-3.3V Regulator**:
   - Input: 5V from buck converter
   - Output: 3.3V ±0.05V for MCU
   - Add heatsink if necessary

#### Step 13: Display Module
```
LCD2004 I2C Installation:
• 20x4 character display with I2C backpack
• Address: 0x27 (verify with I2C scanner)
• Connections: VCC→5V, GND→GND, SDA→GPIO21, SCL→GPIO22
• Test with simple "Hello World" sketch
```

#### Step 14: SD Card Module
```
MicroSD SPI Interface:
• CS→GPIO5, MOSI→GPIO23, MISO→GPIO19, CLK→GPIO18
• 3.3V logic level compatible
• Format with FAT32 for compatibility
• Test with SD library examples
```

---

## 🔗 Interconnections & Wiring

### Phase 4: Internal Wiring

#### Step 15: Power Distribution
```
Primary Power Rails:
12V Input → Buck Converter → 5V Rail (100mA capacity)
5V Rail → Linear Regulator → 3.3V Rail (500mA capacity)

Wiring:
• Use 20 AWG for 12V input
• Use 22 AWG for 5V distribution  
• Use 24 AWG for 3.3V distribution
• Add test points at each voltage level
```

#### Step 16: Sensor Signal Routing
```
Voltage Sensing Path:
ZMPT101B Output → Voltage Divider → ADC A0
• Shielded cable recommended for noise immunity
• Keep analog traces short and away from switching circuits

Current Sensing Path:  
ACS712 Output → Filter Circuit → ADC A1
• Single-ended measurement with 2.5V bias
• Add ferrite bead for high-frequency noise filtering
```

#### Step 17: I2C Bus Wiring
```
I2C Connections:
ESP32 GPIO21 (SDA) → All I2C devices SDA
ESP32 GPIO22 (SCL) → All I2C devices SCL
Pull-up: 4.7kΩ to 3.3V on both lines

Devices on bus:
• LCD Display (0x27)
• Optional RTC (0x68)
• Optional EEPROM (0x50)
```

---

## 📟 Software Installation & Testing

### Phase 5: Firmware Programming

#### Step 18: Development Environment Setup
```
Arduino IDE Configuration:
1. Install ESP32 board package (v2.0.11+)
2. Select board: "ESP32S3 Dev Module"
3. Partition scheme: "Default 4MB with spiffs"
4. Upload speed: 921600
5. Flash mode: QIO
6. Flash size: 8MB
```

#### Step 19: Library Installation
```
Required Libraries:
• WiFi (built-in)
• PubSubClient (MQTT client)
• ArduinoJson (JSON handling)
• LiquidCrystal_I2C (LCD control)
• SD (SD card interface)
• OneWire + DallasTemperature (DS18B20 if used)
```

#### Step 20: Initial Firmware Upload
```
Programming Steps:
1. Connect USB-C cable to development PC
2. Hold BOOT button, press RESET, release BOOT
3. Select correct COM port in Arduino IDE
4. Upload energynode_pro_main.ino
5. Monitor serial output for initialization messages
6. Verify all sensors are detected
```

---

## 🔧 Mechanical Assembly

### Phase 6: Enclosure Installation

#### Step 21: PCB Mounting
```
Mounting Procedure:
1. Install M3x10 standoffs in bottom enclosure
2. Place gasket around perimeter
3. Carefully lower PCB onto standoffs
4. Secure with M3x8 screws (torque: 5-7 in-lbs)
5. Verify no stress on PCB
```

#### Step 22: Terminal Block Installation
```
Terminal Block Mounting:
• 5-pin block for AC input (L1, L2, L3, N, GND)
• 2-pin block for CT clamp connection
• Secure with provided screws
• Test mechanical retention
```

#### Step 23: External Connections
```
Port Installation:
• USB-C port: Flush mounting with gasket
• Power jack: 2.1mm barrel connector with strain relief
• Antenna connector: SMA type with gasket
• LED light pipes: Press-fit into enclosure holes
```

#### Step 24: Final Enclosure Assembly
```
Closing Procedure:
1. Route all cables through designated slots
2. Ensure gasket is properly seated
3. Close top cover carefully
4. Install perimeter screws in cross pattern
5. Torque to specification (5-7 in-lbs)
6. Apply product labels
```

---

## ✅ Testing & Calibration

### Phase 7: Functional Verification

#### Step 25: Power-On Testing
```
Initial Power Test:
1. Connect 12V power supply (2A minimum)
2. Verify power LED illuminates (green)
3. Check voltage rails with multimeter:
   • 12V input: 11.8-12.2V
   • 5V rail: 4.95-5.05V  
   • 3.3V rail: 3.25-3.35V
4. Monitor current consumption (<250mA typical)
```

#### Step 26: Communication Testing
```
WiFi & MQTT Test:
1. Configure WiFi credentials via serial interface
2. Verify connection to access point
3. Check WiFi LED (blue) is solid
4. Connect to MQTT broker
5. Verify data LED (green) blinks during transmission
6. Monitor MQTT messages with client tool
```

#### Step 27: Sensor Calibration
```
Voltage Calibration:
1. Connect known AC voltage source (230V ±1%)
2. Measure with calibrated multimeter
3. Record ADC readings over 60 seconds
4. Calculate correction factor
5. Store in EEPROM or flash memory

Current Calibration:  
1. Connect known resistive load (10A, 20A, 30A)
2. Measure with calibrated clamp meter
3. Record sensor output for each load point
4. Calculate linear correction factors
5. Verify accuracy across full range
```

#### Step 28: Environmental Testing
```
Temperature Range Test:
• Test operation from 0°C to 50°C
• Verify readings remain within ±0.5% accuracy
• Check LCD visibility across temperature range

Vibration Test:
• Secure unit to vibration table
• Apply 1G acceleration at 10-2000Hz sweep
• Verify no mechanical failures or loose connections
```

---

## 📊 Quality Control Checklist

### Final QC Inspection
```
Electrical Tests:
□ All voltage rails within tolerance
□ Current consumption normal (<250mA @ 12V)
□ WiFi connection established
□ MQTT data transmission confirmed
□ All sensor readings reasonable
□ Calibration within ±0.5% accuracy

Mechanical Tests:
□ Enclosure properly sealed
□ All screws torqued to specification  
□ Terminal blocks secure
□ LED visibility confirmed
□ No sharp edges or hazards

Functional Tests:
□ LCD display clear and readable
□ All LED indicators working
□ SD card logging functional
□ Configuration via USB successful
□ Factory reset procedure works

Documentation:
□ Serial number recorded
□ Calibration data saved
□ Test results logged
□ QC inspection signed off
```

---

## 📋 Common Assembly Issues & Solutions

### Issue 1: ESP32 Module Not Programming
**Symptoms**: Upload fails, "espcomm_sync" errors  
**Solutions**:
- Check USB-C cable (data pins connected)
- Verify correct COM port selection
- Hold BOOT button during programming
- Check 3.3V power supply voltage

### Issue 2: Voltage Readings Incorrect
**Symptoms**: ADC readings don't match applied voltage  
**Solutions**:
- Verify voltage divider component values
- Check soldering of precision resistors
- Confirm ADC reference voltage (3.3V)
- Recalibrate with known voltage source

### Issue 3: Current Sensor Zero Offset
**Symptoms**: Non-zero reading with no current flow  
**Solutions**:
- Check ACS712 power supply (5V ±0.25V)
- Verify 2.5V bias voltage
- Allow 30-minute warmup for temperature stability
- Implement software zero-point calibration

### Issue 4: WiFi Connection Issues  
**Symptoms**: Cannot connect to access point  
**Solutions**:
- Verify antenna connection and positioning
- Check WiFi credentials (case sensitive)
- Confirm 2.4GHz band compatibility
- Test with different access points

### Issue 5: LCD Display Not Working
**Symptoms**: Backlight on but no characters displayed  
**Solutions**:
- Verify I2C address (typically 0x27)
- Check SDA/SCL connections and pull-ups
- Test contrast adjustment potentiometer
- Verify 5V power supply to LCD module

---

## 📝 Assembly Documentation

### Required Records
For each assembled unit, maintain:

1. **Assembly Checklist**: Component installation verification
2. **Test Data**: Calibration values and performance measurements  
3. **Serial Number Log**: Unique identifier and build date
4. **QC Certificate**: Inspection results and approvals
5. **Traceability Records**: Component lot numbers and supplier data

### Storage & Handling
- Store completed units in anti-static bags
- Maintain temperature 15-35°C, humidity <70% RH
- Avoid mechanical shock during transport
- Use proper ESD precautions during handling

---

## 🎯 Production Scaling

### Batch Production (10-100 units)
- **PCB Assembly**: Hand assembly with selective automation
- **Testing**: Semi-automated with custom fixtures
- **Calibration**: Individual unit calibration required
- **Quality Control**: 100% functional testing

### Volume Production (1000+ units)
- **PCB Assembly**: Full SMT line with pick-and-place
- **Testing**: Automated test equipment (ATE) 
- **Calibration**: Statistical sampling with golden units
- **Quality Control**: Statistical process control (SPC)

This assembly guide ensures consistent, high-quality production of EnergyNode Pro devices ready for deployment in the IoT energy management platform.
