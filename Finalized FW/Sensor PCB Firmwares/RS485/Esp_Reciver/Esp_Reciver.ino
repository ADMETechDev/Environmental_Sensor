#include <SoftwareSerial.h>

#define TX_PIN 18       // TX pin for RS485 communication
#define RX_PIN 17       // RX pin for RS485 communication
#define DE_RE_PIN 25    // DE/RE pin to control RS485 transmit/receive mode
#define ISO_PIN 27

SoftwareSerial rs485Serial(RX_PIN, TX_PIN); // RX, TX

void setup() {
  Serial.begin(115200); // Serial monitor for debugging

  // Set up DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);
  pinMode(ISO_PIN, OUTPUT);
  
  // Start RS485 communication
  rs485Serial.begin(9600); // Baud rate must match the ATtiny
  digitalWrite(ISO_PIN, HIGH);

  // Set to receive mode initially
  digitalWrite(DE_RE_PIN, LOW);  // DE/RE LOW for receive mode
}

void loop() {
  // Check if there is a message from the ATtiny
  if (rs485Serial.available()) {
    String receivedMessage = "";
    
    // Read the full message
    while (rs485Serial.available()) {
      char incomingByte = rs485Serial.read();
      receivedMessage += incomingByte;
    }
    
    // Print the received message to the serial monitor
    Serial.print("Received: ");
    Serial.println(receivedMessage);
  }

  delay(100); // Adjust delay based on expected message frequency
}
