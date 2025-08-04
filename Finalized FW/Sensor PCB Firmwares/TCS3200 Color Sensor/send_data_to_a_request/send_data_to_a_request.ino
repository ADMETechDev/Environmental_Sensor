#include <Wire.h>
#include <avr/io.h>
#include <SoftwareSerial.h>

#define DE_RE_PIN PIN_PB0  // DE/RE control for ISO3082
#define s0 PIN_PC2         // TCS3200 sensor pins
#define s1 PIN_PC3
#define s2 PIN_PC1
#define s3 PIN_PC0
#define out PIN_PB4

int redValue = 0;
int blueValue = 0;
int greenValue = 0;
int clearValue = 0;  // Variable for clear (unfiltered) reading

SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1);  // RX, TX, 1 = Inverted signal

void setup() {
  // Set up DE/RE pin for RS485
  pinMode(DE_RE_PIN, OUTPUT);
  mySerial.begin(9600);  // Baud rate must match with ESP32

  // Initialize TCS3200 sensor pins
  pinMode(s0, OUTPUT);
  pinMode(s1, OUTPUT);
  pinMode(s2, OUTPUT);
  pinMode(s3, OUTPUT);
  pinMode(out, INPUT);

  // Set 100% output frequency scaling
  digitalWrite(s0, HIGH);
  digitalWrite(s1, HIGH);

  // Start in receive mode
  digitalWrite(DE_RE_PIN, LOW);  // RS485 receive mode
}

void loop() {
  // Check if there is a message from the ESP32
  if (mySerial.available()) {
    String receivedMessage = "";
    
    // Read the entire message
    while (mySerial.available()) {
      char incomingByte = mySerial.read();
      receivedMessage += incomingByte;
      delay(5);  // Small delay to ensure complete message reception
    }
    
    // Check if the message matches the expected request
    if (receivedMessage == "Request data from S1 Pcb") {
      // Read sensor values
      redValue = readColor(LOW, LOW);   // Read red value
      blueValue = readColor(LOW, HIGH); // Read blue value
      greenValue = readColor(HIGH, HIGH); // Read green value
      clearValue = readColor(HIGH, LOW);  // Read clear (unfiltered) value

      // Send sensor values via RS485
      digitalWrite(DE_RE_PIN, HIGH);  // Set to transmit mode
      delay(10);  // Short delay for mode switching

      mySerial.print("Red: "); mySerial.print(redValue);
      mySerial.print(", Blue: "); mySerial.print(blueValue);
      mySerial.print(", Green: "); mySerial.print(greenValue);
      mySerial.print(", Clear: "); mySerial.println(clearValue);

      digitalWrite(DE_RE_PIN, LOW);  // Return to receive mode
    }
  }
  delay(100);  // Small delay to avoid excessive checking
}

// Function to read color based on s2, s3 settings
int readColor(bool s2State, bool s3State) {
  digitalWrite(s2, s2State);
  digitalWrite(s3, s3State);
  return pulseIn(out, LOW);  // Measure pulse duration
}

