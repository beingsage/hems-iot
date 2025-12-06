# 🎨 EnergyNode Pro - 3D Mechanical Design

## 📐 Physical Design Specifications

### Overall Dimensions
- **Length**: 120mm (4.72 inches)
- **Width**: 90mm (3.54 inches)  
- **Height**: 45mm (1.77 inches)
- **Weight**: 485g (1.07 lbs) including CT clamp
- **Mounting**: Wall-mount or DIN rail compatible

---

## 🏠 Enclosure Design

### Main Housing
```
    Top View (120mm x 90mm)
    ┌─────────────────────────────────────────────────────────────┐
    │  ┌─────────────────────────────────────────────────────────┐ │
    │  │                LCD Display Area                         │ │
    │  │            (80mm x 35mm cutout)                         │ │
    │  │                                                         │ │
    │  └─────────────────────────────────────────────────────────┘ │
    │                                                             │
    │   🔴 Power LED    🔵 WiFi LED    🔴 Data LED                │
    │                                                             │
    │   ┌─────────────────┐    ┌──────────────┐                  │
    │   │   Terminal      │    │  USB-C Port  │                  │
    │   │   Block Area    │    │   (Config)   │                  │
    │   │   (5 + 2 pins)  │    └──────────────┘                  │
    │   └─────────────────┘                                      │
    │                                                             │
    │                              ┌──────────────┐              │
    │   ◯ Power Jack              │  Antenna      │              │
    │   (12V DC)                  │  Connector    │              │
    │                             │  (SMA)        │              │
    │                             └──────────────┘              │
    └─────────────────────────────────────────────────────────────┘
```

### Side Profile
```
    Side View (45mm height)

    ┌─────────────────────────────────────────┐ ← Top cover (5mm)
    │  ┌─────────────────────────────────────┐ │
    │  │           LCD Module                │ │ ← LCD (10mm)
    │  └─────────────────────────────────────┘ │
    │                                         │
    │  ┌─────┐  ┌─────┐  ┌─────┐  ┌─────┐    │ ← Components (20mm)
    │  │MCU  │  │Power│  │Sens │  │Term │    │
    │  │ESP32│  │Supply│ │ACS  │  │Block│    │
    │  └─────┘  └─────┘  └─────┘  └─────┘    │
    │                                         │
    │ ≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈≈ │ ← PCB (1.6mm)
    │                                         │
    └─────────────────────────────────────────┘ ← Bottom case (8mm)

    Material: ABS Plastic, Flame Retardant (UL94-V0)
    Color: Light Gray (RAL 7035) with Blue Accents
    Wall Thickness: 2.5mm minimum
    IP Rating: IP65 (dust-tight, water jet resistant)
```

---

## 🔧 Component Layout (Internal)

### PCB Assembly Layout
```
    Internal View (PCB mounted with 10mm standoffs)

    ┌─────────────────────────────────────────────────────────────┐
    │                         TOP SIDE                            │
    │                                                             │
    │  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐ │
    │  │   ESP32-S3  │  │ Power Supply│  │    Terminal Block   │ │
    │  │   Module    │  │  (Buck Conv)│  │   (Input Wiring)    │ │
    │  │ (30x18mm)   │  │ (25x15mm)   │  │    (5-position)     │ │
    │  └─────────────┘  └─────────────┘  └─────────────────────┘ │
    │                                                             │
    │  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐ │
    │  │  ACS712     │  │   Voltage   │  │    CT Terminal      │ │
    │  │ Current     │  │  Sensing    │  │   (2-position)      │ │
    │  │ Sensor      │  │  Circuit    │  │                     │ │
    │  └─────────────┘  └─────────────┘  └─────────────────────┘ │
    │                                                             │
    │  ┌─────────────┐  ┌─────────────┐  ┌─────────────────────┐ │
    │  │   Temp      │  │    SD Card  │  │     LED Array       │ │
    │  │   Sensor    │  │   Module    │  │   (Power/WiFi/Data) │ │
    │  │   (LM35)    │  │             │  │                     │ │
    │  └─────────────┘  └─────────────┘  └─────────────────────┘ │
    └─────────────────────────────────────────────────────────────┘
```

