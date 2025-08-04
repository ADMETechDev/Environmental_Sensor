// Define pins for TCS3200
const int S0 = PIN_PC2;  // Connect to S0 on TCS3200
const int S1 = PIN_PC3;  // Connect to S1 on TCS3200
const int S2 = PIN_PC1;  // Connect to S2 on TCS3200
const int S3 = PIN_PC0;  // Connect to S3 on TCS3200
const int OUT = PIN_PB4; // Output frequency pin (connected to TCS3200 OUT)

// Define the LED control pin
const int LED_PIN = PIN_PA3;  // Control an LED for status indication

// Define frequency scaling
const int SCALE_LOW = LOW;
const int SCALE_HIGH = HIGH;

void setup() {
  // Set S0, S1, S2, S3 as outputs
  pinMode(S0, OUTPUT);
  pinMode(S1, OUTPUT);
  pinMode(S2, OUTPUT);
  pinMode(S3, OUTPUT);
  
  // Set output pin for the sensor's frequency signal
  pinMode(OUT, INPUT);

  // Set the LED control pin as output
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);  // Start with LED off

  // Initialize serial communication
  Serial.begin(9600);

  // Set scaling to 20% output frequency
  digitalWrite(S0, SCALE_HIGH);
  digitalWrite(S1, SCALE_LOW);

  Serial.println("TCS3200 Color Sensor Initialized");
}

long readColor(int S2_state, int S3_state) {
  // Set the sensor to read a specific color
  digitalWrite(S2, S2_state);
  digitalWrite(S3, S3_state);

  // Measure the frequency output for the selected color
  return pulseIn(OUT, LOW);
}

void loop() {
  long red, green, blue;

  // Turn the LED on to indicate reading is in progress
  digitalWrite(LED_PIN, HIGH);

  // Read Red
  red = readColor(LOW, LOW);
  Serial.print("Red: ");
  Serial.println(red);

  // Read Green
  green = readColor(HIGH, HIGH);
  Serial.print("Green: ");
  Serial.println(green);

  // Read Blue
  blue = readColor(LOW, HIGH);
  Serial.print("Blue: ");
  Serial.println(blue);

  // Turn the LED off after readings are complete
  digitalWrite(LED_PIN, LOW);

  // Add delay for stability before the next reading
  delay(1000);
}
