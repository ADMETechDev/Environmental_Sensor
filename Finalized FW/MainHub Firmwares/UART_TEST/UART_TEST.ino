void setup() {
  Serial.begin(115200);  // Start serial communication at 115200 baud
  Serial.println("UART Echo Test: Type something and press Enter.");
}

void loop() {
  if (Serial.available() > 0) {          // Check if data is available to read
    char incomingChar = Serial.read();   // Read the incoming character
    Serial.print(incomingChar);          // Echo the character back to the serial monitor
  }
}
