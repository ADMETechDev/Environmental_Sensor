#include <Wire.h>
#include <Adafruit_TCS34725.h>
#include <avr/io.h>
#include <SoftwareSerial.h>

// TCS34725 Sensor Pin Definitions for ATtiny1616
#define LED_EN_PIN PIN_PC1    // LED Enable pin
#define INT_PIN PIN_PC2       // Interrupt pin from the sensor

const int MAX_COLOR_VALUE = 255;
const boolean USE_GAMMA_CORRECTION = true;

// RS485 Communication Pin Definitions
#define DE_RE_PIN PIN_PB0     // DE/RE pin for RS485 transmit/receive control
SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1); // RX, TX, inverted signal

// TCS34725 Sensor Initialization (integration time = 50ms, gain = 4x)
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_50MS, TCS34725_GAIN_4X);

// our RGB -> eye-recognized gamma color
// See: https://learn.adafruit.com/chameleon-scarf/code
byte _gammaTable[256];


void setup() {
  // RS485 Communication Setup
  pinMode(DE_RE_PIN, OUTPUT);
  Serial.begin(9600);
  mySerial.begin(9600);       // Set baud rate to match ESP32
  digitalWrite(DE_RE_PIN, LOW);  // Start in receive mode

  // TCS34725 Sensor Setup
  pinMode(LED_EN_PIN, OUTPUT);
  digitalWrite(LED_EN_PIN, LOW);  // Turn off LED initially
  pinMode(INT_PIN, INPUT);

  // Initialize I2C with custom pins (SDA = PA1, SCL = PA2)
  Wire.begin(PIN_PA1, PIN_PA2);
  
  // Initialize TCS34725 Sensor
  if (!tcs.begin()) {
    Serial.println("TCS34725 sensor not found. Check wiring!");
    while (1);
  }
  Serial.println("TCS34725 sensor initialized successfully.");

  // Gamma table code from: https://learn.adafruit.com/chameleon-scarf/code
  // Corrects color output based on human perception
  for (int i = 0; i < 256; i++) {
    float x = i;
    x /= 255;
    x = pow(x, 2.5);
    x *= 255;

    _gammaTable[i] = x;
  }
}

void loop() {
  // Check if the interrupt pin (INT_PIN) is triggered, indicating an object is detected
  if (digitalRead(INT_PIN) == LOW) {
    mySerial.println("Object detected, taking color reading...");

    // Turn on the sensor's LED to illuminate the object
    digitalWrite(LED_EN_PIN, HIGH);
    delay(500);

    // Variables to store color readings
    uint16_t r, g, b, c;
    tcs.getRawData(&r, &g, &b, &c);

    // Calculate color temperature and lux
    uint16_t colorTemp = tcs.calculateColorTemperature(r, g, b);
    uint16_t lux = tcs.calculateLux(r, g, b);

    // Switch to transmit mode for RS485
    digitalWrite(DE_RE_PIN, HIGH);
    delay(10);

    // Send the color sensor data over RS485
    mySerial.print("R: "); mySerial.print(r);
    mySerial.print(" G: "); mySerial.print(g);
    mySerial.print(" B: "); mySerial.print(b);
    mySerial.print(" C: "); mySerial.print(c);
    mySerial.print(" Temp: "); mySerial.print(colorTemp); mySerial.print(" K");
    mySerial.print(" Lux: "); mySerial.println(lux);

    // Return to receive mode for RS485
    digitalWrite(DE_RE_PIN, LOW);
    
    // Turn off the sensor's LED after taking the reading
    digitalWrite(LED_EN_PIN, LOW);
    delay(1000);  // Delay before the next reading
  }
}