### Thermal Management
```
    Heat Dissipation Strategy:

    ┌─────────────────────────────────────────┐
    │ Ventilation Slots (Top & Bottom)       │
    │ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░     │
    │                                         │
    │  Heat Sources:                          │
    │  • ESP32-S3: ~500mW max                 │
    │  • Buck Converter: ~800mW max           │  
    │  • ACS712: ~300mW max                   │
    │  • Voltage Sensing: ~200mW             │
    │                                         │
    │  Thermal Solutions:                     │
    │  • Aluminum heat spreader under MCU    │
    │  • Thermal vias in PCB                  │
    │  • Convection slots in case            │
    │  • Component spacing for airflow       │
    │                                         │
    │ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░ ░░░     │
    └─────────────────────────────────────────┘
```

---

## 🔌 External Connections

### Terminal Block Design (5+2 Position)
```
    Main Power Terminal Block (5-position)
    ┌─────┬─────┬─────┬─────┬─────┐
    │  L1 │ L2  │ L3  │  N  │ GND │
    │     │     │     │     │     │
    │  1  │  2  │  3  │  4  │  5  │
    └─────┴─────┴─────┴─────┴─────┘

    Wire Gauge: 12-16 AWG (2.5-4.0 mm²)
    Torque: 5-7 in-lbs (0.6-0.8 Nm)
    Current Rating: 20A per terminal
    Voltage Rating: 600V AC

    CT Clamp Terminal Block (2-position)  
    ┌─────┬─────┐
    │ CT+ │ CT- │
    │  1  │  2  │
    └─────┴─────┘

    Wire Gauge: 18-22 AWG (0.5-1.0 mm²)
    Signal Level: 0-50mA AC
    Shielding: Available for EMI reduction
```

### External Ports
```
    USB-C Configuration Port:
    ┌─────────────────┐
    │ ┌─────────────┐ │
    │ │ ●●●●●●●●●●● │ │ USB-C Connector
    │ │ ●●●●●●●●●●● │ │ • Programming
    │ └─────────────┘ │ • Debugging  
    └─────────────────┘ • Configuration

    12V Power Jack:
    ┌───────┐
    │   ●   │ 2.1mm Center Positive
    │  ●●●  │ 12V DC, 2A Max
    └───────┘ Barrel Connector

    WiFi Antenna (SMA):
    ┌─────────┐
    │    ●    │ 50Ω SMA Connector
    │  ●───●  │ 2.4GHz WiFi
    └─────────┘ Detachable Antenna
```

---

## 📦 Packaging Design

### Product Packaging
```
    Retail Box (200mm x 150mm x 80mm)

    ┌─────────────────────────────────────────────────────┐
    │                                                     │
    │  ⚡ EnergyNode Pro                                   │
    │     Smart Energy Monitoring Device                  │
    │                                                     │
    │  ┌─────────────────────────────────────────────┐    │
    │  │                                             │    │
    │  │          [Product Image]                    │    │
    │  │                                             │    │
    │  └─────────────────────────────────────────────┘    │
    │                                                     │
    │  ✓ Real-time Power Monitoring                       │
    │  ✓ WiFi Connectivity & Cloud Analytics             │
    │  ✓ Plug & Play Installation                        │
    │  ✓ Mobile App Control                              │
    │                                                     │
    │  Model: ENP-v1.2    |    FCC ID: 2AB123456         │
    └─────────────────────────────────────────────────────┘
```

### Contents Layout
```
    Box Contents (Foam Insert Layout):

    ┌─────────────────────────────────────────────────────┐
    │  ┌─────────────────────────┐  ┌─────────────────┐   │
    │  │                         │  │                 │   │
    │  │      EnergyNode Pro     │  │   CT Clamp      │   │
    │  │        Device           │  │   (100A)        │   │
    │  │                         │  │                 │   │
    │  └─────────────────────────┘  └─────────────────┘   │
    │                                                     │
    │  ┌─────────────┐  ┌─────────────┐  ┌─────────────┐  │
    │  │   Power     │  │    WiFi     │  │   Mounting  │  │
    │  │  Adapter    │  │  Antenna    │  │   Hardware  │  │
    │  │   12V 2A    │  │   3dBi      │  │   & Screws  │  │
    │  └─────────────┘  └─────────────┘  └─────────────┘  │
    │                                                     │
    │  ┌─────────────────────────────────────────────┐    │
    │  │         User Manual & Quick Start           │    │
    │  │            (12 pages, color)                │    │
    │  └─────────────────────────────────────────────┘    │
    └─────────────────────────────────────────────────────┘
```

---

## 🎨 Visual Design Elements

