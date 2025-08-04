#include <DHT.h>

#define DHTPIN 2       // Define the pin where the DHT11 is connected
#define DHTTYPE DHT11  // Specify the type of DHT sensor (DHT11)

// Create a DHT object
DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(115200);
  dht.begin();  // Initialize the DHT sensor
}

void loop() {
  // Wait a few seconds between measurements
  delay(2000);

  // Read humidity and temperature
  float h = dht.readHumidity();     // Read humidity (percentage)
  float t = dht.readTemperature();  // Read temperature (Celsius)

  // Check if any reads failed
  if (isnan(h) || isnan(t)) {
    Serial.println("Failed to read from DHT sensor!");
    return;
  }

  // Print the results to the Serial Monitor
  Serial.print("Humidity: ");
  Serial.print(h);
  Serial.print(" %\t");
  Serial.print("Temperature: ");
  Serial.print(t);
  Serial.println(" *C");
}
