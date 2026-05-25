/*
 * IoT Cloud Bulb Control
 * Author: Kotakala Charandeep
 * Description: Controls a light bulb remotely via IoT cloud using ESP8266 and MQTT
 * Hardware: NodeMCU ESP8266, Relay Module (D1), LED/Bulb
 *
 * Setup:
 * 1. Install ESP8266 board in Arduino IDE
 * 2. Install libraries: PubSubClient, ESP8266WiFi
 * 3. Update WiFi credentials and MQTT broker details below
 */

#include <ESP8266WiFi.h>
#include <PubSubClient.h>

// ---- CONFIGURATION ---- //
const char* WIFI_SSID     = "YOUR_WIFI_NAME";       // replace with your WiFi name
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";   // replace with your WiFi password
const char* MQTT_BROKER   = "broker.hivemq.com";    // free public MQTT broker
const int   MQTT_PORT     = 1883;
const char* MQTT_TOPIC_SUB = "charandeep/bulb/control";  // subscribe for commands
const char* MQTT_TOPIC_PUB = "charandeep/bulb/status";   // publish status updates
const char* CLIENT_ID     = "ESP8266_Bulb_01";
// ----------------------- //

#define RELAY_PIN D1   // relay connected to D1 (GPIO5)
#define LED_PIN   D4   // onboard LED for status indication

WiFiClient espClient;
PubSubClient mqttClient(espClient);

bool bulbState = false;
unsigned long lastReconnectAttempt = 0;

void setup() {
  Serial.begin(115200);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, LOW);   // bulb OFF at start
  digitalWrite(LED_PIN, HIGH);    // onboard LED OFF (active LOW)

  connectWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(onMessageReceived);
  connectMQTT();
}

void loop() {
  if (!mqttClient.connected()) {
    unsigned long now = millis();
    if (now - lastReconnectAttempt > 5000) {
      lastReconnectAttempt = now;
      connectMQTT();
    }
  }
  mqttClient.loop();
}

// Connect to WiFi
void connectWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 20) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
    digitalWrite(LED_PIN, LOW);   // onboard LED ON = WiFi connected
  } else {
    Serial.println("\nWiFi connection failed. Restarting...");
    ESP.restart();
  }
}

// Connect to MQTT broker
void connectMQTT() {
  Serial.print("Connecting to MQTT broker...");
  if (mqttClient.connect(CLIENT_ID)) {
    Serial.println("connected!");
    mqttClient.subscribe(MQTT_TOPIC_SUB);
    publishStatus();
  } else {
    Serial.print("failed, rc=");
    Serial.println(mqttClient.state());
  }
}

// Callback when MQTT message is received
void onMessageReceived(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (unsigned int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  message.trim();
  message.toUpperCase();

  Serial.print("Command received: ");
  Serial.println(message);

  if (message == "ON") {
    bulbState = true;
    digitalWrite(RELAY_PIN, HIGH);
    Serial.println("Bulb turned ON");
  } else if (message == "OFF") {
    bulbState = false;
    digitalWrite(RELAY_PIN, LOW);
    Serial.println("Bulb turned OFF");
  } else if (message == "TOGGLE") {
    bulbState = !bulbState;
    digitalWrite(RELAY_PIN, bulbState ? HIGH : LOW);
    Serial.println(bulbState ? "Bulb toggled ON" : "Bulb toggled OFF");
  } else {
    Serial.println("Unknown command. Use ON, OFF, or TOGGLE.");
  }

  publishStatus();
}

// Publish current bulb status back to cloud
void publishStatus() {
  String status = bulbState ? "ON" : "OFF";
  mqttClient.publish(MQTT_TOPIC_PUB, status.c_str());
  Serial.print("Status published: ");
  Serial.println(status);
}
