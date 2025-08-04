#include <Wire.h>
#include <Adafruit_TCS34725.h>

// Pin definitions for ATtiny1616
//#define LED_EN_PIN PIN_PC1  // LED Enable pin
//#define INT_PIN PIN_PC2     // Interrupt pin from the sensor

// Initialize the TCS34725 sensor (gain = 1x, integration time = 2.4ms)
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_2_4MS, TCS34725_GAIN_1X);

void setup() {
  // Initialize the LED_EN pin to enable the sensor LED
 // pinMode(LED_EN_PIN, OUTPUT);
  //digitalWrite(LED_EN_PIN, HIGH);  // Turn on sensor LED

  //pinMode(INT_PIN, INPUT);  // Set interrupt pin as input

  // Initialize I2C communication on custom pins (SDA = PA1, SCL = PA2)
  Wire.begin(21, 22);  // ATtiny1616 custom I2C initialization

  // Start Serial communication (for debugging, use a UART bridge if needed)
  Serial.begin(9600);
  while (!Serial);  // Wait for Serial to be ready (optional, for testing)

  // Initialize the TCS34725 sensor
  if (!tcs.begin()) {
    Serial.println("TCS34725 not found. Check wiring!");
    while (1);  // Halt if sensor is not found
  }

  Serial.println("TCS34725 sensor initialized successfully.");
}

void loop() {
  // Variables to store color readings
  uint16_t r, g, b, c;

  // Read raw color data from the sensor
  tcs.getRawData(&r, &g, &b, &c);

  // Calculate color temperature and lux
  uint16_t colorTemp = tcs.calculateColorTemperature(r, g, b);
  uint16_t lux = tcs.calculateLux(r, g, b);

  // Print the readings to Serial (for debugging)
  Serial.print("R: "); Serial.print(r);
  Serial.print(" G: "); Serial.print(g);
  Serial.print(" B: "); Serial.print(b);
  Serial.print(" C: "); Serial.print(c);
  Serial.print(" Temp: "); Serial.print(colorTemp); Serial.print(" K");
  Serial.print(" Lux: "); Serial.println(lux);

  // Delay before the next reading
  delay(1000);
}
