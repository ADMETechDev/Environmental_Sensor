#include <Wire.h>             // I2C library
#include <Adafruit_TCS34725.h> // TCS34725 library

// Pin definitions for ATtiny1616
#define SDA_PIN 21
#define SCL_PIN 22

// TCS34725 sensor object
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

void setup() {
  // Initialize TinyWireM library for I2C
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize serial for debugging (if needed)
  Serial.begin(9600);

  // Check if the TCS34725 sensor is found
  if (!tcs.begin()) {
    Serial.println("TCS34725 not found");
    while (1);
  }

  Serial.println("TCS34725 found and initialized");
}

void loop() {
  // Variables to store color data
  uint16_t r, g, b, c;

  // Read color data from the sensor
  tcs.getRawData(&r, &g, &b, &c);

  // Print the color values
  Serial.print("Red: "); Serial.print(r);
  Serial.print(" Green: "); Serial.print(g);
  Serial.print(" Blue: "); Serial.print(b);
  Serial.print(" Clear: "); Serial.println(c);

  // Add a delay before the next reading
  delay(1000);
}
