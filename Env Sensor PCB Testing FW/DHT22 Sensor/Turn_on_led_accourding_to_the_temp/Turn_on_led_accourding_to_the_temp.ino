#include "DHT.h"

#define DHTPIN 5      // GPIO pin connected to the DHT sensor
#define DHTTYPE DHT11 // DHT 11

#define LED1 10   // GPIO pin connected to LED 1
#define LED2 18   // GPIO pin connected to LED 2


DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  Serial.println("DHT11 Temperature Sensor");

  dht.begin();

  //pinMode(LED1, OUTPUT);
  //pinMode(LED2, OUTPUT);

}

void loop() {
  delay(1000);  // Wait for 2 seconds between measurements

  float temperature = dht.readTemperature(); // Read temperature in Celsius

  // Check if any reads failed and exit early (to try again).
  if (isnan(temperature)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Print temperature and humidity values to the serial monitor
  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" °C");


  // Turn on LEDs based on temperature
 // if (temperature >= 35) {
  //  digitalWrite(LED1, HIGH);
  //  digitalWrite(LED2, LOW);
 //   digitalWrite(LED3, LOW);
  //  digitalWrite(LED4, LOW);
 // } else (temperature >= 30) {
 //   digitalWrite(LED1, LOW);
  //  digitalWrite(LED2, HIGH);
  //  digitalWrite(LED3, LOW);
  //  digitalWrite(LED4, LOW);

}
