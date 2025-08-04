#include <HardwareSerial.h>

// RS485 DE/RE pin
#define DE_RE_PIN 25  // Connected to DE and RE pins of the ISO3082
#define IS_EN 27
// RS485 UART setup
HardwareSerial rs485Serial(2);  // UART2 (TX: GPIO 17, RX: GPIO 16)

void setup() {
  // Initialize serial communication for debugging
  Serial.begin(115200);
 
  // Initialize RS485 UART
  rs485Serial.begin(9600, SERIAL_8N1, 26, 18);  // RX=GPIO 17, TX=GPIO 18
 
  // Set DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);

  // Isolator enable
  pinMode(IS_EN, OUTPUT);

  // Isolator enabled
  digitalWrite(IS_EN, HIGH);
  // Start in receive mode
 
 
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
  
  // Check if there is a response from the ATtiny
  while (rs485Serial.available()) {
    int receivedMessage = rs485Serial.read(); // Read incoming message
    Serial.write(receivedMessage);
    Serial.println("Received: " + receivedMessage); // Print response message to serial monitor

      // Wait briefly to see if there's a response
  delay(100); // Adjust delay based on expected response time
  }

 // digitalWrite(DE_RE_PIN, HIGH);
  
  delay(2000); // Wait before sending the next request
}