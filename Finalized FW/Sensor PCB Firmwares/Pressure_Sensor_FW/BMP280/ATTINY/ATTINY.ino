#include <Wire.h>               // I2C library
#include <Adafruit_BMP280.h>     // BMP280 library
#include <SoftwareSerial.h>      // SoftwareSerial library for RS485

// Pin definitions for ATtiny1616
#define SDA_PIN PIN_PA1
#define SCL_PIN PIN_PA2
#define RS485_TX_PIN PIN_PB2      // TX pin for RS485
#define RS485_RX_PIN PIN_PB3      // RX pin for RS485
#define RS485_CONTROL_PIN PIN_PB0 // DE/RE control pin for RS485


// Create BMP280 sensor object
Adafruit_BMP280 bmp;

// Create SoftwareSerial object for RS485 communication
SoftwareSerial mySerial(RS485_RX_PIN, RS485_TX_PIN,1); // RX, TX

void setup() {
  // Initialize I2C communication for BMP280
  Wire.begin(SDA_PIN, SCL_PIN);

  // Initialize serial communication for debugging
  //mySerial.begin(9600);

  // Initialize RS485 communication
  mySerial.begin(9600);

  // Set RS485 control pin as output
  pinMode(RS485_CONTROL_PIN, OUTPUT);
  digitalWrite(RS485_CONTROL_PIN, HIGH); // Initially in receive mode

  // Initialize BMP280 sensor
  if (!bmp.begin(0x76)) {  // Default I2C address for BMP280 is 0x76
    Serial.println("BMP280 not found");
    while (1);  // Halt if sensor initialization fails
  }

  //Serial.println("BMP280 found and initialized");
}

void loop() {
  // Read temperature and pressure from BMP280
  float temperature = bmp.readTemperature(); // Celsius
  float pressure = bmp.readPressure() / 100.0; // Convert Pa to hPa

  // Print values for debugging
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.print(" °C, Pressure: ");
  Serial.print(pressure);
  Serial.println(" hPa");

  // Prepare data to send via RS485
  String data = String(pressure) + "\n";

  // Send data over RS485
  sendRS485Data(data);

  // Add delay before the next reading
  delay(1000);
}

// Function to send data via RS485
void sendRS485Data(String data) {
  digitalWrite(RS485_CONTROL_PIN, HIGH); // Enable transmit mode
  mySerial.print(data);  // Send data
  delay(10);  // Short delay to ensure data is sent
  digitalWrite(RS485_CONTROL_PIN, LOW);  // Switch back to receive mode
}
