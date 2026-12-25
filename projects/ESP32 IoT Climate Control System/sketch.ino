
#include <DHT.h>
#include <ESP32Servo.h>

// Pin Definitions
#define DHTPIN 15
#define DHTTYPE DHT22
#define LDR_PIN 34
#define LED_GREEN 2
#define LED_RED 4
#define RELAY_PIN 18
#define SERVO_PIN 19

// Thresholds
const float TEMP_ON = 30.0;
const float TEMP_OFF = 27.0;

bool coolingActive = false;
const int LIGHT_THRESHOLD = 1500;

// Objects
DHT dht(DHTPIN, DHTTYPE);
Servo windowServo;

void setup() {
  Serial.begin(115200);
  Serial.println("--- Starting IoT Climate Control System ---");

  dht.begin();

  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LDR_PIN, INPUT);

  windowServo.attach(SERVO_PIN);
  windowServo.write(0);

  digitalWrite(LED_GREEN, HIGH);
  digitalWrite(LED_RED, LOW);
  digitalWrite(RELAY_PIN, LOW);
}

void loop() {
  // Read Digital Sensor
  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  // Read Analog Sensor
  int lightLevel = analogRead(LDR_PIN);
  int servoAngle = map(
  constrain((int)temperature, 25, 45),
  25, 45, 0, 90
);

  if (isnan(temperature) || isnan(humidity)) {
    Serial.println("[ERROR] Failed to read from DHT22 sensor!");
    delay(2000);
    return;
  }

  // Telemetry Output
  Serial.print("Temp: ");
  Serial.print(temperature);
  Serial.print(" °C | Humidity: ");
  Serial.print(humidity);
  Serial.print(" % | Light (ADC): ");
  Serial.println(lightLevel);

  // Decision Logic
 if (temperature > TEMP_ON) {
  coolingActive = true;
} else if (temperature < TEMP_OFF) {
  coolingActive = false;
}

if (coolingActive) {
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
    digitalWrite(RELAY_PIN, HIGH);
    windowServo.write(servoAngle);

    Serial.println("-> [ALERT] High temperature! Relay ACTIVE, Window OPEN.");
  } else {
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
    digitalWrite(RELAY_PIN, LOW);
    windowServo.write(servoAngle);

    Serial.println("-> [NORMAL] Climate parameters within safe limits.");
  }

  // Light Level Status
  if (lightLevel < LIGHT_THRESHOLD) {
    Serial.println("-> [LIGHT] Low ambient light detected (Dark).");
  } else {
    Serial.println("-> [LIGHT] Sufficient ambient lighting.");
  }

  Serial.println("-------------------------------------------------");
  delay(2000);
}
