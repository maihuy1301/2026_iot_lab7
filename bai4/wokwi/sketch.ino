/*
 * Lab 7 - Bai 4: Dieu khien thiet bi hai chieu (Switch V3 & Slider V4)
 * Phan cung:
 *   - LED 1 (GPIO 2): Bat/tat tu xa qua Virtual Pin V3
 *   - LED 2 (GPIO 4): Chinh do sang PWM 0-100% qua Virtual Pin V4
 */

#include <WiFi.h>
#include <PubSubClient.h>

const char* WIFI_SSID   = "Wokwi-GUEST";
const char* WIFI_PASS   = "";
const char* MQTT_BROKER = "broker.emqx.io";
const int   MQTT_PORT   = 1883;
const char* BASE_TOPIC  = "iot_lab7/smart_env/esp32_01";

#define LED1_PIN 2
#define LED2_PIN 4

WiFiClient espClient;
PubSubClient mqtt(espClient);

int led1State = 0;
int led2Pwm   = 0;

void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  msg.trim();

  String t = String(topic);
  Serial.println("[RX] " + t + " => " + msg);

  if (t == String(BASE_TOPIC) + "/v3/set") {
    led1State = (msg == "1" || msg == "true" || msg == "ON") ? 1 : 0;
    digitalWrite(LED1_PIN, led1State ? HIGH : LOW);
    mqtt.publish((String(BASE_TOPIC) + "/v3/state").c_str(), String(led1State).c_str(), true);
    Serial.println("[LED1] Trang thai: " + String(led1State ? "ON" : "OFF"));
  } else if (t == String(BASE_TOPIC) + "/v4/set") {
    led2Pwm = constrain(msg.toInt(), 0, 100);
    int duty = map(led2Pwm, 0, 100, 0, 255);
    analogWrite(LED2_PIN, duty);
    mqtt.publish((String(BASE_TOPIC) + "/v4/state").c_str(), String(led2Pwm).c_str(), true);
    Serial.println("[LED2 PWM] Do sang: " + String(led2Pwm) + "% (duty=" + String(duty) + ")");
  }
}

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
    String cid = "wokwi-bai4-" + String(random(0xffff), HEX);
    if (mqtt.connect(cid.c_str())) {
      Serial.println("[MQTT] Connected & Subscribed to V3/V4!");
      mqtt.subscribe((String(BASE_TOPIC) + "/v3/set").c_str());
      mqtt.subscribe((String(BASE_TOPIC) + "/v4/set").c_str());
      mqtt.publish((String(BASE_TOPIC) + "/v3/state").c_str(), String(led1State).c_str());
      mqtt.publish((String(BASE_TOPIC) + "/v4/state").c_str(), String(led2Pwm).c_str());
    } else {
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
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
}
