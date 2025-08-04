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
  // Listen for message from the bus
  if (RS485Serial.available()) {
    String message = RS485Serial.readStringUntil('\n');  // Ensure full message read
    if (message != previousMessage) {  // Process only if it's a new message
      Serial.print("Received: ");
      Serial.println(message);
      
      // Update previous message to avoid duplicate processing
      previousMessage = message;

      // Send a response back to the bus
      sendMessage("Hello from Device C");
    }
  }
}

void sendMessage(String message) {
  digitalWrite(RS485_DE_RE, HIGH);  // Enable transmitter
  RS485Serial.println(message);     // Send message via RS485
  delay(10);                        // Short delay for transmission
  digitalWrite(RS485_DE_RE, LOW);   // Enable receiver
}
