#define TDS_PIN 39  // Use A0 for Arduino or GPIO 15 for ESP32

const float VREF = 3.3;         // Reference voltage of ADC (3.3V for ESP32)
const int ADC_RESOLUTION = 4095; // 12-bit ADC resolution (0-4095 for ESP32)
const float TEMP = 25.0;         // Water temperature in Celsius (adjust if needed)
const float TDS_FACTOR = 0.5;    // Conversion factor for TDS (check your sensor’s docs)

void setup() {

  pinMode(TDS_PIN, INPUT);
  Serial.begin(115200);
  Serial.println("TDS Sensor Reading...");
}

void loop() {
  // Read the raw analog value
  int analogValue = analogRead(TDS_PIN);

  // Calculate the voltage from the raw analog value
  float voltage = (analogValue / (float)ADC_RESOLUTION) * VREF;

  // Convert voltage to electrical conductivity (EC) value
  float ecValue = (voltage / TDS_FACTOR);  // EC value in mS/cm

  // Convert EC to TDS value in ppm (with temperature compensation)
  float tdsValue = ecValue * (1.0 + 0.02 * (TEMP - 25.0)) * 1000;

  // Print the values to the Serial Monitor
  Serial.print("Analog Value: ");
  Serial.print(analogValue);
  Serial.print(" | Voltage: ");
  Serial.print(voltage, 2);
  Serial.print(" V | TDS: ");
  Serial.print(tdsValue, 2);
  Serial.println(" ppm");

  delay(1000);  // Delay for 1 second
}

