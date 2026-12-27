# Arduino source code

The final automatic-mode sketch is `Smart_Irrigation.ino`.

## Main configuration
- Sensor analog output: A0
- Relay control: D7, active LOW
- LCD: I2C address 0x27, 16×2
- Moisture calculation: `1023 - average(analogRead(A0))`
- Dry threshold: 150
- Wet threshold: 700
- Invalid reading threshold: 5 or lower
- Maximum automatic pump runtime: 15,000 ms
- Pump test duration: 3,000 ms
- Cooldown: 90,000 ms
- Dry confirmation: 3,000 ms

Compile using Arduino UNO and a compatible `LiquidCrystal_I2C` library.
