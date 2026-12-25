# Arduino PIR Motion Alarm with I2C LCD

An Arduino Uno-based IoT motion detection and alert system built and simulated in **Tinkercad Circuits**. It monitors a PIR motion sensor, displays real-time status on a 16x2 I2C LCD screen, and logs state-change events over Serial.
tinkercad link : https://www.tinkercad.com/things/dzYZYblNriv-fabulous-lappi
## Circuit Diagram
![Circuit Diagram](circuit_diagram.png)

## Components & Pinout
| Component | Arduino Pin | Notes |
| :--- | :--- | :--- |
| PIR Motion Sensor | `D2` | Digital input (`PIR_PIN`), powered by `5V` & `GND` |
| I2C LCD (16x2) | `A4` (SDA), `A5` (SCL) | Powered by `5V` & `GND` |

## Library Required
* `Adafruit_LiquidCrystal`

## How It Works
Using state-change detection, the system updates the LCD and sends Serial telemetry (`9600 baud`) only when motion status changes:
* **Startup:** Prints `SYSTEM_ONLINE` to Serial and displays `IoT Alarm Ready / Status: Normal` on the LCD.
* **Motion Detected:** Displays `!! ALERT !! / MOTION DETECTED` and logs `MOTION_DETECTED`.
* **Motion Cleared:** Resets the LCD to normal status and logs `MOTION_CLEARED`.

## Setup
1. Open `pir_motion_alarm.ino` in the Arduino IDE (or Tinkercad Circuits).
2. Install the `Adafruit_LiquidCrystal` library if running locally.
3. Wire the components as shown in `circuit_diagram.png`.
4. Upload the code and open the **Serial Monitor** at `9600` baud.
