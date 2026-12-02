/*
 * Lab 7 - Bai 3: Bieu do theo doi bien dong du lieu (History Chart)
 * Cam bien:
 *   - DHT22 (GPIO 15) -> V1 (Do am %)
 *   - LDR Photoresistor (AO -> GPIO 34 / ADC1) -> V2 (Anh sang 0-100%)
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

#define DHT_PIN  15
#define DHT_TYPE DHT22
#define LDR_PIN  34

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
  Serial.println("\n[WiFi] Connected!");
}

void connectMQTT() {
  while (!mqtt.connected()) {
    String cid = "wokwi-bai3-" + String(random(0xffff), HEX);
    if (mqtt.connect(cid.c_str())) {
      Serial.println("[MQTT] Connected!");
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  dht.begin();
  pinMode(LDR_PIN, INPUT);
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
    float hum = dht.readHumidity();
    if (isnan(hum)) return;

    // Tren Wokwi LDR: anh sang cang manh -> gia tri ADC cang nho
    int adcVal = analogRead(LDR_PIN);
    int lightPct = map(4095 - adcVal, 0, 4095, 0, 100);
    lightPct = constrain(lightPct, 0, 100);

    StaticJsonDocument<256> doc;
    doc["v1"] = round(hum * 10.0) / 10.0;
    doc["v2"] = lightPct;

    char payload[256];
    serializeJson(doc, payload);
    mqtt.publish((String(BASE_TOPIC) + "/telemetry").c_str(), payload);
    mqtt.publish((String(BASE_TOPIC) + "/v1").c_str(), String(hum, 1).c_str());
    mqtt.publish((String(BASE_TOPIC) + "/v2").c_str(), String(lightPct).c_str());
    Serial.println("[Bai 3 TX] " + String(payload));
  }
}
