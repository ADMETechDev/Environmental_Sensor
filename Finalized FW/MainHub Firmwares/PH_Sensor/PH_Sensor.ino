#define PH_PIN 36  // Use A0 for Arduino or GPIO 34 for ESP32
const float VREF = 3.3;         // Reference voltage (3.3V for ESP32)
const int ADC_RESOLUTION = 4095; // ADC resolution (12-bit for ESP32)

// Variables for calibration (adjust based on your calibration process)
const float PH4_VOLTAGE = 1.5;  // Voltage reading at pH 4.0 (example)
const float PH7_VOLTAGE = 2.5;  // Voltage reading at pH 7.0 (example)

// Store the last pH value for stable printing
float lastPhValue = 0.0;

void setup() {
  Serial.begin(115200);
  Serial.println("pH Sensor Reading...");
}

void loop() {
  // Read and average multiple analog values
  float avgAnalogValue = getStableAnalogRead(PH_PIN);

  // Convert the analog reading to voltage
  float voltage = (avgAnalogValue / ADC_RESOLUTION) * VREF;

  // Calculate the pH value using a simple linear relationship
  float phValue = mapVoltageToPH(voltage);

  // Print only if the pH value changes
  if (phValue != lastPhValue) {
    Serial.print("Stable pH Value: ");
    Serial.print(phValue, 2);
    Serial.println();
    
    // Update the last pH value
    lastPhValue = phValue;
  }

  delay(1000);  // Wait 1 second before the next reading
}

// Function to take multiple readings and return the average
float getStableAnalogRead(int pin) {
  const int numReadings = 10;
  long sum = 0;

  for (int i = 0; i < numReadings; i++) {
    sum += analogRead(pin);
    delay(10);  // Small delay between readings
  }
  
  return sum / (float)numReadings;
}

// Function to map voltage to pH based on calibration points
float mapVoltageToPH(float voltage) {
  // Linear interpolation between calibration points
  float slope = (7.0 - 4.0) / (PH7_VOLTAGE - PH4_VOLTAGE);  
  float intercept = 7.0 - slope * PH7_VOLTAGE;  
  return slope * voltage + intercept;
}
