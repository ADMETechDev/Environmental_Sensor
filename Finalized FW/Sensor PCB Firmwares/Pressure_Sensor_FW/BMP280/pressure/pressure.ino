#include <Wire.h>
#include <SoftwareSerial.h>
#include <Adafruit_BMP280.h>

#define DE_RE_PIN PIN_PB0  // Control pin for RS485 transmit/receive mode
//#define LED_EN_PIN PIN_PC1  // Optional LED to indicate sensor is active

SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1); // RX, TX, inverted signal

Adafruit_BMP280 bmp;  // Create an instance of the BMP280 sensor

void setup() {
  pinMode(DE_RE_PIN, OUTPUT);
  //pinMode(LED_EN_PIN, OUTPUT);
  //digitalWrite(LED_EN_PIN, HIGH);  // Enable sensor LED (optional)

  mySerial.begin(9600);  // Initialize the RS485 communication
  digitalWrite(DE_RE_PIN, LOW);  // Start in receive mode
  
  // Initialize BMP280 sensor
  if (!bmp.begin()) {
    mySerial.println("BMP280 not found!");  // Error if sensor is not found
    while (1);  // Halt execution
  }
}

void loop() {
  // Read pressure and temperature from BMP280
  float pressure = bmp.readPressure() / 100.0F;  // Pressure in hPa (hectopascal)
  float temperature = bmp.readTemperature();  // Temperature in Celsius
  
  // Create a message with sensor data
  String sensorData = "Pressure: " + String(pressure) + " hPa, Temp: " + String(temperature) + " °C";
  
  // Switch to transmit mode and send sensor data
  digitalWrite(DE_RE_PIN, HIGH);  // Set RS485 to transmit mode
  delay(10);  // Short delay to ensure mode switch
  
  mySerial.println(sensorData);  // Send the sensor data over RS485
  
  digitalWrite(DE_RE_PIN, LOW);  // Switch back to receive mode
  
  delay(2000);  // Wait before sending next data
}