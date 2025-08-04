#define BLYNK_TEMPLATE_ID "TMPL6LhDDDPgK"
#define BLYNK_TEMPLATE_NAME "Environmental sensor 02"

#include <HardwareSerial.h>   // For RS485 communication
#include <BlynkSimpleEsp32.h> // Blynk library

// RS485 connections
#define RS485_CONTROL_PIN 16   // GPIO4 to control DE/RE pin
#define RS485_RX_PIN 17       // GPIO16 for RS485 RX
#define RS485_TX_PIN 18       // GPIO17 for RS485 TX
#define ISOLATOR_EN 27

// Blynk credentials
char auth[] = "seFIh96xoNeTmjpdSaQA5GQgvJT8jsoi";  // Replace with your Blynk authentication token
char ssid[] = "ADME.GROUP-2.4G_EXT";      // Replace with your WiFi SSID
char pass[] = "9232adme";  // Replace with your WiFi password

// Create a Serial port for RS485
HardwareSerial rs485(1);  // Use Serial1 for RS485

void setup() {
  // Start serial communication for debugging
  Serial.begin(115200);

  // Start RS485 communication
  rs485.begin(9600, SERIAL_8N1, RS485_RX_PIN, RS485_TX_PIN);
  pinMode(ISOLATOR_EN, OUTPUT);  // Set EN pin as output
  digitalWrite(ISOLATOR_EN, HIGH);  // Keep EN pin high
  
  // Set RS485 control pin as output
  pinMode(RS485_CONTROL_PIN, OUTPUT);
  digitalWrite(RS485_CONTROL_PIN, LOW);  // Set to receive mode

  // Connect to Wi-Fi and Blynk
  Blynk.begin(auth, ssid, pass);
}

void loop() {
  // Check if data is available from RS485
  if (rs485.available()) {
    String receivedData = readRS485Data();  // Read incoming data

    // Parse the received data
    float temperature, pressure;
    if (parseSensorData(receivedData, temperature, pressure)) {
      // Print received data to serial monitor
     // Serial.print("Temperature: ");
     //Serial.print(temperature);
      Serial.print(" °C, Pressure: ");
      Serial.print(pressure);
      Serial.println(" hPa");

      // Send data to Blynk virtual pins
      //Blynk.virtualWrite(V0, temperature);  // Send temperature to V0
      Blynk.virtualWrite(V3, pressure);     // Send pressure to V1
    }
  }

  Blynk.run();  // Handle Blynk events
}

// Function to read data from RS485
String readRS485Data() {
  digitalWrite(RS485_CONTROL_PIN, LOW);  // Set to receive mode
  String data = "";

  // Read until a newline character is found
  while (rs485.available()) {
    char c = rs485.read();
    if (c == '\n') break;
    data += c;
  }
  return data;
}

// Function to parse sensor data (in the format "temperature,pressure")
bool parseSensorData(String data, float &temperature, float &pressure) {
  int commaIndex = data.indexOf(',');
  if (commaIndex == -1) return false;  // Invalid data format

  // Extract temperature and pressure from the string
  temperature = data.substring(0, commaIndex).toFloat();
  pressure = data.substring(commaIndex + 1).toFloat();
  return true;
}

