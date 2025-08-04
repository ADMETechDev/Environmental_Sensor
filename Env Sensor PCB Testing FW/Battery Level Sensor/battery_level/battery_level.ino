// Pin definitions
const int bsensPin = 4;        // Battery sensor pin (analog)
const int bsensEnPin = 19;     // Battery sensor enable pin (digital)

// Variables
int batteryLevel = 0;          // To store the analog reading of battery level
float batteryVoltage = 0.0;    // To store the calculated battery voltage
const float maxAnalogRead = 4095.0; // Maximum analog value (12-bit resolution)
const float refVoltage = 3.3;       // Reference voltage (ESP32, typically 3.3V)

void setup() {
  Serial.begin(115200);              // Initialize serial communication
  pinMode(bsensEnPin, OUTPUT);       // Set the enable pin as an output
  digitalWrite(bsensEnPin, LOW);     // Start with the sensor disabled
}

void loop() {
  digitalWrite(bsensEnPin, HIGH);    // Enable the battery sensor
  delay(100);                        // Give some time for the sensor to power up

  batteryLevel = analogRead(bsensPin);  // Read the analog value from the battery sensor
  batteryVoltage = (batteryLevel / maxAnalogRead) * refVoltage; // Calculate voltage

  Serial.print("Battery Level (Analog): ");
  Serial.print(batteryLevel);
  Serial.print("  | Battery Voltage: ");
  Serial.print(batteryVoltage, 2);
  Serial.println(" V");

  digitalWrite(bsensEnPin, LOW);     // Disable the sensor to save power
  delay(5000);                       // Delay before the next reading
}

