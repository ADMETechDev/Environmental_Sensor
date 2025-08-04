#include <SoftwareSerial.h>

const int RX = PIN_PA2;
const int TX = PIN_PA1;


SoftwareSerial co2Serial(RX, TX); // RX, TX (You can choose other pins)

void setup() {
  Serial.begin(9600);          // Start the serial monitor
  co2Serial.begin(9600);       // Start communication with the CO2 sensor
  
  Serial.println("CO2 Sensor Reading:");
}

void loop() {
  if (co2Serial.available() > 0) {
    int value = 0;
    int bytesRead = co2Serial.readBytes((char*)&value, sizeof(value));
    
    if (bytesRead == sizeof(value)) {
      Serial.print("CO2 Level: ");
      Serial.print(value);
      Serial.println(" ppm");  // Parts per million
    } else {
      Serial.println("Failed to read CO2 data.");
    }
  }
  
  delay(1000); // Wait 1 second between readings
}

