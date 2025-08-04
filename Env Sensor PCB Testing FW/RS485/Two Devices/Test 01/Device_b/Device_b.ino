#define RS485_DE_RE PIN_PB0   // DE and RE pins for MAX485
#define TX_PIN PIN_PB3        // TX pin for RS485
#define RX_PIN PIN_PB2        // RX pin for RS485

void setup() {
  pinMode(RS485_DE_RE, OUTPUT);
  Serial0.begin(9600);  // Initialize UART on ATtiny 1616
  
  // Set to transmitter mode
  digitalWrite(RS485_DE_RE, HIGH);
}

void loop() {
  // Send a continuous message every second
  sendMessage("Hello from ATtiny 1616");
  delay(1000);  // 1 second delay between messages
}

void sendMessage(String message) {
  Serial0.println(message);  // Send message via RS485
}
