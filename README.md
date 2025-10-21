# NodeRed-ESP32-ESP8266

Tutorial de instalación y configuración de un sistema  de monitoreo de datos usando placasd de desarrollo ESP8266 y ESP32, los datos de los sensores se transmiten a un servidor MQTT y son leidos por NodeRed instalado de manera Local, los datos en NodeRed se almacenan en una base  de datos y se procesan para ser consultados y/o graficados.

- [NodeRed-ESP32-ESP8266](#nodered-esp32-esp8266)
  - [Configuración del servicio MQTT](#configuración-del-servicio-mqtt)
  - [Programción de las tarjetas de desarrollo](#programción-de-las-tarjetas-de-desarrollo)
    - [ESP8266 - Versión 1: Sin autenticación TLS](#esp8266---versión-1-sin-autenticación-tls)
      - [Circuito de conexión](#diagrama-de-conexión)
      - [Librerias usadas](#librerias-usadas)
      - [defines.h](#definesh)
      - [Confuguración Wifi](#confuguración-wifi)
      - [Configuración de sensores](#configuración-de-sensores)
      - [Configuración MQTT](#configuración-mqtt)
      - [Setup y Loop](#setup-y-loop)
    - [ESP32 - Versión 1: Sin autenticación](#esp32---versión-1-sin-autenticación)
      - [Circuito de conexión](#circuito-de-conexión)
      - [Descripción General](#descripción-general)
      - [Configuración de Hardware](#configuración-de-hardware)
      - [Librerías Incluidas](#librerías-incluidas)
      - [Configuración WiFi](#configuración-wifi)
      - [Configuración MQTT Seguro](#configuración-mqtt-seguro)
      - [Función Callback MQTT](#función-callback-mqtt)
      - [Función Setup()](#función-setup)
      - [Función Loop()](#funci)
      - [Lectura y Publicación de Sensores](#️lectura-y-publicación-de-sensores)
      - [Control de Relevadores](#control-de-relevadores)
      - [Reconexión MQTT](#reconexión-mqtt)
  - [NodeRed](#nodered)
    - [Instalar Node.js](#instalar-nodejs)
    - [Instalar NodeRed](#instalar-nodered)
    - [Ejecuar NodeRed](#ejecuar-nodered)


## Configuración del servicio MQTT

- Se usará como servidor MQTT el broker [EMQX Cloud](https://www.emqx.com/en/cloud) que en su versión gratuita permite  hasta 1000 conexiones (1000 dispositivos conectados) y sin límite de tráico de datos. Para usarlo basta con registarse en la [página del broker](https://www.emqx.com/en/cloud)

- Una vez creada la cuenta, al ingresar se abrirá la consola y deberemos crear un nuevo proyecto

  ![Pantalla de consola](./img/F1.png)

- Una vez creado el proyecto, creamos un nuevo despliegue
 
  ![Despligue](./img/F2.png)
  ![Despligue2](./img/F3.png)

- Damos clic en el broker creado

  ![Broker](./img/F4.png)

- Dentro de la información del broker debemos guardar la referente al puerto, address, y bajar el certificado TLS
  
  ![Info broker](./img/F5.png)

- Ahora se deben crear las credenciales de acceso, mediante la opción autenticación del menu Control de acceso, agregamos un nuevo usuario y su contraseña
  ![Info broker](./img/F6.png)

## Programción de las tarjetas de desarrollo

Para la programación de las tarjetas de desarrollo se usa el IDE VSCODE, con la extensión PlatforIO. A continuación se presentan las partes m;as importantes del código, el código completo se encuentra en la [src](NodeRedESP_Codigo\src) del proyecto.

### ESP8266 - Versión 1: Sin autenticación

#### Diagrama de conexión

![Diagrama de conexión](/img/ESP8266_conexion.png)

El nombre del archivo es: [main_esp8266v1](NodeRedESP_Codigo/src/main_esp8266v1.cpp), haciendo referencia a que es la version 1 de dicho archivo.

#### Librerias usadas

```c
#include <Arduino.h>  // Librría necesaria para compilar programas de Arduino en PlatforIO
#include "defines.h"  // Libreía para defnir los macros para la impresión informacion en consola en modo DEBUG
#include <ESP8266WiFi.h>  // Necesaria para la conexión WiFI  de la ESP8266
#include <WiFiClientSecure.h> // Para la autenticación de las conexiones con el servidor MQTT
#include <PubSubClient.h> // Para publicar y recibir mensajes usando el protocolo MQTT
#include <DHT.h>  // Libreía para el sensor DHT11/DHT22
```

#### defines.h

La librería [defines.h](NodeRedESP_Codigo\include) es un macro que sustituye los Serial.print() y Serial.println() por DEBUG() y DEBUGLN() que solo se activarán si el modo debug esta activado, este se activa como una **build_flags = -DDEBUG_BUILD** en el archivo [platformio.ini](NodeRedESP_Codigo\platformio.ini).

```c
#pragma once

// 🛠️ Modo de depuración: se activa si build_type = debug en platformio.ini
#ifdef DEBUG_BUILD
  #define DEBUG(x)    Serial.print(x)
  #define DEBUGLN(x)  Serial.println(x)
#else
  #define DEBUG(x)
  #define DEBUGLN(x)
#endif
```
#### Confuguración Wifi

Definimos el SSID y contraseña de la red, si es una red abiuerta solo se debe definir el SSID. Estos se pasan como parámetros a la funcion **Wifi.begin(ssid,pasword)** dentro de **void setup_wifi()**, que se encarga de conectar la ESP8266 a la red Wifi.

```c
// 📶 WiFi
const char* ssid = "nombre_de_la_red";
const char* password = "contraseña";
```

```c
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
```


#### Configuración de sensores

Se definen los pines para el sensor DHT11 y se inicializa el sensor

```c
// 🌡️ DHT11
#define DHTPIN D4
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);
```

#### Configuración MQTT

Primero se deben definir las credenciales de acceso al servidor MQTT, para ello debemos copiar los datos obtenidosa en el paso [Configuración del servicio MQTT](#configuración-del-servicio-mqtt)
```c
// 🌐 EMQX Cloud (solo TLS)
const char* mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;
const char* mqtt_user = "ROOT";
const char* mqtt_pass = "r00t";
```

Despues se especifica el tipo  de conexión con el servidor MQTT en este caso será una conexón segura tipo TLS (sin cifrado), y se crea el cliente que se conectará con el servidor MQTT.

```c
// 🔐 MQTT con TLS
WiFiClientSecure espClient;
PubSubClient client(espClient);
```
La función **reconnect()** implementa un bucle de reconexión al broker MQTT EMQX en caso de que el cliente no esté conectado. Intenta establecer la conexión usando un clientId, usuario y contraseña definidos, mostrando mensajes de depuración para indicar el estado. Si la conexión falla, imprime el código de error y espera 5 segundos antes de reintentar, asegurando persistencia en la conexión para mantener la comunicación activa en sistemas IoT.


```c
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
```

#### Setup y Loop

La función **setup()** inicializa los componentes esenciales del sistema al arrancar el dispositivo. Configura la comunicación serial a 115200 baudios, activa el sensor DHT para lectura de temperatura y humedad, establece la conexión WiFi mediante **setup_wifi()**, y configura el cliente MQTT para comunicarse con el broker en la dirección y puerto especificados. Además, desactiva la validación de certificados TLS con **espClient.setInsecure()**, lo cual permite conexiones seguras sin verificar la autenticidad del servidor—útil para pruebas, pero no recomendable en producción.

```c
void setup() {
  Serial.begin(115200);  // ✅ Velocidad estándar
  dht.begin();
  setup_wifi();

  // ⚠️ Aceptar certificado sin validación (solo para pruebas)
  espClient.setInsecure();

  client.setServer(mqtt_server, mqtt_port);
}
```
La función **loop()** mantiene activa la comunicación MQTT y publica lecturas periódicas del sensor DHT11. Si el cliente MQTT no está conectado, invoca **reconnect()** para restablecer la conexión. Luego, lee la temperatura y humedad, verifica que los valores sean válidos, y los publica en los temas correspondientes usando **client.publish()**. También imprime los datos por el puerto serial para monitoreo local. Si ocurre un error en la lectura del sensor, muestra un mensaje de advertencia. El ciclo se repite cada 5 segundos, asegurando actualizaciones constantes.

```c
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
```

### ESP32 - Versión 1: Sin autenticación 

#### Circuito de conexión

![Circuito de conexión](/img/ESP32_conexion.png)

#### Descripción General
Este código implementa un sistema IoT con ESP32 que:
- Monitorea temperatura y humedad (DHT11)
- Controla 2 relevadores mediante MQTT
- Se conecta via WiFi con seguridad TLS
- Publica datos periódicamente

#### 🔧 Configuración de Hardware
**Pines Utilizados:**
```cpp
#define DHTPIN 23      // Sensor DHT11
#define DHTTYPE DHT11  // Tipo de sensor
#define RELE1 14       // Relevador 1
#define RELE2 33       // Relevador 2
```

**Conexiones:**

- DHT11: Pin 23 (+5V, GND, Data)
- Relevador 1: Pin 14
- Relevador 2: Pin 33

#### Librerías Incluidas
```cpp
#include <Arduino.h>        // Framework Arduino
#include <WiFi.h>           // Conexión WiFi
#include <WiFiClientSecure.h> // Cliente seguro TLS
#include <PubSubClient.h>   // Cliente MQTT
#include <DHT.h>           // Sensor DHT11
```
#### Configuración WiFi
```cpp
const char* ssid = "kalli";
const char* password = "manchoas";
```

**Función setup_wifi():**

  - Intenta conexión a la red WiFi
  - Muestra progreso con puntos "."
  - Al conectar, muestra IP asignada
#### Configuración MQTT Seguro
```cpp
const char* mqtt_server = "eac1f1f7.ala.us-east-1.emqxsl.com";
const int mqtt_port = 8883;  // Puerto seguro TLS
const char* mqtt_user = "ROOT";
const char* mqtt_pass = "r00t";
```
**Características:**
  - Puerto 8883: Comunicación encriptada TLS
  - *setInsecure()*: Sin verificación de certificado (no recomendado para producción)

#### Función Callback MQTT
  - Mecanismo de Recepción:
  ```cpp
  void callback(char* topic, byte* payload, unsigned int length) {
  String msg;
  for (int i = 0; i < length; i++) msg += (char)payload[i];
  ```
**Comandos Soportados:**

| Comando | Acción | Pin   |
|:-------|:-----:|:--------:|
| RELAY1_ON   | Activa Relevador 1   | GPIO 14   |
| RELAY1_OFF |	Desactiva Relevador 1|	GPIO 14|
| RELAY2_ON |	Activa Relevador 2|	GPIO 33|
| RELAY2_OFF |	Desactiva Relevador 2|	GPIO 33|


#### Función Setup()
Secuencia de Inicialización:
  - Serial: 115200 bauds
  - GPIO: Configura pines de relevadores como salidas
  - DHT11: Inicia sensor
  - WiFi: Conexión a red
  - MQTT: Configura cliente seguro y callback

```cpp
void setup() {
  Serial.begin(115200);
  pinMode(RELE1, OUTPUT);
  pinMode(RELE2, OUTPUT);
  digitalWrite(RELE1, LOW);  // Estado inicial OFF
  digitalWrite(RELE2, LOW);
  dht.begin();
  setup_wifi();
  // ... resto de configuración
}
```

#### Función Loop()
**Lógica Principal:**
```cpp
void loop() {
  if (!client.connected()) reconnect();  // Reconexión MQTT
  client.loop();  // Procesa mensajes entrantes
  
  // Publicación periódica cada 5 segundos
  if (now - lastPublish > publishInterval) {
    // Leer y publicar sensores
  }
}
```

#### Lectura y Publicación de Sensores
**Proceso de Lectura:**
```cpp
float h = dht.readHumidity();
float t = dht.readTemperature();

if (!isnan(h) && !isnan(t)) {
  // Publica en tópicos:
  // - [TOPIC_PREFIX]/temperatura
  // - [TOPIC_PREFIX]/humedad
}
```

**Características:**

  - Intervalo: 5 segundos (5000 ms)
  - Validación: Verifica lecturas válidas con isnan()
  - Retención: Mensajes MQTT retenidos (true en publish)
#### Control de Relevadores

**Estados Lógicos:**
```cpp
digitalWrite(RELE1, HIGH);  // ACTIVADO
digitalWrite(RELE1, LOW);   // DESACTIVADO
```

#### Reconexión MQTT

**Proceso de Reconexión:**
```cpp
void reconnect() {
  while (!client.connected()) {
    String clientId = String(CLIENT_ID);
    if (client.connect(clientId.c_str(), mqtt_user, mqtt_pass)) {
      // Reconexión exitosa
      client.subscribe((String(TOPIC_PREFIX) + "/rele").c_str());
    } else {
      // Espera 5 segundos antes de reintentar
      delay(5000);
    }
  }
}
```

## NodeRed

### Instalar Node.js

- Descargar la ultima versión disponible del sistema para el sistema operativo de la página: [Node.js](https://nodejs.org/en/download)
    - Debe instalarse con permisos de administrador
- Una vez instalado abrir el CMD o PowerShell  con permisos de administrador y ejecutar el siguiente código

    ```
    node --version; npm --version
    ```

    Debe regresar algo como:

    ```
    v22.20.0
    10.9.3
    ```

## Instalar NodeRed

- Ejecuta el siguente  comando:

  ```
  npm install -g --unsafe-perm node-red
  ```

## Ejecuar NodeRed

- En la terminal o PowerShell escribir el comando:
  ```
  node-red
  ```
- La terminal devolverá la direccióon y puerto para la interfaz gráfica ene el navegador

  ```
  10 Oct 09:23:08 - [info] Server now running at http://127.0.0.1:1880/
  10 Oct 09:23:08 - [warn] Encrypted credentials not found
  10 Oct 09:23:08 - [info] Starting flows
  10 Oct 09:23:08 - [info] Started flows
  ```
- En un navegador escribir la dirección y puerto como se muestra
  ```
  http://127.0.0.1:1880/
  ```
## Configuración de la interfaz gráfica en NodeRed

El desarrollo de la interfáz se muestra en la figura. Se explicará la función y programación de cada uno de los nodos. El flujo completo en formato *JSON* se encuentra en la carpeta [NodeRed](NodeRed). 

![Flujo NodeRed](/img/F7.png)

### Formato a los mensajes entrantes de MQTT

Para realizar pruebas sin necesidad de conectar un flujo de datos desde MQTT, podemos usar el nodo **inject** anidado a un nodo función que nos permite generar datos aleatorios. La salida de la función random se debe conectar a el nodo *change* set msg.payload. Si se usa el tráfico generado por el servidor MQTT esos dos nodos deben desconectarse del flujo.

![Flujo inject](/img/F8.png)

**Nodo inject**

Se configura el *topic* y el *payload* como se muestra en la figura. Además del tiempo de repetición de los mensajes.

![Nodo inject](/img/F9.png)

**Nodo function random**

Genera un numero aleatorio entre 0 y 100

![funtion random](/img/F10.png)

Código:
```javascript
msg.payload = Math.round(Math.random()*100*100)/100;
return msg;
```

**Nodo mqtt In**

Permite recibir mensajes desde un broker MQTT. Se suscribe a un tema específico y emite los datos entrantes como mensajes en el flujo. A continuación se muestran las pantallas de configuración. Los datos del servidor, puerto, certificado CA y credenciales de acceso son los que se obtienen en [Configuración del servicion MQTT](#configuración-del-servicio-mqtt)

![Nodo mqtt IN](/img/F11.png)
![Nodo mqtt IN](/img/F12.png)
![Nodo mqtt IN](/img/F13.png)
![Nodo mqtt IN](/img/F14.png)
![Nodo mqtt IN](/img/F15.png)

**Nodo set msg.payload**

Es un nodo *function* configurado como se muestra en la imagen. La función de este nodo es formar una mensaje en formato *JSON* con el mensaje obtenido del servidor MQTT. El mensaje *JSON* formado es de la forma {"temperatura/humedad":dato obtenido}

![Nodo set msg.payload](/img/F16.png)

*Código*
```javascript
{"temperatura":msg.payload}
```
```javascript
{"humedad":msg.payload}
```
 
**Nodo join 2+**

Permite combinar múltiples mensajes en uno solo, útil para agrupar datos, sincronizar flujos o construir objetos complejos. En este caso se combinan los mensajes de temperatura y humedad de cada disposito en un solo mensaje.

![Nodo join 2+](/img/F17.png)

**Nodo Set Device**

Es un nodo función que añade el Dispostivo del que proviene el mensaje al flujo.

![Nodo Set Device](/img/F18.png)
*Código:*
```javascript
msg.device = "A" // Reemplazar por A, B o C según sea el caso
return msg;
```
### Gráficas en tiempo real

Una vez que hemos dado formato a los datos podemos obtener gráficos en tiempo real de los diferentes dispositivos y sensores conectados a ellos. Para ello la interfaz permite seleccionar el dispositivo del que se quiere ver la información tanto de temperatura y humedad, si se requiere tener más indicadores basta con replicar los nodos asociados a la interfáz. Para poder crear el **dashboard** es necesario instañar desde el menú de Node-Red->Manage Palette el paquete ***node-red-dashboard***, además para los indicadores mostrados se usó el paquete ***node-red-contrib-ui-artless-gauge***.

![Grafica Tiempo Real](/img/F20.png)
![Grafica Tiempo Real](/img/F19.png)

**Nodo dropdown**

El nodo *dropdown* en Node-RED crea un menú desplegable en el dashboard para que el usuario seleccione una opción. Envía el valor elegido como mensaje, útil para controlar flujos o configurar parámetros de forma interactiva. *Nota: El Grupo debe ser creado [Controles] Temperatura/Humedad.*

![Nodo dropdown](/img/F21.png)

**Nodo change**

El nodo *change* de Node-RED permite modificar el contenido de los mensajes que pasan por el flujo. Puedes establecer, mover, borrar o reemplazar valores en propiedades específicas del mensaje (msg), útil para transformar datos sin escribir código. En este caso crea un mensaje a partir de la selección del dispositivo.

![Nodo change](/img/F22.png)

**Nodo function**

Este nodo función compara el dispositivo seleccionado con el flujo de datos principal, para hacer un "filtado" y dejar pasar solo los datos del dispositivo seleccionado.

![Nodo function](/img/F23.png)

*Código:*
```javascript
let seleccionado = flow.get("deviceSeleccionado");
if (msg.device === seleccionado) {
    return msg;
}
return null;
```
**Nodo artless-gauge**

Por último debemos configurar la gráfica que se mostrará, para ellos usaremos el nodo *artless-gauge*.

![Nodo artless-gauge](/img/F24.png)

### Base de datos

Para poder crear una base de datos en Node-Red primero es necesario instalar algún programa de base de datos en la PC, en este caso se instala [MariaDB](https://mariadb.org/download/?t=mariadb&p=mariadb&r=12.0.2&os=windows&cpu=x86_64&pkg=msi&mirror=accretive). Durante el proceso de instalación se pedira crear una usuario y contraseña (credenciales de acceso a la base de datos).

#### Crear la base de datos 

Una vez instalado MariaDB, accedemos a la terminal de MariaDB.

![MariaDB](/img/F25.png)

En la terminal pondremos los siguientes comandos:

```bash
mysql -u root -p
```
Creamos la base de datos
```sql
CREATE DATABASE nombre_de_la_base;
```
Definimo la base de datos creada como la base activa
```sql
USE sensores;
```
Creamos una nueva tabla dentro de la base de datos, aquí se alojaran los datos de los sensores. Tendrá 5 columans | ID | Dispositivo | Temperatura | Humedad | Fecha |
```sql
CREATE TABLE datos (id INT AUTO_INCREMENT PRIMARY KEY, dispositivo VARCHAR(10), temperatura FLOAT, humedad FLOAT, timestamp BIGINT );
```
Comprobamos que la tabla se creo de manera correcta
```sql
SELECT * FROM datos;
```
#### Insertar datos en la base de datos

Para insertar los datos de los sensores en la base de datos se usa un nodo función conectado directamente a la base de datos

![insertar datos](/img/F26.png)

**Nodo function**

![insertar datos](/img/F27.png)

*Código:*

```javascript
msg.topic = "INSERT INTO datos (dispositivo, temperatura, humedad, timestamp) VALUES (?, ?, ?, ?)";
msg.payload = [msg.device, msg.payload.temperatura, msg.payload.humedad, Date.now()];
return msg;
```

**Nodo mysql**

![base de datos](/img/F28.png)
![base de datos](/img/F29.png)

#### Gráfica de historial

Se crea un nuevo *dashboard* en el cual el usuario podrá seleccionar el **dispositivo**, **sensor**, **fecha de inicio** y **fecha de fin**, para obtener una gráfica de los sensores. Además de dos botones uno para realizar la consulta con los datos especificados y otro mas para borrar la gráfica.

![historial](/img/F30.png)

**Nodos dropdown**
Estos nodos permiten seleccionar el dispositivo y sensor para la gráfica

![historial](/img/F31.png)

Los dos nodos deben pertenecer a un nuevo grupo llamado [Histórico] Filtros, para ponerlos en un nuevo dashboard

![historial](/img/F32.png)
![historial](/img/F33.png)

**Nodos function**

Los nodos *function 7* y *function 8*, convierten la selección del usuario a un objeto-mensaje. Los nodos *Fecha Inicio* y *Fecha Fin* convierten las fechas ingresadas por el usuario a formato UNIX ya que la tabla de la base de datos usa formato UNIX en la columna *timestamp*.

![historial](/img/F34.png)

*Código:*
```javascript
flow.set("device", msg.payload);
return null;
```
![historial](/img/F35.png)

*Código:*
```javascript
flow.set("sensor", msg.payload);
return null;
```

![historial](/img/F36.png)

*Código:*
```javascript
flow.set("fechaInicio", new Date(msg.payload).getTime());
return null;
```
![historial](/img/F37.png)

*Código:*
```javascript
flow.set("fechaFin", new Date(msg.payload).getTime());
return null;

```

**Nodo join 4+**

Crea un mensaje uniendo los datos ingresados por el usuario para despues poder crear en mensaje de consulta

![historial](/img/F38.png)

**Nodo Limpiar payload**

Es un nodo *function* que limpia los datos del mensaje para quitar datos innecesarios.

![historial](/img/F39.png)

*Código:*
```javascript
delete msg.payload;
return msg;
```

**Nodo function 4***

Se encarga de crear el mensaje de consulta en formato *sql* para realizar la consulta a la base de datos.

![historial](/img/F40.png)

*Código:*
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
**Nodo Consulta**

Es un nodo tipo *button*, que como su nombre lo indica crea un boton para disparar una acción, en este caso la consulta a la base de datos.

![historial](/img/F41.png)

**Nodo function 6**

Es un nodo *function* con dos salidas, primero enviará un mensaje para borrar los datos de la gráfica, basicamente la función borrar envía un arreglo vació a la gráfica. Al mismo tiempo se envía un mensaje que activa la consulta de datos a la base.

![historial](/img/F42.png)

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

**Nodo fnction 5**

Esta función permite formatear los datos para que el nodo gráfica pueda interpretarlos correctamente.

![historial](/img/F43.png)

*Código:*

```javascript
let sensor = msg.sensor || flow.get("sensor") || "sensor";

// Si ya está formateado (viene del limpiador), lo dejamos pasar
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

// Si no es nada útil, lo ignoramos
node.warn("msg.payload no es un array válido");
return null;rn [borrar, consulta];
```

**Nodo Gráfica**

En este nodo se configura el tipo de gráfica y los parámetros asociados a ella

![historial](/img/F44.png)

**Nodo Borrar**

Es un nodo tipo *button* que enía un arrgelo vacio de datos a la gráfica para limpiarla.

![historial](/img/F45.png)

#### Control de reelevadores

Para controlar los reelevadores usaremos dos *switch* conectados a un nodo *mqqt out*

![historial](/img/F46.png)

**Nodo switch**

![historial](/img/F47.png)

**Nodo mqtt out**

![historial](/img/F48.png)


## Acceso remoto

En caso de no contar con una IP Pública es posible acceder mediante la creación de una VPN, para ello se usará **ZeroTier**, este servicio en su versión gratuita permite la creación de una VPN con hasta 10 dispositivos. El paso a paso para configurar **ZeroTier** y acceder a Node-Red de manera remota se describe a continuación.

1. **Instalar ZeroTier en la PC con Node-Red**
  
    1.1 Descargar ZeroTier
    - Ve a zerotier.com/download
    - Descarga "ZeroTier One for Windows"
    - Ejecuta el instalador .msi

    1.2 Instalar
      - Sigue el asistente de instalación (todo por defecto)
      - Al final, se abrirá la interfaz de ZeroTier

2. **Crear y configuarar la red en ZeroTier**

    2.1 Crear cuenta y red
    - Ve a my.zerotier.com
    - Regístrate (es gratuito)
    - Haz clic en "Create a Network"
    - Anota el Network ID (ej: 1a2b3c4d5e67890f)

    2.2 Configurar la red
    - En el panel de tu red recién creada:
      - Pestaña "Settings":
        - ✅ Name: "Mi Node-RED" (opcional)
        - ✅ Access Control: "Private" (recomendado)
      - Pestaña "Advanced": 
        - ✅ IPv4 Auto-Assign: Marcar esta opción
    - La red creará automáticamente IPs como 10.147.20.x

3. **Unir la PC a la red**

    3.1 Desde la interfaz gráfica
      - Abre ZeroTier (busca en el menú inicio)
      - Haz clic en "Join Network"
      - Pega el Network ID que anotaste
      - Haz clic en "Join"

    3.2 Desde PowerShell como administrador
    ```bash
    zerotier-cli join [NETWORK_ID]
    ```
    3.3 Autorizar el dispositivo
      - Vuelve a my.zerotier.com
      - En tu red, ve a la pestaña "Members"
      - Encuentra tu PC (aparecerá con checkbox vacío)
      - Marca el checkbox para autorizarlo
      - Anota la IP asignada (ej: 10.147.20.15)

4. **Configurar Node-Red**

    4.1 Verificar configuración Node-RED
      - Asegúrate que Node-RED acepte conexiones externas:
      - Edita settings.js (generalmente en %USERPROFILE%\.node-red\)
      - Busca y configura:
      ```javascript
      javascript
      uiHost: "0.0.0.0",
      uiPort: 1880,
      ```
    4.2 Reiniciar Node-RED
    ```bash
    node-red-stop
    node-red-start
    ```
5. **Configurar sispositivos remotos**
    5.1 En tu laptop/teléfono remoto:
      - Windows/Mac: Descarga e instala ZeroTier
      - Android/iOS: Instala app "ZeroTier One" desde tienda oficial
    5.2 Unir dispositivo a la red:
      - Abre ZeroTier en el dispositivo remoto
      - Join Network → pega el mismo Network ID
      - Autorizar en my.zerotier.com
    5.3 Ver IPs asignadas:
      - En my.zerotier.com → tu red → "Members"
6. **Acceder a Node-Red remotamente**
    6.1 Desde cualquier dispositivo en la red ZeroTier (Reemplaza 10.147.20.15 con la IP de tu PC):
    ```
    http://10.147.20.15:1880
    ```

7. **Configuración adicional de seguridad**
    7.1 Firewall de Windows
      - Abre el puerto 1880 para ZeroTier, desde el powershell:
      ```bash
      New-NetFirewallRule -DisplayName "Node-RED ZeroTier" -Direction Inbound -Protocol TCP -LocalPort 1880 -Action Allow
      ```
      