#include <Wire.h>
#include <avr/io.h>
#include <SoftwareSerial.h>

SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1); // RX, TX, 1 = Inverted signal

#define DE_RE_PIN PIN_PB0  // PB0 connected to DE and RE of ISO3082

void setup() {
  // Set DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);

  // Initialize UART (RS485 communication)
  mySerial.begin(9600);  // Baudrate must match ESP32

  // Start in receive mode
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE low for receive mode
}

void loop() {
  // Check if data is available from the ESP32
  if (mySerial.available()) {
    String receivedMessage = mySerial.readStringUntil('\n');  // Read incoming message until newline
    Serial.println("Received: " + receivedMessage);  // Optional: print received message for debugging
    
    // Check if the received message is the specific request
    if (receivedMessage == "Request data from S1 PCB") {
      // Switch to transmit mode to send a response
      digitalWrite(DE_RE_PIN, HIGH);  // Set DE/RE to HIGH (transmit mode)
      delay(10);  // Short delay for mode switch

      // Send response message
      String responseMessage = "Response from S1 PCB";
      mySerial.println(responseMessage);  // Send response message over RS485

      // Switch back to receive mode
      digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW (receive mode)
    }
  }

  delay(200);  // Short delay to avoid rapid looping
}