### Color Scheme
```
Primary Colors:
┌─────┐ ┌─────┐ ┌─────┐ ┌─────┐
│     │ │     │ │     │ │     │
│ RAL │ │ RAL │ │Blue │ │White│
│7035 │ │9006 │ │Accent│ │Text │
│Gray │ │Black│ │#2196│ │#FFF │
└─────┘ └─────┘ └─────┘ └─────┘

Case Material: Light Gray (RAL 7035)
Terminal Blocks: Black (RAL 9006)  
LED Indicators: Red/Blue/Green
Display: Blue backlight with white text
```

### Label & Branding
```
Front Panel Label Design:
┌─────────────────────────────────────┐
│  ⚡ EnergyNode Pro                   │
│                                     │
│  Model: ENP-v1.2                    │
│  Input: 100-300V AC, 50/60Hz        │
│  CT Range: 0-100A                   │
│  WiFi: 2.4GHz 802.11b/g/n          │
│                                     │
│  Serial: EP0123456789               │
│  MFG Date: 10/2025                  │
│                                     │
│  ⚠️  ELECTRICAL HAZARD              │
│  Qualified personnel only           │
│                                     │
│  FCC ID: 2AB123456                  │
│  IC: 1234A-ESP32S3                  │
│  CE 📋 UL🔍 RoHS♻️                  │
└─────────────────────────────────────┘
```

---

## 🔩 Mounting Options

### Wall Mount Design
```
    Wall Mounting Bracket (included):

    ┌─────────────────────────────────────┐
    │  ●     EnergyNode Pro Mount     ●   │
    │                                     │
    │  ┌─────────────────────────────┐     │
    │  │                             │     │
    │  │      Device Clips Here      │     │
    │  │                             │     │
    │  └─────────────────────────────┘     │
    │                                     │
    │  Mounting Holes:                    │
    │  ● Standard US electrical box       │
    │    spacing (3.5" centers)           │  
    │  ● Metric spacing options           │
    │                                     │
    │  Material: Steel, powder coated     │
    └─────────────────────────────────────┘
```

### DIN Rail Adapter
```
    DIN Rail Mount (optional):

              Device Clamp
                   ↓
    ┌─────────────────────────────────┐
    │ ●●●●●●●●●●●●●●●●●●●●●●●●●●●●●●● │
    └─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┬─┘
      │ │ │ │ │ │ │ │ │ │ │ │ │ │ │
      └─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┴─┘
              DIN Rail
          (35mm standard)

    Features:
    • Spring-loaded clips for secure mounting
    • Easy installation/removal
    • Vibration resistant  
    • Industrial control panel compatible
```

---

## 🏭 Manufacturing Considerations

### Material Selection
| Component | Material | Properties | Rationale |
|-----------|----------|------------|-----------|
| Main Case | ABS Plastic | UL94-V0 Flame Retardant | Cost-effective, good durability |
| Terminal Blocks | PA66 Nylon | High temperature, chemical resistant | Electrical safety requirements |
| Gasket | EPDM Rubber | Weather resistant, flexible | IP65 sealing |
| Screws | Stainless Steel | Corrosion resistant | Long-term reliability |
| PCB | FR4 Glass Epoxy | UL94-V0, low loss tangent | Standard electronics material |

### Manufacturing Process
1. **Injection Molding**: ABS case parts (cycle time: 45 seconds)
2. **PCB Assembly**: SMT + through-hole (cycle time: 8 minutes)  
3. **Final Assembly**: Manual assembly (cycle time: 15 minutes)
4. **Testing**: Automated functional test (cycle time: 5 minutes)
5. **Packaging**: Semi-automated (cycle time: 3 minutes)

### Quality Control Points
- **Incoming inspection**: All components verified
- **In-process testing**: PCB functional test after assembly
- **Final inspection**: Visual, dimensional, electrical
- **Burn-in testing**: 4-hour stress test on sample units
- **Calibration**: Individual unit calibration and data storage

---

## 📏 Technical Drawings Reference

### Critical Dimensions
```
PCB Mounting Points (mm):
Corner 1: (15, 15)
Corner 2: (105, 15)  
Corner 3: (105, 75)
Corner 4: (15, 75)

Standoff Height: 10mm ±0.5mm
Thread: M3 x 0.5mm

Terminal Block Positions:
Main Block: X=20mm, Y=25mm
CT Block: X=70mm, Y=25mm
Power Jack: X=15mm, Y=80mm
USB-C: X=50mm, Y=80mm
```

This 3D design provides a professional, manufacturable enclosure that protects the electronics while providing easy access for installation and maintenance.
