/*
 * Lab 7 - Bai 2: Hien thi du lieu thoi gian thuc (Gauge & Value Display)
 * Cam bien: DHT22 (GPIO 15) -> V0 (Nhiet do °C), V1 (Do am %)
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <ArduinoJson.h>

const char* WIFI_SSID   = "Wokwi-GUEST";
const char* WIFI_PASS   = "";
const char* MQTT_BROKER = "broker.emqx.io";
const int   MQTT_PORT   = 1883;
const char* BASE_TOPIC  = "iot_lab7/smart_env/esp32_01";
const char* DEVICE_ID   = "esp32_01";
const char* AUTH_TOKEN  = "LAB7_SMART_ENV_TOKEN_2026";

#define DHT_PIN  15
#define DHT_TYPE DHT22

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient mqtt(espClient);
unsigned long lastPublish = 0;

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\n[WiFi] Da ket noi: " + WiFi.localIP().toString());
}

void connectMQTT() {
  while (!mqtt.connected()) {
    String cid = "wokwi-bai2-" + String(random(0xffff), HEX);
    if (mqtt.connect(cid.c_str())) {
      Serial.println("[MQTT] Da ket noi broker.emqx.io");
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  connectWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  connectMQTT();
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  if (millis() - lastPublish >= 2000) {
    lastPublish = millis();
    float temp = dht.readTemperature();
    float hum  = dht.readHumidity();
    if (isnan(temp) || isnan(hum)) return;

    StaticJsonDocument<256> doc;
    doc["device_id"]  = DEVICE_ID;
    doc["auth_token"] = AUTH_TOKEN;
    doc["v0"] = round(temp * 10.0) / 10.0;
    doc["v1"] = round(hum * 10.0) / 10.0;

    char payload[256];
    serializeJson(doc, payload);
    mqtt.publish((String(BASE_TOPIC) + "/telemetry").c_str(), payload);
    mqtt.publish((String(BASE_TOPIC) + "/v0").c_str(), String(temp, 1).c_str());
    mqtt.publish((String(BASE_TOPIC) + "/v1").c_str(), String(hum, 1).c_str());
    Serial.println("[Bai 2 TX] " + String(payload));
  }
}
