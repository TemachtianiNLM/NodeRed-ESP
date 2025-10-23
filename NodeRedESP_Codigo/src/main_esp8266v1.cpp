#include <Arduino.h>  // Librría necesaria para compilar programas de Arduino en PlatforIO
#include "defines.h"  // Libreía para defnir los macros para la impresión informacion en consola en modo DEBUG
#include <ESP8266WiFi.h>  // Necesaria para la conexión WiFI  de la ESP8266
#include <WiFiClientSecure.h> // Para la autenticación de las conexiones con el servidor MQTT
#include <PubSubClient.h> // Para publicar y recibir mensajes usando el protocolo MQTT
#include <DHT.h>  // Libreía para el sensor DHT11/DHT22

// WiFi
const char* ssid = "NEMACHTILOYAN";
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
  DEBUGLN("...");
  DEBUG("Conectando a WiFi...");
  WiFi.begin(ssid, password);
  int intentos = 0;
  while (WiFi.status() != WL_CONNECTED && intentos < 20) {
    delay(500);
    DEBUG(".");
    intentos++;
  }
  if (WiFi.status() == WL_CONNECTED) {
    DEBUG("\n✅ WiFi conectado");
    DEBUG("IP local: ");
    DEBUGLN(WiFi.localIP());
  } else {
    DEBUG("\n❌ Error al conectar WiFi");
  }
}

void reconnect() {
  while (!client.connected()) {
    DEBUG("Conectando a MQTT...");
    String clientId = String(CLIENT_ID);
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      DEBUGLN("✅ Conectado a EMQX");
    } else {
      DEBUG("❌ Error MQTT: ");
      DEBUG(client.state());
      DEBUGLN(" → Reintentando en 5s");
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

    DEBUG("🌡️ Temp: ");
    DEBUG(t);
    DEBUG(" °C | 💧 Hum: ");
    DEBUG(h);
    DEBUGLN(" %");
  } else {
    DEBUGLN("⚠️ Error al leer el sensor DHT11");
  }

  delay(5000);  // Espera 5 segundos
}