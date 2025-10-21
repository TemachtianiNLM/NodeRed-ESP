// TimeSync.h
#pragma once
#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <ArduinoJson.h>
#include <time.h>

class TimeSync {
public:
  static bool syncNTP(const char* ntpServer, long gmtOffset, int daylightOffset, int maxRetries = 10) {
    configTime(gmtOffset, daylightOffset, ntpServer);
    int retries = 0;
    while (time(nullptr) < 8 * 3600 * 2 && retries < maxRetries) {
      delay(1000);
      retries++;
    }
    return time(nullptr) >= 8 * 3600 * 2;
  }

  static bool syncHTTP(const char* apiURL = "http://worldtimeapi.org/api/timezone/America/Mexico_City") {
    if (WiFi.status() != WL_CONNECTED) return false;

    HTTPClient http;
    WiFiClient client;
    http.begin(client, apiURL);
    int httpCode = http.GET();
    if (httpCode != HTTP_CODE_OK) {
      http.end();
      return false;
    }

    String payload = http.getString();
    http.end();

    DynamicJsonDocument doc(1024);
    DeserializationError error = deserializeJson(doc, payload);
    if (error) return false;

    const char* datetime = doc["datetime"];
    int year, month, day, hour, minute, second;
    sscanf(datetime, "%d-%d-%dT%d:%d:%d", &year, &month, &day, &hour, &minute, &second);

    struct tm tm;
    tm.tm_year = year - 1900;
    tm.tm_mon  = month - 1;
    tm.tm_mday = day;
    tm.tm_hour = hour;
    tm.tm_min  = minute;
    tm.tm_sec  = second;

    time_t t = mktime(&tm);
    timeval tv = { t, 0 };
    settimeofday(&tv, nullptr);

    return true;
  }

  static void sync(const char* ntpServer, long gmtOffset, int daylightOffset, Stream& debugStream = Serial) {
    debugStream.print("Sincronizando hora por NTP...");
    if (syncNTP(ntpServer, gmtOffset, daylightOffset)) {
      debugStream.println(" ✓");
    } else {
      debugStream.println(" ✗");
      debugStream.print("Intentando sincronizar por HTTP...");
      if (syncHTTP()) {
        debugStream.println(" ✓");
      } else {
        debugStream.println(" ✗");
      }
    }

    struct tm timeinfo;
    if (getLocalTime(&timeinfo)) {
      debugStream.print("Hora actual: ");
      debugStream.println(asctime(&timeinfo));
    } else {
      debugStream.println("No se pudo obtener hora local");
    }
  }
};