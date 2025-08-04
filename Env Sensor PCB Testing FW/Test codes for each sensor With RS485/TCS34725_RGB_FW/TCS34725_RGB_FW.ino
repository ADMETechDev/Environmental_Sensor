#include <Wire.h>
#include <Adafruit_TCS34725.h> // Include the TCS34725 library
#include <SoftwareSerial.h>

// Define RS485 pins
const int RS485_RX = PIN_PB2;  // RX pin for RS485 (connect to TX of RS485 module)
const int RS485_TX = PIN_PB3;  // TX pin for RS485 (connect to RX of RS485 module)
const int RS485_DE_RE = PIN_PB0; // DE/RE pin (Data Enable/Receiver Enable) for RS485 module

SoftwareSerial rs485Serial(RS485_RX, RS485_TX); // Create a SoftwareSerial object for RS485 communication

// Create an instance of the TCS34725 sensor
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

void setup() {
  Serial.begin(9600);
  while (!Serial); // Wait for the serial port to open

  // Initialize RS485 communication
  rs485Serial.begin(9600);
  
  // Set DE/RE pin as output and set to receiving mode initially
  pinMode(RS485_DE_RE, OUTPUT);
  digitalWrite(RS485_DE_RE, LOW); // Set to low for receiving

  // Initialize the TCS34725 sensor
  if (!tcs.begin()) {
    Serial.println("Could not find TCS34725 sensor, check wiring?");
    while (1);
  }

  // Set the sensor gain
  tcs.setGain(TCS34725_GAIN_4X);

  // Set the integration time (how long the sensor collects data)
  tcs.setIntegrationTime(TCS34725_INTEGRATIONTIME_50MS);
}

void loop() {
  uint16_t clear, red, green, blue;

  // Read raw color values and ambient light intensity
  tcs.getRawData(&red, &green, &blue, &clear);

  // Calculate combined RGB value
  uint32_t rgb = (uint32_t)red << 16 | (uint32_t)green << 8 | blue;
  
  // Extract individual color components
  uint8_t r = (rgb >> 16) & 0xFF;
  uint8_t g = (rgb >> 8) & 0xFF;
  uint8_t b = rgb & 0xFF;

  // Print the RGB color values to Serial Monitor
  Serial.print("RGB: ");
  Serial.print(r);
  Serial.print(", ");
  Serial.print(g);
  Serial.print(", ");
  Serial.println(b);

  // Send the RGB values over RS485
  digitalWrite(RS485_DE_RE, HIGH); // Enable transmission mode
  rs485Serial.print("R:");
  rs485Serial.print(r);
  rs485Serial.print(" G:");
  rs485Serial.print(g);
  rs485Serial.print(" B:");
  rs485Serial.println(b);
  digitalWrite(RS485_DE_RE, LOW);  // Disable transmission, enable receiving mode

  delay(500);  // Delay for stability
}
