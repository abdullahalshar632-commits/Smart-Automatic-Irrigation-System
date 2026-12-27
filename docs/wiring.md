# Wiring Reference

The following pin assignments and power arrangement reflect the documented prototype wiring. Verify the labels printed on the actual modules before connecting.

## Arduino signal connections

| Component | Pin | Arduino |
|---|---|---|
| Soil moisture sensor | AO | A0 |
| Soil moisture sensor | VCC | 5V |
| Soil moisture sensor | GND | GND |
| Relay module | IN1 | D7 |
| Relay module | VCC | 5V |
| Relay module | GND | GND |
| LCD I2C | SDA | A4 |
| LCD I2C | SCL | A5 |
| LCD I2C | VCC | 5V |
| LCD I2C | GND | GND |

Relay behavior: active LOW (LOW energizes the relay; HIGH releases it).

## Pump power path

- Separate adapter positive (+5V) → relay K1 COM.
- Relay K1 NO → pump positive (red).
- Pump negative (black) → adapter negative.
- K1 NC is unused.
- Do not power the pump from the Arduino 5V pin.
- Do not connect the external adapter positive to Arduino 5V.

The relay switches the pump's separate supply. Keep the Arduino and relay control grounds common as required by the relay module wiring.

## LCD note
The LCD address used by the project is `0x27`. If the display does not initialize, verify the I2C address and library rather than changing wiring randomly.
