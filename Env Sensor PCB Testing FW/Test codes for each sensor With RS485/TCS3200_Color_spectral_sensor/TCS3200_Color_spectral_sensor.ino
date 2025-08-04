#include <SoftwareSerial.h>

// Define pins for TCS3200
const int S0 = PIN_PC2;  // Connect to S0 on TCS3200
const int S1 = PIN_PC3;  // Connect to S1 on TCS3200
const int S2 = PIN_PC1;  // Connect to S2 on TCS3200
const int S3 = PIN_PC0;  // Connect to S3 on TCS3200
const int OUT = PIN_PB4; // Output frequency pin (connected to TCS3200 OUT)

// Define RS485 pins
const int RS485_RX = PIN_PB2;  // RX pin for RS485 (connect to TX of RS485 module)
const int RS485_TX = PIN_PB3;  // TX pin for RS485 (connect to RX of RS485 module)
const int RS485_DE_RE = PIN_PB0; // DE/RE pin (Data Enable/Receiver Enable) for RS485 module

SoftwareSerial rs485Serial(RS485_RX, RS485_TX); // Create a SoftwareSerial object for RS485 communication

// Define frequency scaling
const int SCALE_LOW = LOW;
const int SCALE_HIGH = HIGH;

void setup() {
  // Set S0, S1, S2, S3 as outputs
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  
  // Set output pin for the sensor
  pinMode(OUT, INPUT);

  // Initialize RS485 communication
  rs485Serial.begin(9600);
  
  // Set DE/RE pin as output and set to receiving mode initially
  pinMode(RS485_DE_RE, OUTPUT);
  digitalWrite(RS485_DE_RE, LOW); // Set to low for receiving

  // Set scaling to 20% output frequency
  digitalWrite(S0, SCALE_HIGH);
  digitalWrite(S1, SCALE_LOW);
  
  Serial.begin(9600);
  Serial.println("TCS3200 Color Sensor Initialized");
}

long readColor(int S2_state, int S3_state) {
  // Set sensor to read specific color
  digitalWrite(S2, S2_state);
  digitalWrite(S3, S3_state);

  // Measure frequency output for color
  return pulseIn(OUT, LOW);
}

void loop() {
  long red, green, blue;

  // Read Red
  red = readColor(LOW, LOW);
  Serial.print("Red: ");
  Serial.println(red);

  // Read Green
  green = readColor(HIGH, HIGH);
  Serial.print("Green: ");
  Serial.println(green);

  // Read Blue
  blue = readColor(LOW, HIGH);
  Serial.print("Blue: ");
  Serial.println(blue);

  // Send the data over RS485
  digitalWrite(RS485_DE_RE, HIGH); // Enable transmission mode
  rs485Serial.print("Red: ");
  rs485Serial.print(red);
  rs485Serial.print(", Green: ");
  rs485Serial.print(green);
  rs485Serial.print(", Blue: ");
  rs485Serial.println(blue);
  digitalWrite(RS485_DE_RE, LOW);  // Disable transmission, enable receiving mode

  // Add delay for stability
  delay(1000);
}
