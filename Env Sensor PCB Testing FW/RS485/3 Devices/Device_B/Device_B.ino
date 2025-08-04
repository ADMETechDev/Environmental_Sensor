#include <SoftwareSerial.h>

#define RS485_DE_RE 4    // DE and RE pins for MAX485 connected to digital pin 2
#define TX_PIN 2         // TX pin for RS485 (Nano's D1)
#define RX_PIN 3         // RX pin for RS485 (Nano's D0)

SoftwareSerial RS485Serial(RX_PIN, TX_PIN);  // RS485 communication using SoftwareSerial

String previousMessage = "";  // To track and avoid duplicate messages

void setup() {
  pinMode(RS485_DE_RE, OUTPUT);
  RS485Serial.begin(9600);  // Start SoftwareSerial at 9600 baud rate
  Serial.begin(9600);       // For debugging

  // Set to receive mode initially
  digitalWrite(RS485_DE_RE, LOW);
}

void loop() {
  // Listen for message from ESP32
  if (RS485Serial.available()) {
    String message = RS485Serial.readStringUntil('\n');  // Ensure full message read
    if (message != previousMessage) {  // Process only if it's a new message
      Serial.print("Received: ");
      Serial.println(message);
      
      // Update previous message to avoid duplicate processing
      previousMessage = message;

      // Send a response back to ESP32
      sendMessage("Hello from Arduino Nano");
    }
  }
}

void sendMessage(String message) {
  digitalWrite(RS485_DE_RE, HIGH);  // Enable transmitter (HIGH)
  delay(2);                         // Short delay for mode switch
  RS485Serial.println(message);     // Send message via RS485
  delay(10);                        // Short delay for transmission to complete
  digitalWrite(RS485_DE_RE, LOW);   // Switch to receiver (LOW)
}
