# Smart Automatic Irrigation System

An Arduino UNO-based automatic irrigation prototype that reads soil moisture and controls a DC water pump through a relay. The project includes an LCD interface, safety limits, cooldown logic, and EEPROM-based watering statistics.

**Developer:** ABDULLAH MOHAMMED ABDULLAH ALSHAER  
**University:** Innovation University – Faculty of Computers and Information Technology  
**Supervisor:** Dr. Romany Onsi

## Project status

The user reports that the final automatic-mode sketch was uploaded and the system was tested successfully. A recorded Serial Monitor status was:

- Cooldown: ON
- Current Run Time: 0 sec
- Last Run Time: 15 sec
- Watering Count: 37
- Total Pump Time: 527 sec

The final Arduino sketch supplied by the developer is included at `src/Smart_Irrigation.ino`. It uses automatic mode by default and stores watering count and total pump seconds in EEPROM.

## Main features

- Automatic soil-moisture-based watering.
- Calibrated thresholds: `DRY_LIMIT = 150`, `WET_LIMIT = 700`.
- Moisture conversion: `1023 - analogRead(A0)` (higher value means wetter, according to the user's calibration).
- Pump maximum runtime: 15 seconds.
- Pump test duration: 3 seconds.
- Cooldown period: 90 seconds.
- Dry-condition confirmation: 3 seconds.
- Safety lock and sensor plausibility check.
- LCD 16×2 status display.
- EEPROM watering count and total pump runtime.
- Serial Monitor commands for status, automatic mode, testing, and safety reset.

## Hardware

- Arduino UNO
- Soil-moisture sensor module (analog output)
- 16×2 I2C LCD, address `0x27`
- 5V active-LOW relay module
- Small DC water pump (3–9V, 1A)
- Separate 5V / 2A pump power adapter
- Jumper wires and prototype mounting board

## Repository structure

```text
Smart-Automatic-Irrigation-System/
├── README.md
├── LICENSE
├── .gitignore
├── src/
│   ├── Smart_Irrigation.ino
│   └── README.md
├── docs/
│   ├── system-overview.md
│   ├── wiring.md
│   ├── operation-and-commands.md
│   ├── calibration-and-testing.md
│   └── safety-notes.md
└── assets/
    ├── real-prototype-enhanced.jpg
    └── conceptual-visualization.png
```

## Quick start

1. Install Arduino IDE.
2. Install the `LiquidCrystal_I2C` library compatible with your LCD module.
3. Open `src/Smart_Irrigation.ino`.
4. Select **Arduino Uno** and the correct serial port.
5. Upload with the pump power disconnected for the initial upload.
6. Open Serial Monitor at **9600 baud** and enter commands in the documentation.

## Important note about the concept image

The generated conceptual image has been removed as requested. `assets/real-prototype-original.jpg` preserves the original prototype photograph, `assets/real-prototype-enhanced.jpg` is its clarity-enhanced copy, and `assets/project-poster.png` is the project poster supplied by the developer.
