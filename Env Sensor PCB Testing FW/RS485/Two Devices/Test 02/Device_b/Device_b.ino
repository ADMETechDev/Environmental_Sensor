#define RS485_DE_RE PIN_PB0   // DE/RE control pin for RS485
#define TX_PIN PIN_PB3        // TX pin for RS485
#define RX_PIN PIN_PB2        // RX pin for RS485

unsigned long previousMillis = 0;  // Timer for non-blocking delays
const long interval = 1000;         // Send message every 1 second

void setup() {
  pinMode(RS485_DE_RE, OUTPUT);  // Set control pin as output
  Serial0.begin(9600);           // Initialize UART on ATtiny 1616
  
  // Set RS485 module to transmit mode initially
  digitalWrite(RS485_DE_RE, HIGH);

  Serial0.println("Setup complete, ready to send messages");
}

void loop() {
  // Send messages every second using non-blocking delay
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;  // Update timer

    sendMessage("Hello from ATtiny 1616");  // Send the message
  }
}

// Function to send a message via RS485
void sendMessage(const char* message) {
  Serial0.println(message);  // Send message via UART
}
