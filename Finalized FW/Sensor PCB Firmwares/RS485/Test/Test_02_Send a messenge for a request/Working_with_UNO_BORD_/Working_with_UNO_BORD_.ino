#include <SoftwareSerial.h>

#define TX_PIN 1    // TX pin for RS485 communication
#define RX_PIN 0    // RX pin for RS485 communication
#define DE_RE_PIN 4 // DE/RE pin to control RS485 transmit/receive mode

SoftwareSerial rs485Serial(RX_PIN, TX_PIN); // RX, TX

void setup() {
  // Set up DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);
  
  // Start RS485 communication
  rs485Serial.begin(9600); // Baud rate must match the ATtiny
  
  // Start in receive mode
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW for receive mode
  Serial.begin(9600); // Serial monitor for debugging
}

void loop() {
  // Send a request message to ATtiny
  digitalWrite(DE_RE_PIN, HIGH); // Set DE/RE to HIGH for transmit mode
  delay(10); // Short delay for mode switch
  
  String requestMessage = "Request data from S1 PCB";
  rs485Serial.println(requestMessage); // Send request message
  Serial.println("Sent: " + requestMessage); // Debug print
  
  // Switch back to receive mode
  digitalWrite(DE_RE_PIN, LOW); // Set DE/RE to LOW for receive mode
  
  // Wait briefly to see if there's a response
  delay(100); // Adjust delay based on expected response time
  
  // Check if there is a response from the ATtiny
  if (rs485Serial.available()) {
    String receivedMessage = rs485Serial.readStringUntil('\n'); // Read incoming message
    Serial.println("Received: " + receivedMessage); // Print response message to serial monitor
  }
  
  delay(2000); // Wait before sending the next request
}
