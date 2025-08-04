#include <Wire.h>
#include <Adafruit_TCS34725.h>  // Include the TCS34725 library
#include <SoftwareSerial.h>     // Include SoftwareSerial for RS485 communication

// Create an instance of the TCS34725 sensor
Adafruit_TCS34725 tcs = Adafruit_TCS34725(TCS34725_INTEGRATIONTIME_614MS, TCS34725_GAIN_1X);

// Define SoftwareSerial for RS485 communication
SoftwareSerial mySerial(PIN_PB2, PIN_PB3, 1); // RX, TX, 1 = Inverted signal

#define DE_RE_PIN PIN_PB0  // PB0 connected to DE and RE of ISO3082

void setup() {
  Serial.begin(9600);  // For debugging via serial monitor

  // Set DE/RE pin as output for RS485 communication
  pinMode(DE_RE_PIN, OUTPUT);

  // Initialize UART (RS485 communication)
  mySerial.begin(9600);  // Baud rate must match the receiving device (ESP32)

  // Start in receive mode
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE low for receive mode

  // Initialize the I2C communication with custom SDA and SCL pins
  Wire.swap(0); // Use alternative I2C pins
  Wire.begin(PIN_PA1, PIN_PA2); // Initialize I2C with SDA on PA1 and SCL on PA2

  // Initialize the TCS34725 sensor
  if (!tcs.begin()) {
    Serial.println("Could not find TCS34725 sensor, check wiring?");
    while (1);
  }
}

void loop() {
  uint16_t r, g, b, c;

  // Read raw color values and ambient light intensity
  tcs.getRawData(&r, &g, &b, &c);

  if (c > 50) {
    float sum = c;
    float red = r / sum;
    float green = g / sum;
    float blue = b / sum;

    Serial.print("R: "); Serial.print(r); Serial.print(" ");
    Serial.print("G: "); Serial.print(g); Serial.print(" ");
    Serial.print("B: "); Serial.print(b); Serial.print(" ");
    Serial.print("C: "); Serial.print(c); Serial.print(" ");

    uint16_t colorTemp = tcs.calculateColorTemperature(r, g, b);
    uint16_t lux = tcs.calculateLux(r, g, b);

    Serial.print("Color Temp: "); Serial.print(colorTemp, DEC); Serial.print("k - ");
    Serial.print("LUX: "); Serial.println(lux, DEC);

    // Determine the dominant color
    String detectedColor = "UNKNOWN";
    if (red > green && red > blue) {
      detectedColor = "RED";
      Serial.println("Detected color: RED");
    } else if (green > red && green > blue) {
      detectedColor = "GREEN";
      Serial.println("Detected color: GREEN");
    } else if (blue > red && blue > green) {
      detectedColor = "BLUE";
      Serial.println("Detected color: BLUE");
    } else {
      Serial.println("Detected color: UNKNOWN");
    }

    // Prepare the message to send over RS485
    String dataToSend = "R:" + String(r) + " G:" + String(g) + " B:" + String(b) + " C:" + String(c) + 
                        " Temp:" + String(colorTemp) + " Lux:" + String(lux) + " Color:" + detectedColor;

    // Send the color data over RS485
    sendRS485Data(dataToSend);
  } else {
    Serial.println("No Significant color Detected");
  }

  delay(2000);  // Wait before the next cycle
}

/**
 * Function to send data over RS485
 */
void sendRS485Data(String data) {
  // Switch to transmit mode
  digitalWrite(DE_RE_PIN, HIGH);  // Set DE/RE to HIGH (transmit mode)
  delay(10);  // Short delay for mode switch

  // Send the data over RS485
  mySerial.println(dataToSend);  // Send the data string over RS485
  // Serial.println("Data sent over RS485: " + data);  // Debugging

  // Switch back to receive mode
  digitalWrite(DE_RE_PIN, LOW);  // Set DE/RE to LOW (receive mode)
}
