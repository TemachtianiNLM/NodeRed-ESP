# 📊 Sistema de Monitoreo de Datos con ESP8266/ESP32

<!-- TOC -->
- [📊 Sistema de Monitoreo de Datos con ESP8266/ESP32](#-sistema-de-monitoreo-de-datos-con-esp8266esp32)
  - [🚀 Características Principales](#-características-principales)
  - [📋 Prerrequisitos](#-prerrequisitos)
  - [☁️ Configuración del Broker MQTT - EMQX Cloud](#️-configuración-del-broker-mqtt---emqx-cloud)
    - [📌 Descripción del Servicio](#-descripción-del-servicio)
    - [🚀 Configuración Paso a Paso](#-configuración-paso-a-paso)
    - [💡 Información Importante](#-información-importante)
  - [💻 Programación de las Tarjetas de Desarrollo](#-programación-de-las-tarjetas-de-desarrollo)
    - [🛠️ Entorno de Desarrollo](#️-entorno-de-desarrollo)
    - [📁 Estructura del Código](#-estructura-del-código)
    - [🔌 ESP8266 - Versión 1: Sin Autenticación](#-esp8266---versión-1-sin-autenticación)
    - [🔌 ESP32 - Versión 1: Sin Autenticación](#-esp32---versión-1-sin-autenticación)
  - [📊 Node-RED: Instalación y Configuración](#-node-red-instalación-y-configuración)
    - [🔧 Instalar Node.js](#-instalar-nodejs)
    - [🎨 Configuración de la Interfaz Gráfica en Node-RED](#-configuración-de-la-interfaz-gráfica-en-node-red)
  - [🌐 Acceso Remoto con ZeroTier](#-acceso-remoto-con-zerotier)
    - [📡 Introducción a la VPN ZeroTier](#-introducción-a-la-vpn-zerotier)
    - [🎯 Características de ZeroTier](#-características-de-zerotier)
    - [🖥️ Instalación de ZeroTier en la PC con Node-RED](#️-instalación-de-zerotier-en-la-pc-con-node-red)
    - [🔧 Creación y Configuración de la Red en ZeroTier](#-creación-y-configuración-de-la-red-en-zerotier)
    - [💻 Unir la PC a la Red ZeroTier](#-unir-la-pc-a-la-red-zerotier)
    - [⚙️ Configuración de Node-RED para Acceso Remoto](#️-configuración-de-node-red-para-acceso-remoto)
    - [📱 Configuración de Dispositivos Remotos](#-configuración-de-dispositivos-remotos)
    - [🌐 Acceso Remoto a Node-RED](#-acceso-remoto-a-node-red)
    - [🔒 Configuración Adicional de Seguridad](#-configuración-adicional-de-seguridad)
    - [🚀 Solución de Problemas Comunes](#-solución-de-problemas-comunes)
    - [✅ Verificación Final](#-verificación-final)

<!-- /TOC -->

Sistema completo de monitoreo y visualización de datos que utiliza placas de desarrollo ESP8266 y ESP32 para capturar información de sensores, controlar de relés desde Node-Red, transmitir mediante el protocolo MQTT y procesar en Node-RED para su almacenamiento y visualización.

## 🚀 Características Principales
  - **Adquisición de Datos:** Lectura de sensores mediante microcontroladores ESP8266/ESP32
  - **Comunicación Inalámbrica:** Transmisión segura de datos via protocolo MQTT
  - **Procesamiento en Tiempo Real:** Node-RED para el procesamiento y gestión de datos
  - **Almacenamiento Persistente:** Base de datos para historial de mediciones
  - **Visualización Interactiva:** Paneles y gráficos para análisis de datos


## 📋 Prerrequisitos
  - Placas ESP8266 o ESP32
  - Broker MQTT (EMQX)
  - Node-RED instalado localmente
  - Base de datos (MariaDB)
  - Sensores compatibles


## ☁️ Configuración del Broker MQTT - EMQX Cloud

### 📌 Descripción del Servicio
Utilizaremos **EMQX Cloud** como broker MQTT, que en su versión gratuita ofrece:

  - Hasta 1000 conexiones simultáneas (dispositivos conectados)
  - Tráfico de datos ilimitado
  - Alta disponibilidad y seguridad
  - Fácil configuración y gestión

### 🚀 Configuración Paso a Paso
  1. **Registro e Inicio**
     - Accede a [EMQX Cloud](https://www.emqx.com/en/cloud) y crea una cuenta
     - Inicia sesión en la plataforma

  2. **Creación del Proyecto**
     - Al ingresar a la consola, crea un nuevo proyecto
    ![img_1](./img/F1.png)

  3. **Despliegue del Broker**
     - Dentro del proyecto, crea un nuevo despliegue
     - Selecciona la opción gratuita (Free Tier)
    ![img_2](./img/F2.png)
    ![img_3](./img/F3.png)

  4. **Acceso a la Configuración**
     - Haz clic en el broker recién creado para acceder a su configuración
    ![img_4](./img/F4.png)

  5. **Información de Conexión**

      En la sección de detalles del broker, localiza y guarda:

       - **Address:** Dirección del servidor
       - **Port:** Puerto de conexión
       - **TLS Certificate:** Descarga el certificado de seguridad
        ![img_5](./img/F5.png)

  6. **Configuración de Seguridad**
  
     - En el menú lateral, ve a Control de Acceso → Autenticación
     - Agrega un nuevo usuario con su contraseña para conexiones seguras
    ![img_6](./img/F6.png)

### 💡 Información Importante

  Guarda toda esta información de conexión, ya que la necesitarás para configurar tanto los dispositivos ESP como Node-RED en los siguientes pasos.

## 💻 Programación de las Tarjetas de Desarrollo
### 🛠️ Entorno de Desarrollo
  - **IDE:** Visual Studio Code (VS Code)
  - **Extensión:** PlatformIO
  - **Lenguaje:** C++ (Arduino Framework)

### 📁 Estructura del Código
El código completo se encuentra en el directorio [/src](NodeRedESP_Codigo\src) del proyecto.

### 🔌 ESP8266 - Versión 1: Sin Autenticación
  
#### 📋 Especificaciones
  - **Archivo:** [main_esp8266v1](NodeRedESP_Codigo/src/main_esp8266v1.cpp)
  - **Tipo:** Conexión básica sin autenticación avanzada
  - **Diagrama de Conexión:**
  ![Diagrama de conexión](/img/ESP8266_conexion.png)

#### 📚 Librerías Utilizadas

  ```cpp
  #include <Arduino.h>          // Framework base para PlatformIO
  #include "defines.h"          // Macros para depuración
  #include <ESP8266WiFi.h>      // Gestión de conexión WiFi
  #include <WiFiClientSecure.h> // Cliente seguro para TLS
  #include <PubSubClient.h>     // Cliente MQTT
  #include <DHT.h>              // Control sensor DHT11/DHT22
  ```

#### 🔧 Configuración de Depuración
  - **Archivo:** [defines.h](NodeRedESP_Codigo\include)
    ```cpp
    #pragma once

    // 🛠️ Modo Depuración - Activado desde platformio.ini
    #ifdef DEBUG_BUILD
      #define DEBUG(x)    Serial.print(x)
      #define DEBUGLN(x)  Serial.println(x)
    #else
      #define DEBUG(x)
      #define DEBUGLN(x)
    #endif
    ```
  - **Explicación:** La librería [defines.h](NodeRedESP_Codigo\include) es un macro que sustituye los *Serial.print()* y *Serial.println()* por *DEBUG()* y *DEBUGLN()* que solo se activarán si el modo debug está activado. Se activa mediante ***build_flags = -DDEBUG_BUILD*** en el archivo [platformio.ini].
    ```ini
    build_flags = -DDEBUG_BUILD
    ```

#### 📶 Configuración WiFi
  
  ```cpp
  // 🔗 Credenciales de Red
  const char* ssid = "nombre_de_la_red";
  const char* password = "contraseña";

  void setup_wifi() {
    DEBUGLN("Iniciando conexión WiFi...");
    DEBUG("Conectando a: ");
    DEBUGLN(ssid);
    
    WiFi.begin(ssid, password);
    int intentos = 0;
    
    while (WiFi.status() != WL_CONNECTED && intentos < 20) {
      delay(500);
      DEBUG(".");
      intentos++;
    }
    
    if (WiFi.status() == WL_CONNECTED) {
      DEBUGLN("\n✅ WiFi Conectado");
      DEBUG("📍 IP Local: ");
      DEBUGLN(WiFi.localIP());
    } else {
      DEBUGLN("\n❌ Error en conexión WiFi");
    }
  }
  ```

**Explicación:** Definimos el *SSID* y *contraseña de la red*. Si es una red abierta solo se debe definir el *SSID*. Estos parámetros se pasan a la función *WiFi.begin(ssid, password)* dentro de *setup_wifi()*, que se encarga de conectar la ESP8266 a la red WiFi con un sistema de reintentos.

#### 🌡️ Configuración del Sensor DHT11
```cpp
// 🔌 Configuración Sensor DHT11
#define DHTPIN D4     // Pin de datos
#define DHTTYPE DHT11 // Tipo de sensor
DHT dht(DHTPIN, DHTTYPE);
```

**Explicación:** Se definen los pines para el sensor DHT11 y se inicializa el sensor con el tipo específico (DHT11 en este caso).

#### ☁️ Configuración MQTT - EMQX Cloud
```cpp
// 🔐 Credenciales EMQX Cloud
const char* mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;
const char* mqtt_user = "ROOT";
const char* mqtt_pass = "r00t";

// 🌐 Clientes MQTT Seguro
WiFiClientSecure espClient;
PubSubClient client(espClient);
```

**Explicación:** Primero se definen las credenciales de acceso al servidor MQTT copiando los datos obtenidos en la [Configuración del Broker MQTT - EMQX Cloud](#️-configuración-del-broker-mqtt---emqx-cloud). Luego se especifica el tipo de conexión segura TLS (sin cifrado) y se crea el cliente que se conectará al servidor MQTT.

#### 🔄 Gestión de Conexión MQTT
```cpp
void reconnect() {
  while (!client.connected()) {
    DEBUG("🔄 Conectando a MQTT...");
    String clientId = String(CLIENT_ID);
    
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      DEBUGLN("✅ Conectado a EMQX Cloud");
    } else {
      DEBUG("❌ Error MQTT: ");
      DEBUG(client.state());
      DEBUGLN(" → Reintentando en 5s");
      delay(5000);
    }
  }
}
```
**Explicación:** La función *reconnect()* implementa un bucle de reconexión al broker MQTT EMQX en caso de que el cliente no esté conectado. Intenta establecer la conexión usando un *clientId*, *usuario* y *contraseña* definidos, mostrando mensajes de depuración para indicar el estado. Si la conexión falla, imprime el código de error y espera 5 segundos antes de reintentar, asegurando persistencia en la conexión.

#### ⚙️ Función Setup()
```cpp
void setup() {
  Serial.begin(115200);  // 🚀 Comunicación serial
  dht.begin();           // 🌡️ Inicializar sensor
  setup_wifi();          // 📶 Conectar a WiFi

  // ⚠️ Configuración TLS (solo para pruebas)
  espClient.setInsecure(); // Desactiva validación certificado
  
  client.setServer(mqtt_server, mqtt_port);
}
```
**Explicación:** La función *setup()* inicializa los componentes esenciales del sistema al arrancar el dispositivo. Configura la comunicación serial a 115200 baudios, activa el sensor DHT para lectura de temperatura y humedad, establece la conexión WiFi mediante *setup_wifi()*, y configura el cliente MQTT. Además, desactiva la validación de certificados TLS con *espClient.setInsecure()*, lo cual permite conexiones seguras sin verificar la autenticidad del servidor, útil para pruebas, pero no recomendable en producción.

#### 🔁 Función Loop()
```cpp
void loop() {
  // 🔄 Mantener conexión MQTT activa
  if (!client.connected()) {
    reconnect();
  }
  client.loop();

  // 📊 Lectura de sensores
  float h = dht.readHumidity();
  float t = dht.readTemperature();

  if (!isnan(h) && !isnan(t)) {
    // 📡 Publicar datos en topics MQTT
    String topicTemp = String(TOPIC_PREFIX) + "/temperatura";
    String topicHum  = String(TOPIC_PREFIX) + "/humedad";

    client.publish(topicTemp.c_str(), String(t).c_str(), true);
    client.publish(topicHum.c_str(), String(h).c_str(), true);

    // 👁️ Mostrar datos en consola
    DEBUG("🌡️ Temperatura: ");
    DEBUG(t);
    DEBUG(" °C | 💧 Humedad: ");
    DEBUG(h);
    DEBUGLN(" %");
  } else {
    DEBUGLN("⚠️ Error en lectura del sensor DHT11");
  }

  delay(5000);  // ⏰ Espera 5 segundos entre lecturas
}
```
**Explicación:** La función *loop()* mantiene activa la comunicación MQTT y publica lecturas periódicas del sensor DHT11. Si el cliente MQTT no está conectado, invoca *reconnect()* para restablecer la conexión. Luego, lee la temperatura y humedad, verifica que los valores sean válidos, y los publica en los temas correspondientes usando *client.publish()*. También imprime los datos por el puerto serial para monitoreo local. Si ocurre un error en la lectura del sensor, muestra un mensaje de advertencia. El ciclo se repite cada 5 segundos, asegurando actualizaciones constantes.

#### 💡 Características Clave
  - ✅ Conexión segura TLS al broker MQTT
  - ✅ Reconexión automática en caso de fallos
  - ✅ Sistema de depuración configurable
  - ✅ Publicación retenida de mensajes MQTT
  - ✅ Validación de datos del sensor

### 🔌 ESP32 - Versión 1: Sin Autenticación
#### 📋 Especificaciones
  - **Archivo:** [main_esp32v1.cpp](NodeRedESP_Codigo\src\main_esp32v1.cpp)
  - **Tipo:** Sistema IoT con control de relevadores
  - **Circuito de Conexión:**
      ![Circuito ESP32](/img/ESP32_conexion.png)

#### 🎯 Descripción General
  Este código implementa un sistema IoT completo con ESP32 que:

  - 🌡️ Monitorea temperatura y humedad (sensor DHT11)
  - ⚡ Controla 2 relevadores mediante comandos MQTT
  - 📶 Se conecta via WiFi con seguridad TLS
  - 📡 Publica datos de sensores periódicamente
  - 🔄 Recibe comandos remotos para control de actuadores

#### 🔧 Configuración de Hardware

  - **Pines utilizados**
  ```cpp
  #define DHTPIN 23      // 🌡️ Pin datos sensor DHT11
  #define DHTTYPE DHT11  // 🔧 Tipo de sensor
  #define RELE1 14       // ⚡ Relevador 1
  #define RELE2 33       // ⚡ Relevador 2
  ```

  - **Diagrama de conexiones**
    - DHT11:
        - Pin de datos → GPIO 23
        - VCC → 5V
        - GND → Tierra
        - Relevador 1: GPIO 14
        - Relevador 2: GPIO 33

#### 📚 Librerías Incluidas
```cpp
#include <Arduino.h>        // 🏗️ Framework Arduino para PlatformIO
#include <WiFi.h>           // 📶 Conexión WiFi para ESP32
#include <WiFiClientSecure.h> // 🔒 Cliente seguro TLS
#include <PubSubClient.h>   // ☁️ Cliente MQTT
#include <DHT.h>           // 🌡️ Sensor DHT11/DHT22
```
**Explicación:**
Las librerías incluyen el framework base de Arduino, gestión WiFi específica para ESP32, cliente seguro para conexiones TLS, protocolo MQTT para comunicación con el broker, y control del sensor de temperatura/humedad.

#### 📶 Configuración WiFi
```cpp
const char* ssid = "kalli";
const char* password = "manchoas";

void setup_wifi() {
  Serial.print("Conectando a ");
  Serial.println(ssid);
  
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("\n✅ WiFi conectado");
  Serial.print("📡 Dirección IP: ");
  Serial.println(WiFi.localIP());
}
```
**Explicación:**
La función *setup_wifi()* maneja la conexión a la red WiFi especificada. Muestra el progreso de conexión mediante puntos en el monitor serie y, una vez establecida la conexión, muestra la dirección IP asignada al ESP32 para facilitar el monitoreo.

#### ☁️ Configuración MQTT Seguro
```cpp
const char* mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;  // 🔒 Puerto seguro TLS
const char* mqtt_user = "ROOT";
const char* mqtt_pass = "r00t";

WiFiClientSecure espClient;
PubSubClient client(espClient);
```
**Explicación:**
Configuración del cliente MQTT seguro para conexión con EMQX Cloud. El puerto 8883 proporciona comunicación encriptada TLS. Importante: *setInsecure()* desactiva la verificación de certificados, lo cual es útil para pruebas pero no recomendado para entornos de producción.

#### 🔄 Función Callback MQTT
```cpp
void callback(char* topic, byte* payload, unsigned int length) {
  Serial.print("📨 Mensaje recibido [");
  Serial.print(topic);
  Serial.print("]: ");
  
  String msg;
  for (int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  Serial.println(msg);

  // Control de relevadores según comando recibido
  if (msg == "RELAY1_ON") {
    digitalWrite(RELE1, HIGH);
    Serial.println("⚡ Relevador 1 ACTIVADO");
  } else if (msg == "RELAY1_OFF") {
    digitalWrite(RELE1, LOW);
    Serial.println("⚡ Relevador 1 DESACTIVADO");
  } else if (msg == "RELAY2_ON") {
    digitalWrite(RELE2, HIGH);
    Serial.println("⚡ Relevador 2 ACTIVADO");
  } else if (msg == "RELAY2_OFF") {
    digitalWrite(RELE2, LOW);
    Serial.println("⚡ Relevador 2 DESACTIVADO");
  }
}
```

  - 🎮 **Comandos Soportados**
  
    | Comando | Acción | Pin | Estado |
    |:------|:------|:-------|:-------|
    |RELAY1_ON|	Activa Relevador 1|	GPIO 14|	HIGH|
    |RELAY1_OFF|	Desactiva Relevador 1	|GPIO 14|	LOW|
    |RELAY2_ON|	Activa Relevador 2	|GPIO 33	|HIGH|
    |RELAY2_OFF|	Desactiva Relevador 2	|GPIO 33	|LOW|

    **Explicación:**

    La función *callback()* procesa los mensajes MQTT entrantes. Convierte el payload a String y ejecuta los comandos correspondientes para controlar los relevadores, proporcionando retroalimentación por el monitor serie.

#### ⚙️ Función Setup()
```cpp
void setup() {
  Serial.begin(115200);  // 🚀 Comunicación serial
  
  // ⚡ Configuración pines de relevadores
  pinMode(RELE1, OUTPUT);
  pinMode(RELE2, OUTPUT);
  digitalWrite(RELE1, LOW);  // Estado inicial OFF
  digitalWrite(RELE2, LOW);
  
  dht.begin();          // 🌡️ Inicializar sensor DHT
  setup_wifi();         // 📶 Conectar a WiFi
  
  // 🔒 Configuración MQTT segura
  espClient.setInsecure();  // ⚠️ Solo para pruebas
  client.setServer(mqtt_server, mqtt_port);
  client.setCallback(callback);
}
```
**Explicación:**
La función setup() inicializa todos los componentes del sistema. Configura la comunicación serial, establece los pines de los relevadores como salidas con estado inicial apagado, inicia el sensor DHT11, conecta a la red WiFi y configura el cliente MQTT con su función callback para manejar mensajes entrantes.

#### 🔁 Función Loop()
```cpp
void loop() {
  if (!client.connected()) {
    reconnect();  // 🔄 Reconexión MQTT si es necesario
  }
  client.loop();  // 📨 Procesa mensajes MQTT entrantes
  
  // ⏰ Publicación periódica cada 5 segundos
  static unsigned long lastPublish = 0;
  unsigned long now = millis();
  
  if (now - lastPublish > 5000) {
    lastPublish = now;
    
    // 📊 Lectura de sensores
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {
      // 📡 Publicar en tópicos MQTT
      String topicTemp = String(TOPIC_PREFIX) + "/temperatura";
      String topicHum = String(TOPIC_PREFIX) + "/humedad";
      
      client.publish(topicTemp.c_str(), String(t).c_str(), true);
      client.publish(topicHum.c_str(), String(h).c_str(), true);
      
      // 👁️ Mostrar en monitor serie
      Serial.print("🌡️ Temp: "); Serial.print(t);
      Serial.print(" °C | 💧 Hum: "); Serial.print(h); Serial.println(" %");
    } else {
      Serial.println("⚠️ Error leyendo sensor DHT11");
    }
  }
}
```
**Explicación:**
La función *loop()* mantiene la comunicación MQTT activa y publica lecturas periódicas de los sensores. Verifica la conexión MQTT, procesa mensajes entrantes y cada 5 segundos lee y publica los datos de temperatura y humedad, con validación de lecturas válidas.

#### 📊 Lectura y Publicación de Sensores

  - **Proceso de Lectura:**

    ```cpp
    float h = dht.readHumidity();
    float t = dht.readTemperature();

    if (!isnan(h) && !isnan(t)) {
      // Publica en tópicos:
      // - [TOPIC_PREFIX]/temperatura
      // - [TOPIC_PREFIX]/humedad
    }
    ```
  - 🎯 **Características de Publicación**
    
    - 📅 **Intervalo:** 5 segundos (5000 ms)
    - ✅ **Validación:** Verifica lecturas válidas con isnan()
    - 💾 **Retención:** Mensajes MQTT retenidos (true en publish)
    - 📝 **Formato:** Publicación en tópicos separados para temperatura y humedad
    - ⚡ **Control de Relevadores**
      - Estados Lógicos:

        ```cpp
        digitalWrite(RELE1, HIGH);  // ✅ ACTIVADO
        digitalWrite(RELE1, LOW);   // ❌ DESACTIVADO
        ```

**Explicación:**
El control de relevadores se realiza mediante comandos MQTT. Cuando se recibe un comando válido, se cambia el estado del pin GPIO correspondiente. Los relevadores se mantienen en estado LOW (apagado) por defecto y se activan con HIGH.

#### 🔄 Reconexión MQTT
```cpp
void reconnect() {
  while (!client.connected()) {
    Serial.print("🔄 Intentando conexión MQTT...");
    
    String clientId = String(CLIENT_ID);
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      Serial.println("✅ Conectado a EMQX Cloud");
      
      // 📨 Suscripción a tópico de control de relevadores
      client.subscribe((String(TOPIC_PREFIX) + "/rele").c_str());
      Serial.println("👂 Suscrito a tópico de control");
    } else {
      Serial.print("❌ Error, rc=");
      Serial.print(client.state());
      Serial.println(" - Reintentando en 5 segundos");
      delay(5000);
    }
  }
}
```

**Explicación:**
La función *reconnect()* maneja la reconexión automática al broker MQTT en caso de desconexión. Intenta conectar usando las credenciales configuradas y, tras una conexión exitosa, se suscribe al tópico de control de relevadores para recibir comandos remotos.

#### 💡 Características Destacadas
  - ✅ Control bidireccional (lectura + control remoto)
  - ✅ Seguridad TLS en comunicaciones
  - ✅ Reconexión automática MQTT y WiFi
  - ✅ Validación robusta de lecturas de sensores
  - ✅ Sistema de logging informativo
  - ✅ Control preciso de actuadores

## 📊 Node-RED: Instalación y Configuración
### 🔧 Instalar Node.js
#### Descarga e Instalación
  - Descargar la última versión disponible para tu sistema operativo desde: [Node.js](https://nodejs.org/en/download) 💡**Importante:** Instalar con permisos de administrador

  - Verificación de Instalación

    - Una vez instalado, abrir CMD o PowerShell con permisos de administrador y ejecutar:

      ```bash
      node --version; npm --version
      ```
    - Salida esperada:
      ```bash
      v22.20.0
      10.9.3
      ```
#### 🚀 Instalar Node-RED
  Ejecuta el siguiente comando en la terminal:

  ```bash
  npm install -g --unsafe-perm node-red
  ```

#### ⚡ Ejecutar Node-RED
  - Iniciar el Servicio
    - En la terminal o PowerShell escribir el comando:

      ```bash
      node-red
      ```
  - Verificación del Servicio
    - La terminal devolverá la dirección y puerto para la interfaz gráfica:
      ```bash
      10 Oct 09:23:08 - [info] Server now running at http://127.0.0.1:1880/
      10 Oct 09:23:08 - [warn] Encrypted credentials not found
      10 Oct 09:23:08 - [info] Starting flows
      10 Oct 09:23:08 - [info] Started flows
      ```
  - Acceso a la Interfaz
      - En un navegador web, escribir la dirección mostrada:
        ```text
        http://127.0.0.1:1880/
        ```
### 🎨 Configuración de la Interfaz Gráfica en Node-RED

#### Descripción General
El desarrollo completo de la interfaz se muestra en la siguiente figura. A continuación se explicará la función y programación de cada uno de los nodos. El flujo completo en formato JSON se encuentra en la carpeta NodeRed.

![Descripción general](/img/F7.png)

#### 🔄 Formato a los Mensajes Entrantes de MQTT

 - **Modo Pruebas vs Producción**
    
    Para realizar pruebas sin necesidad de conectar un flujo de datos desde MQTT, podemos usar el nodo *inject* anidado a un nodo *function* que genera datos aleatorios. La salida de la *función random* se conecta al nodo *change set msg.payload*.

    Nota: Si se usa el tráfico real del servidor MQTT, estos dos nodos deben desconectarse del flujo.

    ![Formato de los mensajes](/img/F8.png)

    - 🔧 **Nodo Inject:** Se configura el topic y el payload como se muestra en la figura, además del tiempo de repetición de los mensajes.

      ![](/img/F9.png)

    - 🔢 **Nodo function random:** Genera un número aleatorio entre 0 y 100 con dos decimales.

      ![](/img/F10.png)

      - **Código:**
        ```javascript
        msg.payload = Math.round(Math.random()*100*100)/100;
        return msg;
        ```

    - ☁️ **Nodo MQTT In:** Permite recibir mensajes desde un broker MQTT. Se suscribe a un tema específico y emite los datos entrantes como mensajes en el flujo. Los datos del servidor, puerto, certificado CA y credenciales de acceso son los obtenidos en la configuración del servicio MQTT.

      ![](/img/F11.png)
      ![](/img/F12.png)
      ![](/img/F13.png)
      ![](/img/F14.png)
      ![](/img/F15.png)

    - 📝 **Nodo Set msg.payload:** Es un nodo function que forma un mensaje en formato JSON con el dato obtenido del servidor MQTT. El mensaje JSON resultante tiene la forma {"temperatura/humedad": dato_obtenido}.

      ![](/img/F16.png)

      - **Código para temperatura**

        ```javascript
        {"temperatura":msg.payload}
        ```
      - **Código para humedad:**

        ```javascript
        {"humedad":msg.payload}
        ```

    - 🔗 **Nodo Join 2+:** Permite combinar múltiples mensajes en uno solo, útil para agrupar datos, sincronizar flujos o construir objetos complejos. En este caso, combina los mensajes de temperatura y humedad de cada dispositivo en un solo mensaje.

      ![](/img/F17.png)

    - 🏷️ **Nodo Set Device:** Es un nodo función que añade el identificador del dispositivo al flujo de mensajes.

      ![](/img/F18.png)

      - **Código:**

      ```javascript
      msg.device = "A" // Reemplazar por A, B o C según sea el caso
      return msg;
      ```
#### 📈 Gráficas en Tiempo Real

  - **Configuración del Dashboard**
  
    Una vez formateados los datos, podemos obtener gráficos en tiempo real de los diferentes dispositivos y sensores. La interfaz permite seleccionar el dispositivo del que se quiere ver la información tanto de temperatura como de humedad.

  - **Requisitos de Paquetes:**

    - Instalar *node-red-dashboard* desde el menú Node-RED → Manage Palette
    - Instalar *node-red-contrib-ui-artless-gauge* para los indicadores mostrados

    ![](/img/F20.png)
    ![](/img/F19.png)

  - 📋 **Nodo Dropdown:** Crea un menú desplegable en el dashboard para que el usuario seleccione una opción. Envía el valor elegido como mensaje, útil para controlar flujos o configurar parámetros.

    💡*Nota: El Grupo debe ser creado como [Controles] Temperatura/Humedad.*

    ![](/img/F21.png)

  - 🔄 **Nodo Change:** Permite modificar el contenido de los mensajes que pasan por el flujo. En este caso, crea un mensaje a partir de la selección del dispositivo.

    ![](/img/F22.png)

  - 🔍 **Nodo Function:** Compara el dispositivo seleccionado con el flujo de datos principal, filtrando y dejando pasar solo los datos del dispositivo seleccionado.

    ![](/img/F23.png)

    - **Código:**

      ```javascript
      let seleccionado = flow.get("deviceSeleccionado");
      if (msg.device === seleccionado) {
          return msg;
      }
      return null;
      ```

  - 📊 **Nodo Artless-Gauge:** Configura la gráfica que se mostrará en el dashboard para visualización en tiempo real.

    ![](/img/F24.png)

#### 🗄️ Base de Datos

  - **Instalación de MariaDB**
  
    Para crear una base de datos en Node-RED es necesario instalar un sistema de gestión de bases de datos. En este caso se utiliza [MariaDB](https://mariadb.org/download/?t=mariadb&p=mariadb&r=12.0.2&os=windows&cpu=x86_64&pkg=msi&mirror=accretive).

    - **Durante la instalación:**

      - Se pedirá crear un usuario y contraseña (credenciales de acceso a la base de datos)
  
  - **Crear la Base de Datos**
    - **Acceso a la Terminal:** Una vez instalado MariaDB, accedemos a la terminal:
        ![](/img/F25.png)

  - **Comandos de Configuración**
  
      ```bash
      # Acceder a MariaDB
      mysql -u root -p
      ```

      ```sql
      -- Crear la base de datos
      CREATE DATABASE nombre_de_la_base;

      -- Definir la base de datos como activa
      USE sensores;

      -- Crear tabla para datos de sensores
      CREATE TABLE datos (
          id INT AUTO_INCREMENT PRIMARY KEY,
          dispositivo VARCHAR(10),
          temperatura FLOAT,
          humedad FLOAT,
          timestamp BIGINT
      );

      -- Verificar la creación de la tabla
      SELECT * FROM datos;
      ```
  
  - 📥 **Insertar Datos en la Base de Datos**

    - **Configuración del Flujo:** Para insertar los datos de los sensores en la base de datos se usa un nodo función conectado directamente al nodo de base de datos.

      ![](/img/F26.png)

    - 🔧 **Nodo Function:** Prepara el query de inserción con los datos del mensaje.

      ![](/img/F27.png)

        - **Código:**

          ```javascript
          msg.topic = "INSERT INTO datos (dispositivo, temperatura, humedad, timestamp) VALUES (?, ?, ?, ?)";
          msg.payload = [msg.device, msg.payload.temperatura, msg.payload.humedad, Date.now()];
          return msg;
          ```
    - 🗃️ **Nodo MySQL:** Configura la conexión con la base de datos MariaDB.

      ![](/img/F28.png)
      ![](/img/F29.png)


#### 📊 Gráfica de Historial

  - **Descripción del Dashboard**

    Se crea un nuevo dashboard donde el usuario puede seleccionar:

    - Dispositivo
    - Sensor
    - Fecha de inicio
    - Fecha de fin

    Para obtener una gráfica histórica de los sensores, incluyendo botones para realizar consultas y borrar la gráfica.

    ![](/img/F30.png)

  - 📋 **Nodos Dropdown:** Permiten seleccionar el dispositivo y sensor para la gráfica histórica.

    ![](/img/F31.png)

      - **Configuración de Grupo:** Ambos nodos deben pertenecer a un nuevo grupo llamado *[Histórico] Filtros* para organizarlos en un dashboard separado.

    ![](/img/F32.png)
    ![](/img/F33.png)

  - 🔧 **Nodos Function:** Los nodos *Device* y *Sensor* convierten la selección del usuario a un objeto-mensaje. Los nodos *Fecha Inicio* y *Fecha Fin* convierten las fechas a formato UNIX para compatibilidad con la base de datos.

      ![](/img/F34.png)

    - **Código function Device:**

      ```javascript
      flow.set("device", msg.payload);
      return null;
      ```
      ![](/img/F35.png)

    - **Código function Sensor:**

      ```javascript
      flow.set("sensor", msg.payload);
      return null;
      ```
      ![](/img/F36.png)

    - **Código Fecha Inicio:**

      ```javascript
      flow.set("fechaInicio", new Date(msg.payload).getTime());
      return null;
      ```
      
      ![](/img/F37.png)

    - **Código Fecha Fin:**

      ```javascript
      flow.set("fechaFin", new Date(msg.payload).getTime());
      return null;
      ```
  - 🔗 **Nodo Join 4+:** Combina los datos ingresados por el usuario en un solo mensaje para posteriormente crear la consulta a la base de datos.

    ![](/img/F38.png)

  - 🧹 **Nodo Limpiar Payload:** Limpia los datos del mensaje eliminando información innecesaria.

    ![](/img/F39.png)

    - **Código:**

      ```javascript
      delete msg.payload;
      return msg;
      ```
  - 🗃️ **Nodo Function Limpiar payload:** Crea el mensaje de consulta en formato SQL para realizar la búsqueda en la base de datos.

    ![](/img/F40.png)

    - **Código:**

      ```javascript
      let dispositivo = flow.get("device");
      let sensor = flow.get("sensor");
      let inicio = flow.get("fechaInicio");
      let fin = flow.get("fechaFin");

      if (!dispositivo || !sensor || !inicio || !fin) {
        node.warn("Faltan parámetros para ejecutar la consulta");
        return null;
      }

      msg.topic = `SELECT timestamp, ${sensor} FROM datos WHERE dispositivo = '${dispositivo}' AND timestamp BETWEEN ${inicio} AND ${fin} ORDER BY timestamp ASC`;
      msg.sensor = sensor;
      return msg;
      ```

  - 🔘 **Nodo Consulta:** Nodo tipo button que dispara la acción de consulta a la base de datos.

    ![](/img/F41.png)

  - 🔄 **Nodo Function Borrar/Consultar:** Nodo función con dos salidas: una para borrar los datos de la gráfica y otra para activar la consulta de datos.

    ![](/img/F42.png)

    - Código:

      ```javascript
      let sensor = flow.get("sensor") || "sensor";

      // Salida 1: borrar gráfica
      let borrar = {
        payload: [],
        topic: sensor
      };

      // Salida 2: señal para ejecutar consulta
      let consulta = {
        payload: "consultar"
      };

      return [borrar, consulta];
      ```
  - 📐 **Nodo Function FORMAT:** Formatea los datos para que el nodo gráfica pueda interpretarlos correctamente.

    ![](/img/F43.png)

    - **Código:**

      ```javascript
      let sensor = msg.sensor || flow.get("sensor") || "sensor";

      // Si ya está formateado, lo dejamos pasar
      if (Array.isArray(msg.payload) && msg.payload[0]?.timestamp && msg.payload[0]?.payload !== undefined) {
        return [msg.payload];
      }

      // Si viene de la base de datos, lo formateamos
      if (Array.isArray(msg.payload)) {
        msg.payload = msg.payload.map(row => ({
          topic: sensor,
          payload: row[sensor],
          timestamp: new Date(row.timestamp).toISOString()
        }));
        return [msg.payload];
      }

      // Si no es útil, lo ignoramos
      node.warn("msg.payload no es un array válido");
      return null;
      ```

  - 📈 **Nodo Gráfica:** Configura el tipo de gráfica y los parámetros asociados para la visualización histórica.

    ![](/img/F44.png)

  - 🧹 **Nodo Borrar:** Nodo tipo button que envía un arreglo vacío de datos a la gráfica para limpiarla.

    ![](/img/F45.png)

#### ⚡ Control de Relevadores

  - **Configuración del Control**

    Para controlar los relevadores usamos dos switch conectados a un nodo mqtt out.

    ![](/img/F46.png)

  - 🔘 **Nodo Switch:** Configura los interruptores para el control manual de los relevadores.

    ![](/img/F47.png)

  - 📤 **Nodo MQTT Out:** Envía los comandos de control a los dispositivos a través del broker MQTT.

    ![](/img/F48.png)

## 🌐 Acceso Remoto con ZeroTier

### 📡 Introducción a la VPN ZeroTier
En caso de no contar con una IP pública, es posible acceder al sistema de manera remota mediante la creación de una VPN. Para ello utilizaremos ZeroTier, un servicio que en su versión gratuita permite la creación de una red privada virtual con hasta 10 dispositivos.

### 🎯 Características de ZeroTier

- 🔒 Conexiones seguras con encriptación end-to-end
- 🆓 Plan gratuito para hasta 10 dispositivos
- ⚡ Fácil configuración sin necesidad de conocimientos avanzados en redes
- 🌍 Acceso desde cualquier lugar con conexión a internet

### 🖥️ Instalación de ZeroTier en la PC con Node-RED

  1. **Descarga del Software**

       - Visita [zerotier.com/download](zerotier.com/download)
       - Descarga "ZeroTier One for Windows"
       - Ejecuta el archivo instalador .msi

  2. **Proceso de Instalación**

       - Sigue el asistente de instalación (configuración por defecto recomendada)
       - Al finalizar, se abrirá automáticamente la interfaz de ZeroTier
       - Verifica que el servicio esté ejecutándose en segundo plano

### 🔧 Creación y Configuración de la Red en ZeroTier

  1. **Creación de Cuenta y Red**
  
      - Accede a [my.zerotier.com](my.zerotier.com)
      - Regístrate con tu correo electrónico (el servicio es gratuito)
      - Haz clic en "Create a Network"
      - ⚠️ Anota el Network ID (ejemplo: 1a2b3c4d5e67890f)

  2. **Configuración de la Red**

      En el panel de control de tu red recién creada:

      **Pestaña "Settings":**

        - ✅ Name: "Mi Node-RED" (opcional, para identificación)
        - ✅ Access Control: "Private" (recomendado para mayor seguridad)

      **Pestaña "Advanced":**

        - ✅ IPv4 Auto-Assign: Activar esta opción
        - La red asignará automáticamente direcciones IP en el rango 10.147.20.x

### 💻 Unir la PC a la Red ZeroTier

  1. **Desde la Interfaz Gráfica**
        
        - Abre ZeroTier (búscalo en el menú de inicio)
        - Haz clic en "Join Network"
        - Pega el Network ID que anotaste anteriormente
        - Haz clic en "Join"

  2. **Desde PowerShell (como Administrador)**
   
      ```bash
      zerotier-cli join [NETWORK_ID]
      ```
  3. **Autorización del Dispositivo**
   
        - Regresa a [my.zerotier.com](my.zerotier.com)
        - En tu red, ve a la pestaña "Members"
        - Encuentra tu PC (aparecerá con checkbox vacío)
        - Marca el checkbox para autorizar el dispositivo
        - 📝 Anota la IP asignada (ejemplo: 10.147.20.15)

### ⚙️ Configuración de Node-RED para Acceso Remoto
  
  1. **Verificar Configuración de Node-RED**
   
      Asegúrate que Node-RED acepte conexiones externas editando el archivo de configuración:

      **Ubicación del archivo:** %USERPROFILE%\.node-red\settings.js

      **Configuración requerida:**

        ```javascript
        // Configuración para aceptar conexiones externas
        uiHost: "0.0.0.0",
        uiPort: 1880,
        ```
  2. **Reiniciar Node-RED**

      Ejecuta los siguientes comandos en la terminal:

      ```bash
      node-red-stop
      node-red-start
      ```

### 📱 Configuración de Dispositivos Remotos

  1. **Instalación en Dispositivos Remotos**

       - **Windows/Mac:** Descarga e instala ZeroTier desde el sitio oficial
       - **Android/iOS:** Instala la aplicación "ZeroTier One" desde la tienda oficial

  2. **Unir Dispositivos a la Red**
   
      - Abre ZeroTier en el dispositivo remoto
      - Selecciona "Join Network"
      - Pega el mismo Network ID utilizado anteriormente
      - Autoriza el dispositivo en my.zerotier.com

  3. **Verificación de IPs Asignadas**
   
      - Accede a my.zerotier.com
      - Ve a tu red → pestaña "Members"
      - Verifica que todos los dispositivos aparezcan con sus IPs asignadas

### 🌐 Acceso Remoto a Node-RED

  1. **Conexión desde Cualquier Dispositivo**

      Desde cualquier dispositivo unido a la red ZeroTier, accede a Node-RED usando:

        ```
        http://[IP_DE_TU_PC]:1880
        ```

### 🔒 Configuración Adicional de Seguridad

  1. **Configuración del Firewall de Windows**

      Para permitir el tráfico a través del puerto de Node-RED, ejecuta en PowerShell como administrador:

        ```bash
        New-NetFirewallRule -DisplayName "Node-RED ZeroTier" -Direction Inbound -Protocol TCP -LocalPort 1880 -Action Allow
        ```
  2. **Verificación de Conexión**

       - Asegúrate que todos los dispositivos muestren el status "ONLINE" en el panel de ZeroTier
       - Verifica que puedas hacer ping entre los dispositivos de la red
       - Confirma que Node-RED responda correctamente desde dispositivos remotos

### 🚀 Solución de Problemas Comunes

  - ❌ No se puede acceder a Node-RED
    - Verifica que Node-RED esté ejecutándose en la PC host
    - Confirma que la IP utilizada sea la correcta
    - Asegúrate de que el firewall permita conexiones en el puerto 1880

  - ❌ Dispositivo no aparece en la red
    - Revisa que el dispositivo esté unido a la red correcta
    - Confirma que esté autorizado en el panel de ZeroTier
    - Verifica que ZeroTier esté ejecutándose en el dispositivo

  - ❌ Conexión lenta o inestable
    - Verifica la calidad de tu conexión a internet
    - Confirma que no haya restricciones de red en tu ubicación
    - Considera reiniciar el servicio ZeroTier en caso de problemas persistentes

### ✅ Verificación Final

Una vez completados todos los pasos, deberías poder:

- 🔗 Acceder a Node-RED desde cualquier dispositivo en la red ZeroTier
- 📊 Visualizar dashboards en tiempo real de manera remota
- ⚡ Controlar dispositivos IoT desde ubicaciones externas
- 🔒 Mantener comunicaciones seguras through la VPN