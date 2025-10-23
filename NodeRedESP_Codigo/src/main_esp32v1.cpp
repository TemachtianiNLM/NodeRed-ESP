#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>

// 🟢 Pines
#define DHTPIN 23
#define DHTTYPE DHT11
#define RELE1 14
#define RELE2 33

DHT dht(DHTPIN, DHTTYPE);

unsigned long lastPublish = 0;
const unsigned long publishInterval = 5000;

// 🟢 WiFi
const char* ssid = "NEMACHTILOYAN";
const char* password = "manchoas";

// 🟢 MQTT
const char* mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;
const char* mqtt_user = "ROOT";
const char* mqtt_pass = "r00t";

WiFiClientSecure espClient;
PubSubClient client(espClient);

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (int i = 0; i < length; i++) msg += (char)payload[i];

  Serial.print("[MQTT] Mensaje recibido en ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(msg);

  if (String(topic) == String(TOPIC_PREFIX) + "/rele") {
    if(msg== "RELAY1_ON"){
      digitalWrite(RELE1, HIGH);
      Serial.println("[RELE1] Estado cambiado a ON");
    }
    if(msg== "RELAY1_OFF"){
      digitalWrite(RELE1, LOW);
      Serial.println("[RELE1] Estado cambiado a OFF");
    }
    if(msg== "RELAY2_ON"){
      digitalWrite(RELE2, HIGH);
      Serial.println("[RELE2] Estado cambiado a ON");
    }
    if(msg== "RELAY2_OFF"){
      digitalWrite(RELE2, LOW);
      Serial.println("[RELE2] Estado cambiado a OFF");
    }    
  }
}

void setup_wifi() {
  Serial.print("[WiFi] Conectando a ");
  Serial.println(ssid);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\n[WiFi] Conectado. IP: " + WiFi.localIP().toString());
}

void reconnect() {
  while (!client.connected()) {
    Serial.print("Conectando a MQTT...");
    String clientId = String(CLIENT_ID);
    Serial.print("[MQTT] Intentando conectar como ");
    Serial.println(clientId);

    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("[MQTT] Conectado exitosamente");
      client.subscribe((String(TOPIC_PREFIX) + "/rele").c_str());
      //client.subscribe((String(TOPIC_PREFIX) + "/control/rele2").c_str());
      Serial.println("[MQTT] Suscrito a tópicos de control");
    } else {
      Serial.print("[MQTT] Falló, rc=");
      Serial.print(client.state());
      Serial.println(" Reintentando en 5 segundos...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("[Sistema] Iniciando ESP32...");

  pinMode(RELE1, OUTPUT);
  pinMode(RELE2, OUTPUT);
  digitalWrite(RELE1, LOW);
  digitalWrite(RELE2, LOW);

  dht.begin();
  setup_wifi();

  espClient.setInsecure(); // TLS sin verificación de certificado
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);

  Serial.println("[Sistema] Configuración completa");
}

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  unsigned long now = millis();
  if (now - lastPublish > publishInterval) {
    lastPublish = now;

    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {
      String topicTemp = String(TOPIC_PREFIX) + "/temperatura";
      String topicHum  = String(TOPIC_PREFIX) + "/humedad";

      client.publish(topicTemp.c_str(), String(t).c_str(), true);
      client.publish(topicHum.c_str(), String(h).c_str(), true);

      Serial.print("[Sensor] Temperatura: ");
      Serial.print(t);
      Serial.print(" °C | Humedad: ");
      Serial.print(h);
      Serial.println(" %");
    } else {
    Serial.println("[Sensor] Error al leer DHT11");
    }
  }
}
