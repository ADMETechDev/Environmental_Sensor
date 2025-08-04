#define RS485_DE_RE 16  // GPIO pin to control DE/RE of MAX485
#define RXD2 17         // ESP32 RX pin for UART2
#define TXD2 18         // ESP32 TX pin for UART2
#define iso_pin 27

void setup() {
  pinMode(RS485_DE_RE, OUTPUT);
  pinMode(iso_pin,  OUTPUT);

  digitalWrite(iso_pin, HIGH);
  digitalWrite(RS485_DE_RE, LOW);  // Set to receive mode

  Serial.begin(115200);  // For debugging on Serial Monitor
  Serial2.begin(9600, SERIAL_8N1, RXD2, TXD2);  // Initialize UART2 for RS485
}

void loop() {
  if (Serial2.available()) {
    String message = Serial2.readStringUntil('\n');  // Read the message
    Serial.print("Received: ");
    Serial.println(message);  // Print to Serial Monitor
  }
}

