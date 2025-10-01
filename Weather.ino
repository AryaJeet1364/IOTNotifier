#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"

// DHT22 pin
constexpr int DHT_PIN = 9;

// WiFi credentials
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASSWORD = "";

// MQTT Broker
const char* MQTT_BROKER = "broker.hivemq.com";

// Objects
DHTesp dhtSensor;
WiFiClient wifiClient;
PubSubClient mqttClient(wifiClient);

// Timing
unsigned long previousMillis = 0;
const long PUBLISH_INTERVAL = 2000; // 2 seconds

void connectWiFi() {
  Serial.println("Connecting to WiFi...");
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());
}

void mqttCallback(char* topic, byte* payload, unsigned int length) {
  Serial.print("Received on [");
  Serial.print(topic);
  Serial.print("]: ");

  for (unsigned int i = 0; i < length; i++) {
    Serial.print((char)payload[i]);
  }
  Serial.println();
}

void reconnectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("Connecting to MQTT... ");
    String clientId = "ESP32Client-" + String(random(0xffff), HEX);

    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("Connected");
      mqttClient.publish("iotfrontier/mqtt", "ESP32 online");
      mqttClient.subscribe("iotfrontier/mqtt");
    } else {
      Serial.print("Failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" Retrying in 5 seconds...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  connectWiFi();

  mqttClient.setServer(MQTT_BROKER, 1883);
  mqttClient.setCallback(mqttCallback);

  dhtSensor.setup(DHT_PIN, DHTesp::DHT22);
}

void loop() {
  if (!mqttClient.connected()) {
    reconnectMQTT();
  }
  mqttClient.loop();

  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= PUBLISH_INTERVAL) {
    previousMillis = currentMillis;

    TempAndHumidity data = dhtSensor.getTempAndHumidity();

    String temperature = String(data.temperature, 2);
    String humidity = String(data.humidity, 1);

    Serial.println("Temperature: " + temperature + "°C");
    Serial.println("Humidity: " + humidity + "%");

    mqttClient.publish("iotfrontier/aryajeet_temp", temperature.c_str());
    mqttClient.publish("iotfrontier/aryajeet_hum", humidity.c_str());
  }
}
