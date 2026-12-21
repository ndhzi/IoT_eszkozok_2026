#include <WiFi.h>
#include <PubSubClient.h>


const char* WIFI_SSID = "Wokwi-GUEST";  
const char* WIFI_PASS = "";

const char* MQTT_SERVER = "broker.hivemq.com";
const int   MQTT_PORT   = 1883;



const char* TOPIC_FILL   = "ndhzi/smartbin/fill";
const char* TOPIC_STATUS = "ndhzi/smartbin/status";

const float BIN_DEPTH_CM   = 100.0;  //Kuka melysege, ha a "distance" ennyi akkor a kuka ures
const float FULL_THRESHOLD = 80.0;   // % ahol a kuka telinek szamit
const unsigned long INTERVAL_MS = 300;  // meresek gyakorisaga

// ---------- Pins ----------
const int TRIG_PIN = 5;
const int ECHO_PIN = 18;
const int LED_PIN  = 4;

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

//Tavolsag merese cm-ben, ha nem erkezik visszhang -1
float readDistanceCm() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 30000);  // 30 ms timeout
  if (duration == 0) return -1;
  return duration * 0.0343 / 2.0;  //Szamitas, a hangsebesseggel
}

void connectWiFi() {
  Serial.print("Connecting to Wi-Fi");
  WiFi.begin(WIFI_SSID, WIFI_PASS, 6);
  while (WiFi.status() != WL_CONNECTED) {
    delay(250);
    Serial.print(".");
  }
  Serial.println(" connected!");
}

void connectMQTT() {
  while (!mqtt.connected()) {
    Serial.print("Connecting to MQTT...");
    String clientId = "smartbin-" + String(random(0xffff), HEX);
    if (mqtt.connect(clientId.c_str())) {
      Serial.println(" connected!");
    } else {
      Serial.print(" failed, rc=");
      Serial.print(mqtt.state());
      Serial.println(" - retrying in 2 s");
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);

  connectWiFi();
  mqtt.setServer(MQTT_SERVER, MQTT_PORT);
}

void loop() {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (!mqtt.connected()) connectMQTT();
  mqtt.loop();

  static unsigned long lastRead = 0;
  if (millis() - lastRead < INTERVAL_MS) return;
  lastRead = millis();

  float distance = readDistanceCm();
  if (distance < 0) {
    Serial.println("No echo from sensor");
    return;
  }

  //Tavolsag atszamitasa %-ba
  float fill = (BIN_DEPTH_CM - distance) / BIN_DEPTH_CM * 100.0;
  fill = constrain(fill, 0.0, 100.0);

  bool isFull = fill >= FULL_THRESHOLD;
  digitalWrite(LED_PIN, isFull ? HIGH : LOW);

  char fillText[8];
  snprintf(fillText, sizeof(fillText), "%.0f", fill);

  mqtt.publish(TOPIC_FILL, fillText);
  mqtt.publish(TOPIC_STATUS, isFull ? "FULL - needs emptying" : "OK", true);

  Serial.print("Distance: ");
  Serial.print(distance, 1);
  Serial.print(" cm | Fill: ");
  Serial.print(fillText);
  Serial.print("% | ");
  Serial.println(isFull ? "FULL - needs emptying" : "OK");
}