#include <SoftwareSerial.h>

// Define pins for RS485 communication
const int RS485_RX = PIN_PB2;  // Connect to TX of RS485 module
const int RS485_TX = PIN_PB3;  // Connect to RX of RS485 module
const int RS485_DE_RE = PIN_PB0; // Connect to DE/RE pin of RS485 module

SoftwareSerial rs485Serial(RS485_RX, RS485_TX); // Create a SoftwareSerial object for RS485

const int CO2_RX = PIN_PA2;  // Define RX pin for CO2 sensor (replace with correct pin if needed)
const int CO2_TX = PIN_PA1;  // Define TX pin for CO2 sensor (replace with correct pin if needed)

SoftwareSerial co2Serial(CO2_RX, CO2_TX); // Create a SoftwareSerial object for CO2 sensor

void setup() {
  Serial.begin(9600);         // Start the serial monitor
  rs485Serial.begin(9600);    // Start RS485 communication
  co2Serial.begin(9600);      // Start communication with the CO2 sensor

  // Set DE/RE pin as output
  pinMode(RS485_DE_RE, OUTPUT);
  digitalWrite(RS485_DE_RE, LOW); // Set to low for receiving

  Serial.println("CO2 Sensor Reading:");
}

void loop() {
  if (co2Serial.available() > 0) {
    int value = 0;
    int bytesRead = co2Serial.readBytes((char*)&value, sizeof(value));
    
    if (bytesRead == sizeof(value)) {
      // Print to serial monitor
      Serial.print("CO2 Level: ");
      Serial.print(value);
      Serial.println(" ppm");

      // Send data over RS485
      digitalWrite(RS485_DE_RE, HIGH); // Enable transmission
      rs485Serial.print("CO2 Level: ");
      rs485Serial.print(value);
      rs485Serial.println(" ppm");
      digitalWrite(RS485_DE_RE, LOW);  // Disable transmission, enable receiving
    } else {
      Serial.println("Failed to read CO2 data.");
    }
  }
  
  delay(1000); // Wait 1 second between readings
}
