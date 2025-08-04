#include <Wire.h>               // I2C library
#include <Adafruit_BMP280.h>     // BMP280 library
#include <SoftwareSerial.h>      // RS485 software serial

// Pin definitions for ATtiny1616
#define SDA_PIN PIN_PA1
#define SCL_PIN PIN_PA2
#define DE_RE_PIN PIN_PB0        // DE/RE control pin for ISO3082 module

// Create BMP280 sensor object
Adafruit_BMP280 bmp;

// RS485 serial communication
SoftwareSerial rs485Serial(PIN_PB2, PIN_PB3, 1); // RX, TX, true = Inverted signal

void setup() {
  // Initialize I2C communication for BMP280
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize BMP280 sensor
  if (!bmp.begin(0x76)) {  // Default I2C address for BMP280 is 0x76
    while (1);  // Halt if sensor initialization fails
  }
  // Initialize RS485 communication
  rs485Serial.begin(9600);  // Baudrate must match ESP32
  pinMode(DE_RE_PIN, OUTPUT);
  digitalWrite(DE_RE_PIN, LOW);  // Start in receive mode
}
void loop() {
  // Read temperature and pressure values
  float pressure = bmp.readPressure() / 100.0;  // Pressure in hPa
  //float temperature = bmp.readTemperature();    // Temperature in Celsius
 
  // Prepare the message
  String message = "Pressure: " + String(pressure) + " hPa";

  // Switch to transmit mode and send data
  digitalWrite(DE_RE_PIN, HIGH);  // Set DE/RE to HIGH (transmit mode)
  delay(10);                      // Short delay to ensure mode switch
  rs485Serial.println(message);   // Send sensor values over RS485
  digitalWrite(DE_RE_PIN, LOW);   // Switch back to receive mode

  // Wait 1 second before next reading
  delay(1000);
}