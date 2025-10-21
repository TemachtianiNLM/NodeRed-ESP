# NodeRed-ESP32-ESP8266

Tutorial de instalación y configuración de un sistema  de monitoreo de datos usando placasd de desarrollo ESP8266 y ESP32, los datos de los sensores se transmiten a un servidor MQTT y son leidos por NodeRed instalado de manera Local, los datos en NodeRed se almacenan en una base  de datos y se procesan para ser consultados y/o graficados.

- [NodeRed-ESP32-ESP8266](#nodered-esp32-esp8266)
  - [Configuración del servicio MQTT](#configuración-del-servicio-mqtt)
  - [Programción de las tarjetas de desarrollo](#programción-de-las-tarjetas-de-desarrollo)
    - [ESP8266 - Versión 1: Sin autenticación TLS](#esp8266---versión-1-sin-autenticación-tls)
      - [Librerias usadas](#librerias-usadas)
      - [defines.h](#definesh)
      - [Confuguración Wifi](#confuguración-wifi)
      - [Configuración de sensores](#configuración-de-sensores)
      - [Configuración MQTT](#configuración-mqtt)
      - [Setup y Loop](#setup-y-loop)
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

### ESP8266 - Versión 1: Sin autenticación TLS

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

#### Gráfica de hsitorial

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






