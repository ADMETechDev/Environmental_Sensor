#include <Wire.h>
#include <avr/io.h>
#include <SoftwareSerial.h>
#include <Adafruit_BMP280.h>

SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1); // RX, TX, 1 = Inverted signal

#define DE_RE_PIN PIN_PB0  // PB0 connected to DE and RE of ISO3082

// BMP280 sensor setup
Adafruit_BMP280 bmp280;

void setup() {
  // Set DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);

  // Initialize I2C with custom pins (SDA = PA1, SCL = PA2)
  Wire.begin(PIN_PA1, PIN_PA2);

  // Initialize BMP280 sensor
  if (!bmp280.begin(0x76)) {
    Serial.println("Could not find a valid BMP280 sensor, check wiring!");
    while (1);
  }

  // Initialize UART (RS485 communication)
  mySerial.begin(9600);  // Baudrate must match ESP32

  // Start in receive mode
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE low for receive mode
}

void loop() {
  // Read pressure data from BMP280
  float pressure = bmp280.readPressure() / 100.0F;

  // Switch to transmit mode to send data
  digitalWrite(DE_RE_PIN, HIGH);  // Set DE/RE to HIGH (transmit mode)
  delay(10);  // Short delay for mode switch

  // Send pressure data to ESP32
  String message = "Pressure: " + String(pressure) + " hPa";
  mySerial.println(message);  // Send message over RS485

  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW (receive mode)

  delay(2000);  // Wait before the next cycle
}