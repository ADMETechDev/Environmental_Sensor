#include <Wire.h>               // I2C library
#include <Adafruit_BMP280.h>     // BMP280 library

// Pin definitions for ATtiny1616
#define SDA_PIN PIN_PA1
#define SCL_PIN PIN_PA2

// Create BMP280 sensor object
Adafruit_BMP280 bmp;

void setup() {
  // Initialize I2C communication
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize serial communication for debugging
  Serial.begin(9600);

  // Initialize BMP280 sensor
  if (!bmp.begin(0x76)) {  // Default I2C address for BMP280 is 0x76
    //Serial.println("BMP280 not found. Check wiring!");
    while (1);  // Halt if sensor initialization fails
  }

  //Serial.println("BMP280 initialized successfully.");
}

void loop() {
  // Read temperature and pressure values
  //float temperature = bmp.readTemperature();  // Temperature in Celsius
  float pressure = bmp.readPressure() / 100.0;  // Pressure in hPa

  // Print the values for debugging
  //Serial.print("Temperature: ");
  //Serial.print(temperature);
 // Serial.print(" °C, Pressure: ");
  Serial.print(pressure);
  //Serial.println(" hPa");

  // Wait 1 second before the next reading
  delay(1000);
}

