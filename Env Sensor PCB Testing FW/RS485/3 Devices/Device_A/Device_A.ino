#define RS485_DE_RE 4  // DE and RE pins for MAX485 connected to GPIO 4
#define TX_PIN 17      // TX pin for ESP32
#define RX_PIN 16      // RX pin for ESP32

// Function prototypes
void sendMessage(String message);
String receiveMessage();

void setup() {
  pinMode(RS485_DE_RE, OUTPUT);
  Serial.begin(9600);         // For debugging
  Serial2.begin(9600, SERIAL_8N1, RX_PIN, TX_PIN);  // RS485 communication

  // Set to receive mode initially
  digitalWrite(RS485_DE_RE, LOW);  // Receive mode
}

void loop() {
  // Send message to Arduino Nano and other devices
  sendMessage("Hello from ESP32");
  
  // Wait for a response
  String response = receiveMessage();
  if (response.length() > 0) {
    Serial.println("Received: " + response);
  }

  delay(2000);  // Send message every 2 seconds
}

void sendMessage(String message) {
  digitalWrite(RS485_DE_RE, HIGH);  // Enable transmitter (HIGH)
  delay(2);                         // Short delay for mode switch
  Serial2.println(message);         // Send message via RS485
  delay(10);                        // Short delay for transmission to complete
  digitalWrite(RS485_DE_RE, LOW);   // Switch to receiver (LOW)
}

String receiveMessage() {
  String receivedMessage = "";
  if (Serial2.available()) {
    receivedMessage = Serial2.readStringUntil('\n');  // Use '\n' to ensure the message ends
  }
  return receivedMessage;
}
