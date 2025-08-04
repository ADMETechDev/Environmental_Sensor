#include <HardwareSerial.h>

#define TX_PIN 18  // RS485 TX Pin
#define RX_PIN 26  // RS485 RX Pin
#define DE_RE_PIN 25  // RS485 Driver Enable/Receiver Enable Pin
#define IS_EN 27

HardwareSerial rs485Serial(2); // Use hardware serial port 1

void setup() {
  pinMode(DE_RE_PIN, OUTPUT);
  rs485Serial.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);

  // Isolator enable
  pinMode(IS_EN, OUTPUT);

  Serial.begin(115200);
 // Serial.println("ESP32 RS485 Master");

 // Isolator enabled
  digitalWrite(IS_EN, HIGH);

  digitalWrite(DE_RE_PIN, HIGH);
}

void loop() {
  // Send request to ATtiny
  String request = "Request Data Frpm S1 PCB";
  sendRS485Message(request);
  Serial.println("Request sent: " + request);


  // Wait for response
  String response = readRS485Message();
  if (!response.isEmpty()) {
    Serial.println("Response received: " + response);
  } else {
    Serial.println("No response received");
  }

  delay(2000); // Delay between requests
}

void sendRS485Message(const String& message) {
  digitalWrite(DE_RE_PIN, HIGH); // Enable transmission
  rs485Serial.println(message);
  delay(30); // Allow message to send
  digitalWrite(DE_RE_PIN, LOW); // Enable reception
  delay(300);
}


String readRS485Message() {
  String received = "";
  if (rs485Serial.available()) {
    received = rs485Serial.readStringUntil('\n');
  }
  return received;
}