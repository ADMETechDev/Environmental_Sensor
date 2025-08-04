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

   digitalWrite(DE_RE_PIN, LOW);  // Enable receive mode

  // Isolator enabled
  digitalWrite(IS_EN, HIGH);
  // Start in receive mode
 
 
}
void loop() {
  // Switch to receive mode to listen for messages from Device B
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW (receive mode)
  delay(10);  // Short delay for mode switch

  // Check if data is available and read it
  if (rs485Serial.available()) {
    String receivedData = rs485Serial.readStringUntil('\n');  // Read incoming data
    Serial.println("Received: " + receivedData);  // Print the received message
  }
  delay(2000);  // Wait 2 seconds before the next cycle
}
