#include <HardwareSerial.h>

#define RS485_DE_RE 16  // GPIO pin to control DE/RE of MAX485
#define RXD2 17         // ESP32 RX pin for UART2
#define TXD2 18         // ESP32 TX pin for UART2
#define iso_pin 27      // Pin for ISO control

HardwareSerial RS485(2);  // Initialize UART2

void setup() {
  pinMode(RS485_DE_RE, OUTPUT);   // RS485 control pin
  pinMode(iso_pin, OUTPUT);        // ISO pin

  digitalWrite(iso_pin, HIGH);     // Enable ISO
  digitalWrite(RS485_DE_RE, LOW);  // Set to receive mode

  Serial.begin(115200);  // Initialize Serial Monitor
  RS485.begin(9600, SERIAL_8N1, RXD2, TXD2);  // Initialize UART2 for RS485

  Serial.println("ESP32 RS485 Receiver ready...");
}

void loop() {
  // Check if data is available from ATtiny1616
  if (RS485.available() > 0) {
    String message = RS485.readStringUntil('\n');  // Read message until newline
    message.trim();  // Remove extra whitespace or newlines

    if (message.length() > 0) {
      Serial.print("Received: ");
      Serial.println(message);  // Print the message to Serial Monitor
    }
  }
}
