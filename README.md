# NodeRed-ESP32-ESP8266
Tutorial de instalación de NodeRed en W11, monitoreo con ESP32

## Instalar Node.js

- Descragar la ultima versión disponible del sistema para el sistema ooperativo de la página: [Node.js](https://nodejs.org/en/download)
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

## Servidor MQTT

- Se usará como servidor MQTT el broker [EMQX Cloud](https://www.emqx.com/en/cloud) que en su versión gratuita permite  hasta 1000 conexiones (1000 dispositivos conectados) y sin límite de tráico de datos. Para usarlo basta con registarse en la [página del broker](https://www.emqx.com/en/cloud)

- Una vez creada la cuenta, al ingresar se abrirá la consola y deberemos crear un nuevo proyecto

  ![Pantalla de consola](./img/F1.png)

- Una vez creado el proyecto, creamos un nuevo despliegue
 
  ![Despligue](./img/F2.png)
  ![Despligue2](./img/F3.png)

- Damos clic en el broker creado

  ![Broker](./img/F4.png)
  


