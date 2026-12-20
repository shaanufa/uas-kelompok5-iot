#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>
#include "secrets.h"

// Pin Mapping (sesuai hardware/wiring/PIN_MAPPING.md)
const int PIN_LED_GREEN = 25;
const int PIN_LED_RED   = 26;
const int PIN_BUZZER    = 27;

const unsigned long STALE_DATA_TIMEOUT_MS = 10000;
const unsigned long TELEGRAM_COOLDOWN_MS  = 15000;

WiFiClient espClient;
PubSubClient mqttClient(espClient);

String currentStatus = "AMAN";
String lastNotifiedStatus = "AMAN";
float lastDistanceCm = -1.0;
unsigned long lastMsgMs = 0;
unsigned long lastMqttReconnectMs = 0;
unsigned long lastTelegramMs = 0;
unsigned long lastBlinkMs = 0;
bool blinkState = false;

void sendTelegramAlert(const String& status, float distanceCm) {
  if (WiFi.status() != WL_CONNECTED) return;
  if (millis() - lastTelegramMs < TELEGRAM_COOLDOWN_MS) return;

  WiFiClientSecure secureClient;
  secureClient.setInsecure(); // Catatan: tanpa verifikasi sertifikat CA untuk prototipe

  HTTPClient http;
  String url = String("https://api.telegram.org/bot") + TELEGRAM_BOT_TOKEN + "/sendMessage";
  http.begin(secureClient, url);
  http.addHeader("Content-Type", "application/json");

  String text = "[PERINGATAN DINI] Status: " + status +
                " | Jarak objek terukur: " + String(distanceCm, 1) + " cm.";

  StaticJsonDocument<256> doc;
  doc["chat_id"] = TELEGRAM_CHAT_ID;
  doc["text"] = text;

  String body;
  serializeJson(doc, body);
  int code = http.POST(body);
  Serial.printf("Telegram HTTP %d\n", code);
  http.end();

  lastTelegramMs = millis();
}

void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  StaticJsonDocument<256> doc;
  DeserializationError err = deserializeJson(doc, payload, length);
  if (err) {
    Serial.println("Payload JSON tidak valid.");
    return;
  }

  const char* status = doc["status"] | "INVALID";
  float distance = doc["distance_cm"] | -1.0f;

  if (strcmp(status, "INVALID") == 0) {
    Serial.println("Data sensor INVALID, indikator dipertahankan aman.");
    return;
  }

  currentStatus = String(status);
  lastDistanceCm = distance;
  lastMsgMs = millis();

  if ((currentStatus == "WASPADA" || currentStatus == "BAHAYA") &&
      currentStatus != lastNotifiedStatus) {
    sendTelegramAlert(currentStatus, lastDistanceCm);
    lastNotifiedStatus = currentStatus;
  } else if (currentStatus == "AMAN") {
    lastNotifiedStatus = "AMAN";
  }
}

void updateIndicators() {
  if (millis() - lastMsgMs > STALE_DATA_TIMEOUT_MS) {
    digitalWrite(PIN_LED_GREEN, LOW);
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_BUZZER, LOW);
    return;
  }

  if (currentStatus == "AMAN") {
    digitalWrite(PIN_LED_GREEN, HIGH);
    digitalWrite(PIN_LED_RED, LOW);
    digitalWrite(PIN_BUZZER, LOW);
  } else if (currentStatus == "WASPADA") {
    digitalWrite(PIN_LED_GREEN, LOW);
    if (millis() - lastBlinkMs >= 600) {
      lastBlinkMs = millis();
      blinkState = !blinkState;
      digitalWrite(PIN_LED_RED, blinkState);
      digitalWrite(PIN_BUZZER, blinkState);
    }
  } else if (currentStatus == "BAHAYA") {
    digitalWrite(PIN_LED_GREEN, LOW);
    if (millis() - lastBlinkMs >= 200) {
      lastBlinkMs = millis();
      blinkState = !blinkState;
      digitalWrite(PIN_LED_RED, blinkState);
      digitalWrite(PIN_BUZZER, blinkState);
    }
  }
}

void setupWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.persistent(false);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
}

void reconnectMQTT() {
  if (mqttClient.connected() || WiFi.status() != WL_CONNECTED) return;
  if (millis() - lastMqttReconnectMs < 5000) return;
  lastMqttReconnectMs = millis();

  bool ok = strlen(MQTT_USER) > 0
    ? mqttClient.connect(DEVICE_ID, MQTT_USER, MQTT_PASS)
    : mqttClient.connect(DEVICE_ID);
  if (ok) {
    mqttClient.subscribe(MQTT_TOPIC);
    Serial.println("MQTT Terhubung & Subscribe berhasil.");
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED_GREEN, OUTPUT);
  pinMode(PIN_LED_RED, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);

  setupWiFi();
  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(onMqttMessage);
}

void loop() {
  reconnectMQTT();
  mqttClient.loop();
  updateIndicators();
}
