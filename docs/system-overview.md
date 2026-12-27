# System Overview

## Objective
Automatically water a plant according to soil moisture measured by an analog soil-moisture sensor.

## Control sequence
1. The sensor produces an analog reading on A0.
2. The program converts it using `1023 - analogRead(A0)`, based on the project's calibration, so larger values represent wetter conditions.
3. The Arduino checks the reading and applies the configured thresholds.
4. When the soil remains dry (reading at or below 150) for the confirmation interval, the controller can activate the pump through the relay.
5. When the reading reaches 700 or above, watering stops.
6. A maximum runtime and cooldown protect against continuous cycling.
7. The LCD and Serial Monitor provide status information.

## Main settings

| Setting | Value |
|---|---:|
| DRY_LIMIT | 150 |
| WET_LIMIT | 700 |
| Dry confirmation | 3 seconds |
| Maximum pump runtime | 15 seconds |
| Pump test | 3 seconds |
| Cooldown | 90 seconds |
| LCD | 16×2 I2C, address 0x27 |
