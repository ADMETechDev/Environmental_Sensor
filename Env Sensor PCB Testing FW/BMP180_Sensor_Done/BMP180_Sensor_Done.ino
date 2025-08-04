#include <Wire.h>
#include <Adafruit_BMP085.h>

Adafruit_BMP085 bmp;

void setup() {
  Serial.begin(9600);
  Serial.println("BMP180 Pressure Sensor Test");

  if (!bmp.begin()) {
    Serial.println("Could not find a valid BMP180 sensor, check wiring!");
    while (1);
  }
}

void loop() {
  // Read pressure value
  float pressure = bmp.readPressure();

  // Convert pressure from Pa to hPa
  pressure /= 100.0;

  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  delay(1000); // Delay for a second
}
