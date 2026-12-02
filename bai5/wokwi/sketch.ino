/*
 * Lab 7 - Bai 5: Smart Environment hoan chinh dong bo Web & Mobile
 * Cam bien: DHT22 (GPIO 15 -> V0, V1) + LDR (GPIO 34 -> V2)
 * Dieu khien: LED 1 (GPIO 2 -> V3) + LED 2 PWM (GPIO 4 -> V4)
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
#define LDR_PIN  34
#define LED1_PIN 2
#define LED2_PIN 4

DHT dht(DHT_PIN, DHT_TYPE);
WiFiClient espClient;
PubSubClient mqtt(espClient);

int led1State = 0;
int led2Pwm   = 0;
unsigned long lastPublish = 0;

void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();
  String t = String(topic);

  if (t == String(BASE_TOPIC) + "/v3/set") {
    led1State = (msg == "1" || msg == "true") ? 1 : 0;
    digitalWrite(LED1_PIN, led1State ? HIGH : LOW);
    mqtt.publish((String(BASE_TOPIC) + "/v3/state").c_str(), String(led1State).c_str());
  } else if (t == String(BASE_TOPIC) + "/v4/set") {
    led2Pwm = constrain(msg.toInt(), 0, 100);
    analogWrite(LED2_PIN, map(led2Pwm, 0, 100, 0, 255));
    mqtt.publish((String(BASE_TOPIC) + "/v4/state").c_str(), String(led2Pwm).c_str());
  }
}

void connectWiFi() {
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) delay(300);
  Serial.println("[WiFi] Connected: " + WiFi.localIP().toString());
}

void connectMQTT() {
  while (!mqtt.connected()) {
    String cid = "wokwi-bai5-" + String(random(0xffff), HEX);
    if (mqtt.connect(cid.c_str())) {
      mqtt.subscribe((String(BASE_TOPIC) + "/v3/set").c_str());
      mqtt.subscribe((String(BASE_TOPIC) + "/v4/set").c_str());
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
  pinMode(LED1_PIN, OUTPUT);
  pinMode(LED2_PIN, OUTPUT);
  digitalWrite(LED1_PIN, LOW);
  analogWrite(LED2_PIN, 0);

  connectWiFi();
  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(onMqttMessage);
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
    int lightPct = constrain(map(4095 - analogRead(LDR_PIN), 0, 4095, 0, 100), 0, 100);

    StaticJsonDocument<256> doc;
    doc["device_id"]  = DEVICE_ID;
    doc["auth_token"] = AUTH_TOKEN;
    doc["v0"] = round(temp * 10.0) / 10.0;
    doc["v1"] = round(hum * 10.0) / 10.0;
    doc["v2"] = lightPct;
    doc["v3"] = led1State;
    doc["v4"] = led2Pwm;
    doc["v5"] = "Online (" + String(millis() / 1000) + "s)";

    char payload[256];
    serializeJson(doc, payload);
    mqtt.publish((String(BASE_TOPIC) + "/telemetry").c_str(), payload);
    Serial.println("[Bai 5 TX] " + String(payload));
  }
}
