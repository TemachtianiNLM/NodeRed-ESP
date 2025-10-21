#include <Arduino.h>
#include "defines.h"
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>

// WiFi
const char* ssid = "kalli";
const char* password = "manchoas";

// MQTT Broker settings
const int mqtt_port = 8883;  // MQTT port (TLS)
const char *mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";  // EMQX broker endpoint
const char *mqtt_user = "ROOT";  // MQTT username for authentication
const char *mqtt_pass = "r00t";  // MQTT password for authentication

// NTP Server settings
const char *ntp_server = "pool.ntp.org";     // Default NTP server
const long gmt_offset_sec = -6 * 3600;       // GMT-6 para México
const int daylight_offset_sec = 0;           // No daylight saving

// WiFi and MQTT client initialization
WiFiClientSecure espClient;
PubSubClient mqtt_client(espClient);

// SSL certificate for MQTT broker
// DigiCert Global Root G2 certificate
static const char ca_cert[] = R"EOF(
-----BEGIN CERTIFICATE-----
MIIDjjCCAnagAwIBAgIQAzrx5qcRqaC7KGSxHQn65TANBgkqhkiG9w0BAQsFADBh
MQswCQYDVQQGEwJVUzEVMBMGA1UEChMMRGlnaUNlcnQgSW5jMRkwFwYDVQQLExB3
d3cuZGlnaWNlcnQuY29tMSAwHgYDVQQDExdEaWdpQ2VydCBHbG9iYWwgUm9vdCBH
MjAeFw0xMzA4MDExMjAwMDBaFw0zODAxMTUxMjAwMDBaMGExCzAJBgNVBAYTAlVT
MRUwEwYDVQQKEwxEaWdpQ2VydCBJbmMxGTAXBgNVBAsTEHd3dy5kaWdpY2VydC5j
b20xIDAeBgNVBAMTF0RpZ2lDZXJ0IEdsb2JhbCBSb290IEcyMIIBIjANBgkqhkiG
9w0BAQEFAAOCAQ8AMIIBCgKCAQEAuzfNNNx7a8myaJCtSnX/RrohCgiN9RlUyfuI
2/Ou8jqJkTx65qsGGmvPrC3oXgkkRLpimn7Wo6h+4FR1IAWsULecYxpsMNzaHxmx
1x7e/dfgy5SDN67sH0NO3Xss0r0upS/kqbitOtSZpLYl6ZtrAGCSYP9PIUkY92eQ
q2EGnI/yuum06ZIya7XzV+hdG82MHauVBJVJ8zUtluNJbd134/tJS7SsVQepj5Wz
tCO7TG1F8PapspUwtP1MVYwnSlcUfIKdzXOS0xZKBgyMUNGPHgm+F6HmIcr9g+UQ
vIOlCsRnKPZzFBQ9RnbDhxSJITRNrw9FDKZJobq7nMWxM4MphQIDAQABo0IwQDAP
BgNVHRMBAf8EBTADAQH/MA4GA1UdDwEB/wQEAwIBhjAdBgNVHQ4EFgQUTiJUIBiV
5uNu5g/6+rkS7QYXjzkwDQYJKoZIhvcNAQELBQADggEBAGBnKJRvDkhj6zHd6mcY
1Yl9PMWLSn/pvtsrF9+wX3N3KjITOYFnQoQj8kVnNeyIv/iPsGEMNKSuIEyExtv4
NeF22d+mQrvHRAiGfzZ0JFrabA0UWTW98kndth/Jsw1HKj2ZL7tcu7XUIOGZX1NG
Fdtom/DzMNU+MeKNhJ7jitralj41E6Vf8PlwUHBHQRFXGU7Aj64GxJUTFy8bJZ91
8rGOmaFvE7FBcf6IKshPECBV1/MUReXgRPTqh5Uykw7+U0b6LJ3/iyK5S9kJRaTe
pLiaWN0bfVKfjllDiIGknibVb63dDcY3fe0Dkhvld1927jyNxF1WW6LZZm6zNTfl
MrY=
-----END CERTIFICATE-----
)EOF";

// Pines
#define DHTPIN 23
#define DHTTYPE DHT11
#define RELE1 32
#define RELE2 33
#define RELE3 14

DHT dht(DHTPIN, DHTTYPE);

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
    DEBUG("\n WiFi conectado");
    DEBUG("IP local: ");
    DEBUGLN(WiFi.localIP());
  } else {
    DEBUG("\n Error al conectar WiFi");
    ESP.restart(); // Reiniciar si no puede conectar
  }
}

