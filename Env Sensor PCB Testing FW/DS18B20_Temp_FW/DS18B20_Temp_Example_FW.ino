#include <OneWire.h>
#include <DallasTemperature.h>

// Data wire is connected to pin 2 on the Arduino
#define ONE_WIRE_BUS 14

// Setup a oneWire instance to communicate with any OneWire devices
OneWire oneWire(ONE_WIRE_BUS);

// Pass oneWire reference to DallasTemperature library to communicate with the DS18B20 sensor
DallasTemperature sensors(&oneWire);
 
void setup() {
  Serial.begin(9600);
  while (!Serial); // Wait for serial monitor to open

  // Start communication with the DS18B20 sensor
  sensors.begin();
}

void loop() {
  // Request temperature conversion from all DS18B20 sensors on the bus
  sensors.requestTemperatures();

  // Read temperature from the sensor
  float temperatureCelsius = sensors.getTempCByIndex(0); // Assuming only one DS18B20 sensor is connected

  // Check if temperature reading is valid (DS18B20 may return -127 if conversion fails)
  if (temperatureCelsius != -127.00) {
    // Print the temperature in Celsius to the serial monitor
    Serial.print("Temperature: ");
    Serial.print(temperatureCelsius);
    Serial.println(" °C");
  } else {
    // If temperature reading is invalid, print an error message
    Serial.println("Error: Unable to read temperature from the sensor.");
  }

  // Wait for a while before taking the next temperature reading
  delay(1000); // Adjust delay as needed
}

