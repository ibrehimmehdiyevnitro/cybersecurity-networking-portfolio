# Arduino Gas Leak Detection & Monitoring System

An Arduino Uno-based gas leak monitor built and simulated in **Tinkercad Circuits**. The system continuously reads analog gas levels, streams telemetry over Serial, and triggers a local visual and audible alarm when gas concentration exceeds the safety threshold.

## Live Simulation
* **Tinkercad Project:** [Open in Tinkercad](https://www.tinkercad.com/things/4hCAZdGcFsL-shiny-amur-bigery)

## Circuit Diagram
![Circuit Diagram](circuit_diagram.png)

## Components & Pinout
| Component | Arduino Pin | Notes |
| :--- | :--- | :--- |
| Gas Sensor | `A0` | Analog input (`GAS_SENSOR_PIN`) |
| Red LED | `D4` | Visual alarm (`LED_PIN`) with series resistor |
| Piezo Buzzer | `D7` | Audible 1 kHz alarm (`BUZZER_PIN`) |
| Resistors | — | Current-limiting (LED) & load/pull-down (Gas Sensor) |

## How It Works
1. **Continuous Telemetry:** Every 1 second (`1 Hz`), the Arduino reads the gas sensor value (`0–1023`) and prints `GAS_LEVEL:<value>` to the Serial Monitor (`9600 baud`).
2. **Threshold Alert (`>= 550`):**
   * Turns on the red LED (`D4`).
   * Sounds the buzzer (`D7`) at `1000 Hz`.
   * Sends a one-time `GAS_LEAK_ALERT:<value>` event over Serial until the level drops back to normal.
3. **Recovery (`< 550`):** Turns off the LED and buzzer, and logs `GAS_LEVEL_NORMAL`.

## Setup
1. Open the `gas_leak_detector.ino` file in the Arduino IDE (or open the Tinkercad link above).
2. Wire the components as shown in `circuit_diagram.png`.
3. Upload the code and open the **Serial Monitor** at `9600` baud to view live telemetry.
