// Pin definitions
const int bsensPin = 4;         // Battery sensor pin (analog)
const int bsensEnPin = 19;      // Battery sensor enable pin (digital)

// Battery parameters
const float minVoltage = 2.6;   // Minimum battery voltage (empty)
const float maxVoltage = 3.5;   // Maximum battery voltage (full)
const float refVoltage = 3.3;   // ESP32 reference voltage
const float maxAnalogRead = 4095.0; // Maximum analog value for 12-bit resolution

void setup() {
  Serial.begin(115200);              // Initialize serial communication
  pinMode(bsensEnPin, OUTPUT);       // Set the enable pin as an output
  digitalWrite(bsensEnPin, LOW);     // Start with the sensor disabled
}

void loop() {
  digitalWrite(bsensEnPin, HIGH);    // Enable the battery sensor
  delay(100);                        // Wait for the sensor to power up

  int batteryLevel = analogRead(bsensPin);     // Read the raw analog value
  float batteryVoltage = (batteryLevel / maxAnalogRead) * refVoltage; // Calculate the voltage

  // Map battery voltage to percentage level
  int batteryPercentage = (int)((batteryVoltage - minVoltage) / (maxVoltage - minVoltage) * 100);

  // Constrain the percentage to stay within 0-100%
  batteryPercentage = constrain(batteryPercentage, 0, 100);

  // Print results
  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage, 2);
  Serial.print(" V | Battery Level: ");
  Serial.print(batteryPercentage);
  Serial.println(" %");

  digitalWrite(bsensEnPin, LOW);     // Disable the sensor to save power
  delay(5000);                       // Delay before the next reading
}

