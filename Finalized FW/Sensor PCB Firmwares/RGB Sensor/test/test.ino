#include <Wire.h>
#include <avr/io.h>
#include <SoftwareSerial.h>
#include <Adafruit_TCS34725.h>

// TCS34725 Sensor Pin Definitions for ATtiny1616
#define LED_EN_PIN PIN_PC1    // LED Enable pin
#define INT_PIN PIN_PC2       // Interrupt pin from the sensor

SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1); // RX, TX, 1 = Inverted signal

#define DE_RE_PIN PIN_PB0  // PB0 connected to DE and RE of ISO3082

// TCS34725 sensor setup
Adafruit_TCS34725 tcs = Adafruit_TCS34725();

void setup() {
  // Set DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);
  // Initialize UART (RS485 communication)
  mySerial.begin(9600);  // Baudrate must match ESP32

  // Initialize I2C with custom pins (SDA = PA1, SCL = PA2)
  Wire.begin(PIN_PA1, PIN_PA2);

  // Initialize TCS34725 sensor
  if (!tcs.begin()) {
    Serial.println("Failed to initialize TCS34725!");
    while (1);
  }

  // Start in receive mode
  //digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE low for receive mode
}

void loop() {
  // Read RGB color data from TCS34725
  uint16_t r, g, b, c;
  tcs.getRawData(&r, &g, &b, &c);

  // Switch to transmit mode to send data
  digitalWrite(DE_RE_PIN, HIGH);  // Set DE/RE to HIGH (transmit mode)
  delay(10);  // Short delay for mode switch

  // Send RGB data to ESP32
  String message = "R: " + String(r) + ", G: " + String(g) + ", B: " + String(b);
  mySerial.println(message);  // Send message over RS485

  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW (receive mode)

  delay(500);  // Wait before the next cycle
}