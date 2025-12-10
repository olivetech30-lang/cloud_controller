#include <Arduino.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <WiFiClientSecure.h>
#include <ArduinoJson.h>
#include <Adafruit_NeoPixel.h>

// ------------------------- USER CONFIG -------------------------

const char* WIFI_SSID = "realme 3";
const char* WIFI_PASSWORD = "12345678";

const char* API_URL = "https://YOUR-VERCEL-APP.vercel.app/api/delay";

#define LED_PIN 48
#define NUM_PIXELS 1
Adafruit_NeoPixel pixels(NUM_PIXELS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Blink timing
unsigned long previousBlink = 0;
unsigned long blinkDelayMs = 1000;   // Default delay (1 sec)
bool ledState = false;

// Polling timing
unsigned long previousApiPoll = 0;
const unsigned long API_POLL_INTERVAL_MS = 1000; // Every 1s

WiFiClientSecure client;

// --------------------------------------------------------------

void setup() {
  Serial.begin(115200);
  pixels.begin();
  pixels.clear();
  pixels.show();

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.println("\nConnecting to Wi-Fi...");

  while (WiFi.status() != WL_CONNECTED) {
    delay(200);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.println(WiFi.localIP());

  client.setInsecure();  // Allow HTTPS without CA cert
}

void pollBackendForDelay() {
  if (millis() - previousApiPoll < API_POLL_INTERVAL_MS) return;
  previousApiPoll = millis();

  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient https;
  https.begin(client, API_URL);

  int httpCode = https.GET();
  if (httpCode == 200) {
    String body = https.getString();
    Serial.println("API Response: " + body);

    StaticJsonDocument<200> doc;
    DeserializationError err = deserializeJson(doc, body);
    if (!err) {
      blinkDelayMs = doc["delay"];
      Serial.print("Updated blinkDelayMs → ");
      Serial.println(blinkDelayMs);
    }
  }

  https.end();
}

void blinkLedNonBlocking() {
  if (millis() - previousBlink >= blinkDelayMs) {
    previousBlink = millis();
    ledState = !ledState;

    if (ledState)
      pixels.setPixelColor(0, pixels.Color(255, 0, 0));
    else
      pixels.setPixelColor(0, pixels.Color(0, 0, 0));

    pixels.show();
  }
}

void loop() {
  blinkLedNonBlocking();  // LED keeps flashing
  pollBackendForDelay();  // Fetch cloud value every 1s
}