void syncTime() {
  configTime(gmt_offset_sec, daylight_offset_sec, ntp_server);
  DEBUG("Waiting for NTP time sync: ");
  
  int timeout = 0;
  while (time(nullptr) < 1000000000 && timeout < 30) { // Esperar tiempo válido
    delay(1000);
    DEBUG(".");
    timeout++;
  }
  
  if (timeout >= 30) {
    DEBUGLN("Failed to sync time");
    return;
  }
  
  DEBUGLN("Time synchronized");
  struct tm timeinfo;
  if (getLocalTime(&timeinfo)) {
    DEBUG("Current time: ");
    DEBUGLN(asctime(&timeinfo));
  } else {
    DEBUGLN("Failed to obtain local time");
  }
}

void setupTLS() {
  // Configurar el certificado raíz
  espClient.setCACert(ca_cert);
  
  // Opcional: aumentar timeout para conexiones TLS
  espClient.setTimeout(10000);
}

void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (int i = 0; i < length; i++) msg += (char)payload[i];

  Serial.print("[MQTT] Mensaje recibido en ");
  Serial.print(topic);
  Serial.print(": ");
  Serial.println(msg);

  if (String(topic) == String(TOPIC_PREFIX) + "/control/rele1") {
    digitalWrite(RELE1, msg == "ON" ? HIGH : LOW);
    Serial.println("[RELE1] Estado cambiado a " + msg);
  }
  if (String(topic) == String(TOPIC_PREFIX) + "/control/rele2") {
    digitalWrite(RELE2, msg == "ON" ? HIGH : LOW);
    Serial.println("[RELE2] Estado cambiado a " + msg);
  }
}

void reconnect() {
  while (!mqtt_client.connected()) {
    Serial.print("Conectando a MQTT...");
    String clientId = String(CLIENT_ID) + String(random(0xffff), HEX);
    
    Serial.print("[MQTT] Intentando conectar como ");
    Serial.println(clientId);

    if (mqtt_client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("[MQTT] Conectado exitosamente");
      
      // Suscribirse a los tópicos
      String topic1 = String(TOPIC_PREFIX) + "/control/rele1";
      String topic2 = String(TOPIC_PREFIX) + "/control/rele2";
      
      mqtt_client.subscribe(topic1.c_str());
      mqtt_client.subscribe(topic2.c_str());
      
      Serial.println("[MQTT] Suscrito a tópicos de control");
      
      // Publicar mensaje de conexión
      String statusTopic = String(TOPIC_PREFIX) + "/status";
      mqtt_client.publish(statusTopic.c_str(), "connected", true);
      
    } else {
      Serial.print("[MQTT] Falló, rc=");
      Serial.print(mqtt_client.state());
      Serial.println(" Reintentando en 5 segundos...");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  Serial.println("[Sistema] Iniciando ESP32...");

  // Inicializar pines
  pinMode(RELE1, OUTPUT);
  pinMode(RELE2, OUTPUT);
  pinMode(RELE3, OUTPUT);
  digitalWrite(RELE1, LOW);
  digitalWrite(RELE2, LOW);
  digitalWrite(RELE3, LOW);
  
  dht.begin();
  
  setup_wifi();
  syncTime();  // Necesario para validación X.509
  setupTLS();  // Configurar TLS con certificado
  
  mqtt_client.setServer(mqtt_server, mqtt_port);
  mqtt_client.setCallback(callback);
  mqtt_client.setKeepAlive(60);
  mqtt_client.setBufferSize(1024);
  
  reconnect();  
  Serial.println("[Sistema] Configuración completa");
}

void loop() {
  if (!mqtt_client.connected()) {
    reconnect();
  }
  mqtt_client.loop();

  static unsigned long lastRead = 0;
  if (millis() - lastRead >= 5000) {
    lastRead = millis();
    
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {
      String topicTemp = String(TOPIC_PREFIX) + "/temperatura";
      String topicHum  = String(TOPIC_PREFIX) + "/humedad";

      mqtt_client.publish(topicTemp.c_str(), String(t).c_str(), true);
      mqtt_client.publish(topicHum.c_str(), String(h).c_str(), true);

      DEBUG("Temp: ");
      DEBUG(t);
      DEBUG(" °C | Hum: ");
      DEBUG(h);
      DEBUGLN(" %");
    } else {
      DEBUGLN("Error al leer el sensor DHT11");
    }
  }
}