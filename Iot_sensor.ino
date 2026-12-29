
#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <time.h>
#include "secrets.h"

#define DHT_PIN 4
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);

WiFiClient espClient;
PubSubClient mqtt(espClient);

const char* DEVICE_ID = "esp32-01";
const char* TOPIC = "capstone/esp32-01/telemetry";
const char* STATUS_TOPIC = "capstone/esp32-01/status";

unsigned long lastPublish = 0;
unsigned long lastReconnect = 0;

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi connected!");
}

void connectMQTT() {
  if (mqtt.connected()) return;

  if (millis() - lastReconnect < 5000) return;
  lastReconnect = millis();

  String clientId = "ESP32-" + String(ESP.getEfuseMac(), HEX);

  if (mqtt.connect(clientId.c_str(),
                   STATUS_TOPIC, 1, true, "offline")) {
    Serial.println("MQTT connected");
    mqtt.publish(STATUS_TOPIC, "online", true);
  } else {
    Serial.println("MQTT connection failed");
  }
}

void setup() {
  Serial.begin(115200);

  dht.begin();

  connectWiFi();

  mqtt.setServer(MQTT_HOST, MQTT_PORT);
  mqtt.setBufferSize(256);

  configTime(0, 0, "pool.ntp.org");
}

void loop() {

  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  connectMQTT();
  mqtt.loop();

  if (mqtt.connected() &&
      millis() - lastPublish >= 15000) {

    lastPublish = millis();

    float temperature = dht.readTemperature();
    float humidity = dht.readHumidity();

    if (isnan(temperature) || isnan(humidity)) {
      Serial.println("Sensor reading failed");
      return;
    }

    char payload[160];

    snprintf(payload, sizeof(payload),
      "{\"device\":\"%s\",\"temperature_c\":%.2f,"
      "\"humidity_pct\":%.2f,\"timestamp\":%ld}",
      DEVICE_ID,
      temperature,
      humidity,
      (long)time(nullptr));

    mqtt.publish(TOPIC, payload);

    Serial.println("Data published:");
    Serial.println(payload);
  }

  delay(10);
}
