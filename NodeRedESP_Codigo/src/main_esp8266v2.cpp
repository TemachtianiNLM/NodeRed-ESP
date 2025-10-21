#include <Arduino.h>
#include "defines.h"
#include <ESP8266WiFi.h>
#include <WiFiClientSecure.h>
#include <PubSubClient.h>
#include <DHT.h>
#include <BearSSLHelpers.h> 
#include "TimeSync.h"

// WiFi
const char* ssid = "NEMACHTILOYAN";
const char* password = "manchoas";

// MQTT Broker settings
const int mqtt_port = 8883;  // MQTT port (TLS)
const char *mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";  // EMQX broker endpoint
//const char *mqtt_topic = "emqx/esp8266";     // MQTT topic
const char *mqtt_user = "ROOT";  // MQTT username for authentication
const char *mqtt_pass = "r00t";  // MQTT password for authentication

// NTP Server settings
const char *ntp_server = "pool.ntp.org";     // Default NTP server
const long gmt_offset_sec = 0;            // GMT offset in seconds (adjust for your time zone)
const int daylight_offset_sec = 0;        // Daylight saving time offset in seconds

// WiFi and MQTT client initialization
BearSSL::WiFiClientSecure espClient;
PubSubClient mqtt_client(espClient);

// SSL certificate for MQTT broker
// Load DigiCert Global Root G2, which is used by EMQX Public Broker: broker.emqx.io
static const char ca_cert[]
PROGMEM = R"EOF(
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

// DHT11
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);


void setup_wifi() {
  DEBUGLN("...");
  DEBUG("Conectando a WiFi...");
  WiFi.begin(ssid, password);
  //WiFi.begin(ssid);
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
    DEBUGLN("\n Error al conectar WiFi");
  }
}

void syncTime() {
    configTime(gmt_offset_sec, daylight_offset_sec, ntp_server);
    DEBUG("Waiting for NTP time sync: ");
    while (time(nullptr) < 8 * 3600 * 2) {
        delay(1000);
        DEBUG(".");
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

void reconnect() {
  BearSSL::X509List serverTrustedCA(ca_cert);
  espClient.setTrustAnchors(&serverTrustedCA);
  while (!mqtt_client.connected()) {
    DEBUG("Conectando a MQTT...");
    String clientId = String(CLIENT_ID);
    if (mqtt_client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      DEBUGLN("Conectado a EMQX");
    } else {
      DEBUG("Error MQTT: ");
      DEBUG(mqtt_client.state());
      DEBUGLN(" → Reintentando en 5s");
      delay(5000);
    }
  }
}

void setup() {
  Serial.begin(115200);  // Velocidad estándar
  dht.begin();
  setup_wifi();
  //TimeSync::sync(ntp_server, gmt_offset_sec, daylight_offset_sec, Serial);
  syncTime();  // X.509 validation requires synchronization time
  mqtt_client.setServer(mqtt_server, mqtt_port);
  reconnect();  
}

void loop() {
  if (!mqtt_client.connected()) {
    reconnect();
  }
  mqtt_client.loop();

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

  delay(5000);  // Espera 5 segundos
}