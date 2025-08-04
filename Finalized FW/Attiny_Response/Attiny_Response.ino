#include <Wire.h>
#include <avr/io.h>
#include <SoftwareSerial.h>

#define RX_PIN PIN_PB2  // RS485 RX Pin
#define TX_PIN PIN_PB3  // RS485 TX Pin
#define DE_RE_PIN PIN_PB0  // RS485 Driver Enable/Receiver Enable Pin

SoftwareSerial RS485(RX_PIN, TX_PIN, 1);

void setup() {
  pinMode(DE_RE_PIN, OUTPUT);

  RS485.begin(9600);
 
  digitalWrite(DE_RE_PIN, LOW);
}

void loop() {
 

  char receivedMessage = readRS485Message();
  if (receivedMessage == "*") {
    String response = "Response from S1";
    sendRS485Message(response);
  }
}

char readRS485Message() {
  char received = "";
  if (RS485.available()) {
    received = RS485.readStringUntil('\n');
  }
  return received;
}

void sendRS485Message(const String& response) {
  digitalWrite(DE_RE_PIN, HIGH); // Enable transmission
  delay(60);
  RS485.println(response);
  delay(60); // Allow message to send
  digitalWrite(DE_RE_PIN, LOW); // Enable reception
  delay(300);
}
