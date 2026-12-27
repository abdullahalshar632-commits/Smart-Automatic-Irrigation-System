# Operation and Serial Monitor Commands

Open Serial Monitor at **9600 baud**.

| Command | Function |
|---|---|
| `STATUS` | Displays current system status, sensor reading, pump state, safety state, cooldown, and runtime statistics. |
| `SHOW` | Displays system settings. |
| `AUTO ON` | Enables automatic watering, subject to safety checks. |
| `AUTO OFF` | Disables automatic watering and stops the pump. |
| `PUMP TEST` | Runs a short 3-second pump test, subject to safety conditions. |
| `PUMP OFF` | Stops the pump. |
| `PUMP ON` | Direct continuous manual activation is disabled in the final command set. |
| `RESET SAFETY` | Requests a safety-lock reset after the underlying issue has been checked. |
| `TEST` | Runs the system diagnostic routine. |

## Current control settings

- Dry threshold: 150 or lower.
- Wet threshold: 700 or higher.
- Maximum continuous pump run: 15 seconds.
- Cooldown after a watering event: 90 seconds.
- Dry confirmation: 3 seconds.

Use `PUMP TEST` only with the pump properly submerged/primed and the water path secured.
