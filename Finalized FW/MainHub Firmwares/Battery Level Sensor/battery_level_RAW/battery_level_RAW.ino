// Pin definitions
const int bsensPin = 4;        // Battery sensor pin (analog)
const int bsensEnPin = 19;     // Battery sensor enable pin (digital)

// Variable to store raw sensor data
int batteryLevel = 0;

void setup() {
  Serial.begin(115200);              // Initialize serial communication
  pinMode(bsensEnPin, OUTPUT);       // Set the enable pin as an output
  digitalWrite(bsensEnPin, LOW);     // Start with the sensor disabled
}

void loop() {
  digitalWrite(bsensEnPin, HIGH);    // Enable the battery sensor
  delay(100);                        // Wait for the sensor to power up

  batteryLevel = analogRead(bsensPin);  // Read the raw analog value from the sensor

  Serial.print("Battery Level (Raw): ");
  Serial.println(batteryLevel);         // Print the raw data

  digitalWrite(bsensEnPin, LOW);        // Disable the sensor to save power
  delay(5000);                          // Delay before the next reading
}

