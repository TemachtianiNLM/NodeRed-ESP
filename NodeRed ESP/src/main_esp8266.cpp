#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>

// 📶 WiFi
const char* ssid = "kalli";
const char* password = "manchoas";

// 🌐 EMQX Cloud (solo TLS)
const char* mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;
const char* mqtt_user = "ROOT";
const char* mqtt_pass = "r00t";

// 🌡️ DHT11
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// 🔐 MQTT con TLS
WiFiClientSecure espClient;
PubSubClient client(espClient);

void setup_wifi() {
  Serial.println("Conectando a WiFi...");
  WiFi.begin(ssid, password);
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(500);
    Serial.print(".");
    intentos++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✅ WiFi conectado");
    Serial.print("IP local: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n❌ Error al conectar WiFi");
  }
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando a MQTT...");
    String clientId = String(CLIENT_ID);
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("✅ Conectado a EMQX");
    } else {
      Serial.print("❌ Error MQTT: ");
      Serial.print(client.state());
      Serial.println(" → Reintentando en 5s");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);  // ✅ Velocidad estándar
  dht.begin();
  setup_wifi();

  // ⚠️ Aceptar certificado sin validación (solo para pruebas)
  espClient.setInsecure();

  client.setServer(mqtt_server, mqtt_port);
}

void loop() {
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h) && !isnan(t)) {
    String topicTemp = String(TOPIC_PREFIX) + "/temperatura";
    String topicHum  = String(TOPIC_PREFIX) + "/humedad";

    client.publish(topicTemp.c_str(), String(t).c_str(), true);
    client.publish(topicHum.c_str(), String(h).c_str(), true);

    Serial.print("🌡️ Temp: ");
    Serial.print(t);
    Serial.print(" °C | 💧 Hum: ");
    Serial.print(h);
    Serial.println(" %");
  } else {
    Serial.println("⚠️ Error al leer el sensor DHT11");
  }

  delay(10000);  // Espera 10 segundos
}