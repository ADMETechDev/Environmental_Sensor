// Pin where the button is connected
const int buttonPin = PIN_PA7; // Example: Connect button to pin 2

// Variable to store the button status
int buttonState = 0;

void setup() {
  // Initialize the button pin as an input
  pinMode(buttonPin, INPUT);

  // Initialize serial communication at 9600 baud rate
  Serial.begin(9600);
}

void loop() {
  // Read the state of the button
  buttonState = digitalRead(buttonPin);

  // Print the button state to the serial monitor
  if (buttonState == HIGH) {
    Serial.println("Button is pressed");
  } else {
    Serial.println("Button is not pressed");
  }

  // Small delay for debouncing
  delay(100);  // 100 ms delay
}
