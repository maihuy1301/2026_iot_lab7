/*
 * Lab 7 - Bai 1: Khao sat nen tang No-code IoT (Node-RED) & Template thiet bi
 * Template: Smart Environment (TMPL_SMART_ENV_01)
 * Data Streams (Virtual Pins):
 *   V0: Nhiet do (°C) - DHT22 (GPIO 15)
 *   V1: Do am (%)     - DHT22 (GPIO 15)
 *   V3: Trang thai den LED 1 (GPIO 2)
 *   V5: Trang thai ket noi (Online)
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

// ===== Cau hinh Wi-Fi Wokwi =====
const char* WIFI_SSID = "Wokwi-GUEST";
const char* WIFI_PASS = "";

// ===== Thong tin Template & Xac thuc (Bai 1) =====
const char* TEMPLATE_NAME = "Smart Environment";
const char* DEVICE_ID     = "esp32_01";
const char* AUTH_TOKEN    = "LAB7_SMART_ENV_TOKEN_2026";

// ===== MQTT Broker =====
const char* MQTT_BROKER = "broker.emqx.io";
const int   MQTT_PORT   = 1883;
const char* BASE_TOPIC  = "iot_lab7/smart_env/esp32_01";

// ===== Chan phan cung =====
#define DHT_PIN  15
#define DHT_TYPE DHT22
#define LED1_PIN 2

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient mqtt(espClient);

int led1State = 0;
unsigned long lastPublish = 0;
const unsigned long PUBLISH_INTERVAL = 2000;

void connectWiFi() {
  Serial.print("[WiFi] Dang ket noi Wokwi-GUEST");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\n[WiFi] Da ket noi! IP: " + WiFi.localIP().toString());
}

void connectMQTT() {
  while (!mqtt.connected()) {
    String clientId = String("wokwi-") + DEVICE_ID + "-" + String(random(0xffff), HEX);
    Serial.print("[MQTT] Dang ket noi " + String(MQTT_BROKER) + " ... ");
    if (mqtt.connect(clientId.c_str())) {
      Serial.println("THANH CONG!");
      String topicStatus = String(BASE_TOPIC) + "/v5";
      mqtt.publish(topicStatus.c_str(), "Online");
    } else {
      Serial.print("LOI rc=");
      Serial.println(mqtt.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED1_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  dht.begin();

  Serial.println("=========================================");
  Serial.println("Template  : " + String(TEMPLATE_NAME));
  Serial.println("Device ID : " + String(DEVICE_ID));
  Serial.println("Auth Token: " + String(AUTH_TOKEN));
  Serial.println("=========================================");

  connectWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  connectMQTT();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  if (millis() - lastPublish >= PUBLISH_INTERVAL) {
    lastPublish = millis();
    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();

    if (isnan(temp) || isnan(hum)) {
      Serial.println("[DHT22] Loi doc cam bien!");
      return;
    }

    // Goi tin JSON chuan Template kem Device ID & Auth Token
    StaticJsonDocument<256> doc;
    doc["template"]   = TEMPLATE_NAME;
    doc["device_id"]  = DEVICE_ID;
    doc["auth_token"] = AUTH_TOKEN;
    doc["v0"]         = round(temp * 10.0) / 10.0;
    doc["v1"]         = round(hum * 10.0) / 10.0;
    doc["v3"]         = led1State;
    doc["v5"]         = "Online";

    char payload[256];
    serializeJson(doc, payload);

    String topicTelemetry = String(BASE_TOPIC) + "/telemetry";
    mqtt.publish(topicTelemetry.c_str(), payload);
    mqtt.publish((String(BASE_TOPIC) + "/v0").c_str(), String(temp, 1).c_str());
    mqtt.publish((String(BASE_TOPIC) + "/v1").c_str(), String(hum, 1).c_str());
    mqtt.publish((String(BASE_TOPIC) + "/v3/state").c_str(), String(led1State).c_str());

    Serial.println("[TX] " + String(payload));
  }
}
