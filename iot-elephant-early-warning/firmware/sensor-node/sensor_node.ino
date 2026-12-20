#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

// Pin Mapping (sesuai hardware/wiring/PIN_MAPPING.md)
const int PIN_TRIG = 5;
const int PIN_ECHO = 18;

// Konstanta Pengukuran HC-SR04
const unsigned long ECHO_TIMEOUT_US = 30000; // ~500 cm max
const float MIN_VALID_CM = 2.0;
const float MAX_VALID_CM = 400.0;
const unsigned long PUBLISH_INTERVAL_MS = 1000;

WiFiClient espClient;
PubSubClient mqttClient(espClient);

unsigned long lastPublishMs = 0;
unsigned long lastMqttReconnectMs = 0;

void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menghubungkan ke Wi-Fi");
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? "\nWi-Fi Terhubung!" : "\nWi-Fi Timeout, lanjut mode auto-reconnect.");
}

void reconnectMQTT() {
  if (mqttClient.connected() || WiFi.status() != WL_CONNECTED) return;
  if (millis() - lastMqttReconnectMs < 5000) return;
  lastMqttReconnectMs = millis();

  Serial.print("Menghubungkan ke MQTT...");
  bool ok = strlen(MQTT_USER) > 0
    ? mqttClient.connect(DEVICE_ID, MQTT_USER, MQTT_PASS)
    : mqttClient.connect(DEVICE_ID);

  Serial.println(ok ? "Terhubung!" : "Gagal, coba lagi 5 detik.");
}

float readDistanceCm() {
  digitalWrite(PIN_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(PIN_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(PIN_TRIG, LOW);

  unsigned long duration = pulseIn(PIN_ECHO, HIGH, ECHO_TIMEOUT_US);
  if (duration == 0) return -1.0; // Timeout

  float distance = (duration * 0.0343f) / 2.0f;
  if (distance < MIN_VALID_CM || distance > MAX_VALID_CM) return -1.0;
  return distance;
}

const char* classifyStatus(float distanceCm) {
  if (distanceCm < 0) return "INVALID";
  if (distanceCm > 200.0f) return "AMAN";
  if (distanceCm > 100.0f) return "WASPADA";
  return "BAHAYA";
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_TRIG, OUTPUT);
  pinMode(PIN_ECHO, INPUT);
  digitalWrite(PIN_TRIG, LOW);

  setupWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
}

void loop() {
  reconnectMQTT();
  mqttClient.loop();

  if (millis() - lastPublishMs >= PUBLISH_INTERVAL_MS) {
    lastPublishMs = millis();

    float distanceCm = readDistanceCm();
    const char* status = classifyStatus(distanceCm);

    StaticJsonDocument<192> doc;
    doc["device_id"] = DEVICE_ID;
    doc["distance_cm"] = roundf(distanceCm * 10.0f) / 10.0f;
    doc["status"] = status;
    doc["uptime_ms"] = millis();

    char payload[192];
    serializeJson(doc, payload);
    Serial.println(payload);

    if (mqttClient.connected()) {
      mqttClient.publish(MQTT_TOPIC, payload, false);
    }
  }
}
