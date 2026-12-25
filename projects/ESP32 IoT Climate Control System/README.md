ESP32 IoT Climate Control System
An ESP32-based automated climate monitoring and control system built and simulated in Wokwi. It continuously monitors ambient temperature, humidity, and light levels, applies hysteresis-based cooling control via a relay, dynamically adjusts a servo-controlled window based on temperature, and streams telemetry over Serial.
Live Simulation
Wokwi Project: Open in Wokwi
Components & Pinout
Component	ESP32 Pin	Notes
DHT22 Sensor	`GPIO 15`	Digital temperature & humidity sensor (`DHTPIN`)
LDR (Light Sensor)	`GPIO 34`	Analog input (`LDR_PIN`)
Green LED	`GPIO 2`	Normal status indicator (`LED_GREEN`)
Red LED	`GPIO 4`	High-temperature alert indicator (`LED_RED`)
Relay Module	`GPIO 18`	Controls cooling actuator (`RELAY_PIN`)
Servo Motor	`GPIO 19`	Proportional window actuator (`SERVO_PIN`)
Libraries Required
`DHT sensor library` (`DHT.h`)
`ESP32Servo` (`ESP32Servo.h`)
Thresholds & Configuration
`TEMP_ON`: `30.0 °C` (activates cooling mode)
`TEMP_OFF`: `27.0 °C` (deactivates cooling mode)
`LIGHT_THRESHOLD`: `1500` (ADC threshold for ambient lighting status)
Servo Mapping: `25 °C – 45 °C` mapped proportionally to `0° – 90°`
How It Works
Sensor Telemetry (`115200 baud`): Every 2 seconds, the ESP32 reads temperature (°C), humidity (%), and ambient light (ADC value) and prints them to the Serial Monitor.
Hysteresis Cooling Control:
Activation (`> 30.0 °C`): Activates `coolingActive`, turns on the red LED (`GPIO 4`) and relay (`GPIO 18`), turns off the green LED (`GPIO 2`), and logs an alert.
Deactivation (`< 27.0 °C`): Disables `coolingActive`, turns on the green LED, turns off the red LED and relay, and logs normal status.
Proportional Window Control: Maps temperature from `25–45 °C` to a servo angle of `0°–90°` to adjust window opening continuously.
Ambient Light Monitoring: Compares the LDR reading against `LIGHT_THRESHOLD` (`1500`) and reports whether ambient lighting is low (`Dark`) or sufficient.
Setup
Open the Wokwi simulation or import `sketch.ino` into the Arduino IDE / PlatformIO with an ESP32 board profile.
Install the required libraries (`DHT` and `ESP32Servo`).
Start the simulation or upload the code, then open the Serial Monitor at `115200` baud to view live telemetry and status alerts.
