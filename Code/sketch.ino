
#include <WiFi.h>
#include <PubSubClient.h>
#include "DHT.h"
#include <HTTPClient.h>

// ---------------- PIN CONFIGURATION ----------------

#define DHTPIN 4
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

const int soilPin = 34;
const int ldrPin = 35;
const int relayPin = 25;

// ---------------- WIFI CONFIGURATION ----------------

const char* ssid = "Wokwi-GUEST";
const char* password = "";

// ---------------- MQTT CONFIGURATION ----------------

const char* mqtt_server = "broker.emqx.io";
const int mqtt_port = 1883;

const char* dataTopic = "farm/node1/data";
const char* statusTopic = "farm/node1/status";
const char* controlTopic = "farm/node1/control";

WiFiClient espClient;
PubSubClient client(espClient);

// ---------------- THINGSPEAK CONFIGURATION ----------------

// Replace with your actual ThingSpeak Write API Key.
const char* writeAPIKey = "TZX5A8WVH8STYBYC";

const char* thingspeakServer =
  "http://api.thingspeak.com/update";

unsigned long lastThingSpeakUpload = 0;

const unsigned long thingSpeakInterval = 15000;

// ---------------- IRRIGATION CONFIGURATION ----------------

const int soilThreshold = 1500;

// Relay is active LOW.
bool pumpState = false;

// false = Automatic mode
// true = Manual mode
bool manualMode = false;

// ---------------- WIFI CONNECTION ----------------

void connectWiFi() {

  Serial.print("Connecting to WiFi");

  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {

    delay(500);
    Serial.print(".");
  }

  Serial.println();
  Serial.println("WiFi Connected!");

  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

// ---------------- MQTT CALLBACK ----------------

void mqttCallback(char* topic, byte* payload,
                  unsigned int length) {

  String command = "";

  for (unsigned int i = 0; i < length; i++) {
    command += (char)payload[i];
  }

  command.trim();

  Serial.print("Received MQTT Command: ");
  Serial.println(command);

  if (String(topic) != controlTopic) {
    return;
  }

  if (command == "ON") {

    manualMode = true;
    pumpState = true;

    digitalWrite(relayPin, LOW);

    Serial.println("Manual Mode: Pump ON");
  }

  else if (command == "OFF") {

    manualMode = true;
    pumpState = false;

    digitalWrite(relayPin, HIGH);

    Serial.println("Manual Mode: Pump OFF");
  }

  else if (command == "AUTO") {

    manualMode = false;

    Serial.println("Automatic Irrigation Mode Restored");
  }

  else {

    Serial.println("Unknown Command Received");
  }
}

// ---------------- MQTT CONNECTION ----------------

void reconnectMQTT() {

  while (!client.connected()) {

    Serial.print("Connecting to MQTT...");

    String clientId = "FarmNode1-";
    clientId += String((uint32_t)ESP.getEfuseMac(), HEX);

    if (client.connect(clientId.c_str())) {

      Serial.println("Connected to MQTT Broker!");

      client.subscribe(controlTopic);

      Serial.println("Subscribed to Pump Control Topic!");

    } else {

      Serial.print("Failed, State: ");
      Serial.println(client.state());

      delay(2000);
    }
  }
}

// ---------------- THINGSPEAK UPLOAD ----------------

void uploadToThingSpeak(float temperature,
                        float humidity,
                        int soil,
                        int light) {

  if (WiFi.status() != WL_CONNECTED) {

    Serial.println("ThingSpeak: WiFi unavailable");
    return;
  }

  HTTPClient http;

  http.begin(thingspeakServer);

  http.addHeader(
    "Content-Type",
    "application/x-www-form-urlencoded"
  );

  String postData = "api_key=" + String(writeAPIKey);

  postData += "&field1=" + String(temperature, 1);
  postData += "&field2=" + String(humidity, 1);
  postData += "&field3=" + String(soil);
  postData += "&field4=" + String(light);

  int responseCode = http.POST(postData);

  if (responseCode > 0) {

    Serial.print("ThingSpeak HTTP Response: ");
    Serial.println(responseCode);

    String response = http.getString();

    Serial.print("ThingSpeak Entry ID: ");
    Serial.println(response);

    if (response.toInt() > 0) {

      Serial.println("Cloud Upload Successful!");

    } else {

      Serial.println("ThingSpeak Upload Rejected!");
    }

  } else {

    Serial.print("ThingSpeak Error: ");
    Serial.println(responseCode);
  }

  http.end();
}

// ---------------- SETUP ----------------

void setup() {

  Serial.begin(115200);

  dht.begin();

  pinMode(relayPin, OUTPUT);

  // Pump initially OFF
  digitalWrite(relayPin, HIGH);

  analogReadResolution(12);

  connectWiFi();

  client.setServer(mqtt_server, mqtt_port);

  client.setCallback(mqttCallback);

  Serial.println();
  Serial.println("================================");
  Serial.println("SMART AGRICULTURE SYSTEM STARTED");
  Serial.println("================================");
}

// ---------------- MAIN LOOP ----------------

void loop() {

  // Check WiFi connection
  if (WiFi.status() != WL_CONNECTED) {

    connectWiFi();
  }

  // Check MQTT connection
  if (!client.connected()) {

    reconnectMQTT();
  }

  // Process incoming MQTT commands
  client.loop();

  // ---------------- SENSOR READINGS ----------------

  float temperature = dht.readTemperature();
  float humidity = dht.readHumidity();

  int soil = analogRead(soilPin);
  int light = analogRead(ldrPin);

  if (isnan(temperature) || isnan(humidity)) {

    Serial.println("DHT22 reading failed!");

    delay(5000);
    return;
  }

  // ---------------- JSON DATA ----------------

  char msg[200];

  snprintf(msg, sizeof(msg),
    "{\"temp\":%.1f,\"hum\":%.1f,\"soil\":%d,\"light\":%d}",
    temperature, humidity, soil, light
  );

  // Publish sensor readings to MQTT
  if (client.publish(dataTopic, msg)) {

    Serial.print("Published Sensor Data: ");
    Serial.println(msg);

  } else {

    Serial.println("Sensor data publishing failed!");
  }

  // ---------------- IRRIGATION CONTROL ----------------

  if (!manualMode) {

    if (soil < soilThreshold) {

      pumpState = true;

      digitalWrite(relayPin, LOW);

    } else {

      pumpState = false;

      digitalWrite(relayPin, HIGH);
    }
  }

  // ---------------- PUMP STATUS ----------------

  const char* status = pumpState ? "PumpON" : "PumpOFF";

  client.publish(statusTopic, status);

  Serial.print("Operating Mode: ");
  Serial.println(manualMode ? "MANUAL" : "AUTOMATIC");

  Serial.print("Pump Status: ");
  Serial.println(status);

  // ---------------- THINGSPEAK CLOUD UPLOAD ----------------

  if (millis() - lastThingSpeakUpload >= thingSpeakInterval) {

    uploadToThingSpeak(
      temperature,
      humidity,
      soil,
      light
    );

    lastThingSpeakUpload = millis();
  }

  Serial.println("--------------------------------");

  delay(5000);
}