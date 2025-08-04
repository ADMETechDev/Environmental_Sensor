// Define the analog pin for the moisture sensor
#define MOISTURE_SENSOR_PIN 15

void setup() {
  // Initialize serial communication
  Serial.begin(115200);
  Serial.println("Moisture Sensor Reading...");
}

void loop() {
  // Read the moisture sensor value (range: 0-4095 for ESP32)
  int sensorValue = analogRead(MOISTURE_SENSOR_PIN);

  // Print the value to the Serial Monitor
  Serial.print("Moisture Sensor Value: ");
  Serial.println(sensorValue);

  // Add a delay between readings
  delay(1000);
}
