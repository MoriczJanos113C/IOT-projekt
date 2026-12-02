#include <WiFi.h>
#include <PubSubClient.h>
#include "DHTesp.h"

// --- Beállítások ---
const char* ssid = "Wokwi-GUEST";      // Wokwi beépített virtuális WiFi-je
const char* password = "";
const char* mqtt_server = "broker.hivemq.com";

const char* TOPIC_TEMP = "morjanmil/iot/homerseklet";
const char* TOPIC_HUM  = "morjanmil/iot/paratartalom";
const char* TOPIC_LED  = "morjanmil/iot/led";

#define DHT_PIN 15
#define LED_PIN 2

DHTesp dht;
WiFiClient espClient;
PubSubClient client(espClient);
unsigned long lastMsg = 0;

void setup_wifi() {
  Serial.print("WiFi csatlakozas");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi kapcsolodva!");
}

// Ez fut le, ha MQTT üzenet érkezik
void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (unsigned int i = 0; i < length; i++) msg += (char)payload[i];
  Serial.println("Uzenet erkezett: " + msg);

  if (msg == "ON")  digitalWrite(LED_PIN, HIGH);
  if (msg == "OFF") digitalWrite(LED_PIN, LOW);
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("MQTT csatlakozas...");
    String clientId = "esp32-" + String(random(0xffff), HEX);
    if (client.connect(clientId.c_str())) {
      Serial.println("kapcsolodva!");
      client.subscribe(TOPIC_LED);
    } else {
      Serial.print("hiba, rc=");
      Serial.println(client.state());
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  dht.setup(DHT_PIN, DHTesp::DHT22);
  setup_wifi();
  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastMsg > 5000) {
    lastMsg = now;
    TempAndHumidity data = dht.getTempAndHumidity();

    String t = String(data.temperature, 1);
    String h = String(data.humidity, 1);

    client.publish(TOPIC_TEMP, t.c_str());
    client.publish(TOPIC_HUM, h.c_str());
    Serial.println("Homerseklet: " + t + " C, Paratartalom: " + h + " %");
  }
}