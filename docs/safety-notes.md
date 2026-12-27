# Safety Notes and Known Limitations

- The pump uses a separate 5V/2A supply; do not power it from the Arduino 5V pin.
- Never connect mains voltage to the Arduino or exposed low-voltage prototype wiring.
- Do not run the pump dry. Keep it submerged/primed during pump tests.
- Do not short the adapter output while measuring current.
- The calibration readings for air (0) and dry soil (6) are very close. The analog sensor reading alone cannot reliably prove that the probe is physically inserted in soil.
- The 15-second maximum runtime and 90-second cooldown are protective limits, not a substitute for a water-reservoir level sensor or a dedicated probe-presence detector.
- The conceptual visualization is illustrative and must not be treated as an exact wiring diagram.
