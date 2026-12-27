# Calibration and Test Record

## Recorded sensor calibration readings

The software uses the inverted reading `1023 - analogRead(A0)`, so larger values represent wetter conditions.

| Material / condition | Recorded reading |
|---|---:|
| Air | 0 |
| Dry soil | 6 |
| Dry sand | 52 |
| Water | 557 |
| Wet sand | 784 |
| Wet soil | 823 |

These are measurements from this specific sensor and test setup. They are not universal values for all soil-moisture sensors.

## Accepted thresholds

- `DRY_LIMIT = 150`
- `WET_LIMIT = 700`

## Reported runtime statistics

A user-reported status snapshot after testing:

| Field | Value |
|---|---:|
| Cooldown | ON |
| Current Run Time | 0 sec |
| Last Run Time | 15 sec |
| Watering Count | 37 |
| Total Pump Time | 527 sec |

The reported last run duration equals the configured 15-second maximum. The snapshot alone does not establish which stop condition ended that particular run; use the full `STATUS` output and event messages when diagnosing a specific cycle.
