// we can read the TX PIN Output Using Logic Analyzer 

#include <Wire.h>
#include <avr/io.h>
#include <SoftwareSerial.h>

SoftwareSerial mySerial(PIN_PB2, PIN_PB3,1); // RX, TX, 1 = Inverted signal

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
  // Switch to transmit mode to send data
  digitalWrite(DE_RE_PIN, HIGH);  // Set DE/RE to HIGH (transmit mode)
  delay(10);  // Short delay for mode switch
 
  // Send message to ESP32
  String testMessage = "Test from ATtiny";
  mySerial.println(testMessage);  // Send test message over RS485

  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW (receive mode)
 
  delay(2000);  // Wait before the next cycle
}