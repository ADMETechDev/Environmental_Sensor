// Pin definitions
const int chgPin = 34;         // Pin connected to CHG status
const int stbyPin = 35;       // Pin connected to STBY status

void setup() {
  Serial.begin(115200);              // Initialize serial communication
  pinMode(chgPin, INPUT);            // Set CHG pin as input
  pinMode(stbyPin, INPUT);           // Set STBY pin as input
}

void loop() {
  int chgStatus = digitalRead(chgPin);     // Read CHG pin status
  int stbyStatus = digitalRead(stbyPin);   // Read STBY pin status

  // Report CHG status
  if (chgStatus == HIGH) {
    Serial.println("Charging Status: Not Charging");
  } else {
    Serial.println("Charging Status: Charging");
  }

  // Report STBY status
  if (stbyStatus == HIGH) {
    Serial.println("Standby Status: Active");
  } else {
    Serial.println("Standby Status: Standby");
  }

  Serial.println("-----------------------");  // Separator for readability
  delay(2000);                         // Delay for readability of output
}

