#include <WiFi.h>
#include "ThingSpeak.h"

const char* ssid = "Indhu";         // 🔹 Enter your Wi-Fi name
const char* password = "indhu1585"; // 🔹 Enter your Wi-Fi password

WiFiClient client;

// ThingSpeak settings
unsigned long channelID = 3161522;   // 🔹 Replace with your ThingSpeak Channel ID
const char* writeAPIKey = "RMSO5RJCEH3ZXG8G";    // 🔹 Replace with your Write API Key

int pirPin = 13;     // PIR output connected to GPIO 13
int ledPin = 2;      // Onboard LED pin
int pirState = LOW;
int val = 0;

void setup() {
  Serial.begin(115200);
  pinMode(pirPin, INPUT_PULLDOWN); // stabilize PIR input
  pinMode(ledPin, OUTPUT);

  delay(2000);
  Serial.println("Connecting to Wi-Fi...");

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n✅ Wi-Fi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  ThingSpeak.begin(client);
  Serial.println("PIR Sensor Active...");
}

void loop() {
  val = digitalRead(pirPin);

  if (val == HIGH && pirState == LOW) {
    Serial.println("⚠️  Motion Detected!");
    digitalWrite(ledPin, HIGH);
    ThingSpeak.writeField(channelID, 1, 1, writeAPIKey);  // 1 = Motion
    pirState = HIGH;
  } 
  else if (val == LOW && pirState == HIGH) {
    Serial.println("✅  No Motion");
    digitalWrite(ledPin, LOW);
    ThingSpeak.writeField(channelID, 1, 0, writeAPIKey);  // 0 = No Motion
    pirState = LOW;
  }

  delay(500);
}
