#include <Wire.h>
#include <Adafruit_BMP085.h>
#include <SoftwareSerial.h>  // Include the SoftwareSerial library for RS485 communication

Adafruit_BMP085 bmp;

// Define RS485 module pins
const int RS485_RX = PIN_PB2;  // Define RX pin for RS485 (connect to TX of RS485 module)
const int RS485_TX = PIN_PB3;  // Define TX pin for RS485 (connect to RX of RS485 module)
const int RS485_DE_RE = PIN_PB0; // Define DE/RE pin (Data Enable/Receiver Enable) for RS485 module

SoftwareSerial rs485Serial(RS485_RX, RS485_TX);

void setup() {
  Serial.begin(9600);
  rs485Serial.begin(9600); // Start RS485 communication
  
  // Set DE/RE pin as output
  pinMode(RS485_DE_RE, OUTPUT);
  digitalWrite(RS485_DE_RE, LOW); // Set to low for receiving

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

  // Print to serial monitor
  Serial.print("Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  // Send data over RS485
  digitalWrite(RS485_DE_RE, HIGH); // Enable transmission
  rs485Serial.print("Pressure: ");
  rs485Serial.print(pressure);
  rs485Serial.println(" hPa");
  digitalWrite(RS485_DE_RE, LOW);  // Disable transmission, enable receiving

  delay(1000); // Delay for a second
}
