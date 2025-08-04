#include <SoftwareSerial.h>

#define TX_PIN 18    // TX pin for RS485 communication
#define RX_PIN 17    // RX pin for RS485 communication
#define DE_RE_PIN 16 // DE/RE pin to control RS485 transmit/receive mode
#define ISO_PIN 27

// Define pins for the Red, Green, and Blue LEDs
#define RED_LED_PIN 5
#define GREEN_LED_PIN 12
#define BLUE_LED_PIN 13

SoftwareSerial rs485Serial(RX_PIN, TX_PIN); // RX, TX

void setup() {
  Serial.begin(115200); // Serial monitor for debugging

  // Set up DE/RE pin as output
  pinMode(DE_RE_PIN, OUTPUT);

  pinMode(ISO_PIN, OUTPUT);
  
  // Start RS485 communication
  rs485Serial.begin(9600); // Baud rate must match the ATtiny
  
  digitalWrite(ISO_PIN, HIGH);

  // Start in receive mode
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW for receive mode

  // Set LED pins as output
  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(GREEN_LED_PIN, OUTPUT);
  pinMode(BLUE_LED_PIN, OUTPUT);

  
}

void requestDataFromPCB(const String& pcbName, const String& requestMessage) {
  // Send a request message
  digitalWrite(DE_RE_PIN, HIGH); // Set DE/RE to HIGH for transmit mode
  delay(10); // Short delay for mode switch
  
  rs485Serial.println(requestMessage); // Send request message
  Serial.println("Sent: " + requestMessage); // Debug print
  
  // Switch back to receive mode
  digitalWrite(DE_RE_PIN, LOW); // Set DE/RE to LOW for receive mode
  
  // Wait for a response
  unsigned long startTime = millis();
  bool responseReceived = false;

  while (millis() - startTime < 500) { // Wait up to 500ms for a response
    if (rs485Serial.available()) {
      int receivedMessage = rs485Serial.read(); // Read incoming message
      Serial.write(receivedMessage);
      responseReceived = true;
    }
  }

  if (!responseReceived) {
    Serial.println("No response from " + pcbName);
  } else {
    Serial.println(); // Add newline after response
  }
}

void loop() {

  RGB_Pattern();

  requestDataFromPCB("S1 PCB", "Request data from S1 PCB");
  delay(1000); // Wait before sending the next request

  requestDataFromPCB("S2 PCB", "Request data from S2 PCB");
  delay(1000); // Wait before sending the next request

  requestDataFromPCB("S3 PCB", "Request data from S3 PCB");
  delay(1000); // Wait before starting the next cycle
}

void RGB_Pattern(){
   // Red to Green
  for (int i = 0; i <= 255; i++) {
    analogWrite(RED_LED_PIN, 255 - i); // Decrease Red
    analogWrite(GREEN_LED_PIN, i);     // Increase Green
    analogWrite(BLUE_LED_PIN, 0);      // Keep Blue off
    delay(10); // Adjust for smoother/faster transition
  }
  
  // Green to Blue
  for (int i = 0; i <= 255; i++) {
    analogWrite(RED_LED_PIN, 0);       // Keep Red off
    analogWrite(GREEN_LED_PIN, 255 - i); // Decrease Green
    analogWrite(BLUE_LED_PIN, i);      // Increase Blue
    delay(10);
  }

  // Blue to Red
  for (int i = 0; i <= 255; i++) {
    analogWrite(RED_LED_PIN, i);       // Increase Red
    analogWrite(GREEN_LED_PIN, 0);     // Keep Green off
    analogWrite(BLUE_LED_PIN, 255 - i); // Decrease Blue
    delay(10);
  }
}
