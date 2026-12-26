# Pylontech Battery Monitoring with a Wemos LOLIN D32 (ESP32)

Forked from [irekzielinski/Pylontech-Battery-Monitoring](https://github.com/irekzielinski/Pylontech-Battery-Monitoring)
(based on the ESP8266/D1 mini version by [hidaba](https://github.com/hidaba) and
[HeldvomForst](https://github.com/HeldvomForst)), rewritten for the ESP32.

This project lets you monitor Pylontech **US2000B, US2000C, US3000C and US5000** batteries through their
RS-232 console port and exposes the data over WiFi: a full web interface, MQTT (with Home Assistant
autodiscovery) and OTA firmware updates.

**I ACCEPT NO RESPONSIBILITY FOR ANY DAMAGE CAUSED, PROCEED AT YOUR OWN RISK**

**----Español----**

Bifurcado (fork) de [irekzielinski/Pylontech-Battery-Monitoring](https://github.com/irekzielinski/Pylontech-Battery-Monitoring)
(basado en la versión para ESP8266/D1 mini de [hidaba](https://github.com/hidaba) y
[HeldvomForst](https://github.com/HeldvomForst)), reescrito para el ESP32.

Este proyecto te permite monitorizar baterías Pylontech **US2000B, US2000C, US3000C y US5000** a través de
su puerto de consola RS-232 y expone los datos por WiFi: una interfaz web completa, MQTT (con
autodescubrimiento para Home Assistant) y actualizaciones de firmware por OTA.

**NO ACEPTO NINGUNA RESPONSABILIDAD POR CUALQUIER DAÑO CAUSADO. HAZLO BAJO TU PROPIO RIESGO**

## Purpose / Propósito

Some months ago, one of my US3000C modules began generating Overvoltage alarms to the inverter. I had no
way to see what was happening or which module was the problem. It was somewhat difficult to use the
BatteryView software to identify the module and the issue. So I loaded an ESP32 with the hidaba code and
used my Home Assistant instance to do precise monitoring of the Pylontech stack. This schematic helped a
lot, but I realized that:

- I had two spare CYD screens and a Wemos Lolin D32
- I didn't have much experience with Arduino
- I needed to gain experience in AI-assisted coding.

So adapting the code to the CYD and Lolin D32 would be a good exercise for me to understand the capabilities and
limitations of AI coding, and to get used to AI tools and methodologies. As a result, this project was
created using OpenCode + Gentle AI.

**----Español----**

Hace unos meses, uno de mis módulos US3000C empezó a generar alarmas de sobretensión (Overvoltage) hacia
el inversor. No tenía forma de ver qué estaba pasando ni cuál era el módulo problemático. Encontré que era algo
difícil usar el software BatteryView para identificar el módulo y el problema. Así que cargué un ESP32
con el código de hidaba y usé mi instancia de Home Assistant para hacer un monitoreo preciso de la batería
Pylontech. Este procedimiento ayudó mucho, pero me di cuenta de que:

- Tenía dos pantallas CYD de sobra y una Wemos Lolin D32
- No tenía nada de experiencia con Arduino
- Necesitaba ganar experiencia en programación asistida por IA.

Así que adaptar el código al CYD y a la Lolin D32 sería un buen ejercicio para entender las capacidades y limitaciones de
la programación con IA, así como para acostumbrarme a las herramientas y metodologías de IA. Como resultado,
este proyecto se creó usando OpenCode + Gentle AI.

## Features / Características

* Low cost (around 20–30 $ in total).
* Web interface (single-page app served from SPIFFS) with pages for:
  * **Dashboard** — stack/module overview: SOC, voltage, current, power, temperature, Max Delta
  * **Modules** — per-module data (PWR/BAT/STAT)
  * **Health** — module health and statistics, including today's cell stats
  * **Battery data** — configure the PWR parser fields (display name, factor, unit), MQTT topics and the temperature unit
  * **Cells** — individual cell voltages plus today's min/max/delta per module
  * **Statistics** — STAT polling configuration (interval, MQTT topic) and battery statistics
  * **Settings** — WiFi scan/connect (DHCP or static IP), NTP/timezone, MQTT
  * **Log** — device log viewer
  * **File manager** — upload/delete files on SPIFFS
  * **Console** — send raw console commands and read the response over WiFi (no PC needed)
  * **Frame Dump** — inspect raw protocol frames
  * **Update** — OTA firmware upload + storage information
* MQTT support:
  * Publishes SOC, voltage, current, temperature, state, cell data, statistics, …
  * Home Assistant autodiscovery (per-module and per-cell topics)
* Remote monitoring — shares the battery data over WiFi through a public read-only JSON API, so that a
  CYD without battery (client mode) can show them on its display
* Flash new firmware over WiFi (OTA) — no need to disconnect from the battery
* English/Spanish web interface, selected at runtime
* Easy to modify code using Arduino IDE
* Scheduled automatic reboot and double-buffered, 2-core FreeRTOS architecture

**----Español----**

* Bajo costo (unos 20–30 € en total).
* Interfaz web (servida desde SPIFFS) con páginas para:
  * **Dashboard** — resumen de la batería y del dispositivo: SOC, tensión, corriente, potencia, temperatura, Delta máximo
  * **Modules** — datos por módulo (PWR/BAT/STAT)
  * **Health** — salud y estadísticas de los módulos, incluidos los datos de hoy para las celdas
  * **Battery data** — configura MQTT para los campos del parser PWR (nombre mostrado, factor, unidad), los topics MQTT y la unidad de temperatura
  * **Cells** — configura MQTT para tensiones de cada celda más el mínimo/máximo/delta de hoy por módulo
  * **Statistics** — configura MQTT para el muestreo STAT (intervalo, topic MQTT) y estadísticas de la batería
  * **Settings** — escaneo/conexión WiFi (DHCP o IP estática), NTP/zona horaria, activación MQTT
  * **Log** — visor del registro del dispositivo
  * **File manager** — sube/borra archivos en SPIFFS
  * **Console** — envía comandos crudos a la consola y lee la respuesta por WiFi (sin PC)
  * **Frame Dump** — inspecciona las tramas crudas del protocolo
  * **Update** — actualización de firmware por OTA + información de almacenamiento
* Soporte MQTT:
  * Publica SOC, tensión, corriente, temperatura, estado, datos de celdas, estadísticas, …
  * Autodescubrimiento para Home Assistant (topics por módulo y por celda)
* Monitorización remota — comparte los datos de la batería por WiFi mediante una API JSON pública y de
  solo lectura, para que una CYD sin batería (modo cliente) los muestre en su pantalla
* Actualiza el firmware por WiFi (OTA) — sin necesidad de desconectar de la batería
* Interfaz web en inglés/español, seleccionable en tiempo de ejecución
* Código fácil de modificar con el Arduino IDE
* Reinicio automático programado y arquitectura FreeRTOS de 2 núcleos con doble búfer

## Images / Imágenes

Main dashboard page / Página principal (Dashboard)
![Dashboard](docs/images/dashboard.png)

Modules details page / Página de detalles de módulos
![Modules page](docs/images/modules.png)

Health details page / Página de detalles de Health
![Health page](docs/images/health.png)

Console page / Página de consola
![Battery console](docs/images/console.png)

## Hardware needed / Hardware necesario

* **LOLIN D32** (ESP32, 4 MB of flash). It has no Boot button: see *Boot button* below.
* **MAX3232 / SP3232 RS-232 level converter** — the Pylontech console is RS-232 levels, **not 3V3**.
  Power it from the board's **3V3 rail** (not from a GPIO) and keep the 5 × 0.1 µF charge-pump caps.
* **US2000B:** cable with an RJ11 connector (some RJ11 cables have only two wires — make sure you get
  one with all four wires present).
* **US2000C / US3000C / US5000:** cable with an RJ45 connector (see below).
* A USB power supply.

**----Español----**

* **LOLIN D32** (ESP32, 4 MB de flash). No tiene botón Boot: consulta *Botón de arranque* más abajo.
* **Conversor de niveles RS-232 MAX3232 / SP3232** — la consola Pylontech usa niveles RS-232, **no 3V3**.
  Aliméntalo desde el **riel de 3V3** de la placa (no desde un GPIO) y conserva los 5 capacitores de
  carga de 0.1 µF.
* **US2000B:** cable con conector RJ11 (algunos cables RJ11 traen solo dos hilos — asegúrate de conseguir
  uno con los cuatro hilos presentes).
* **US2000C / US3000C / US5000:** cable con conector RJ45 (ver abajo).
* Una fuente de alimentación USB.

## Wiring / Cableado

Battery console (pins defined by `BAT_RX_PIN` / `BAT_TX_PIN` in
`PylontechMonitoring/py_uart.h`):

* ESP **GPIO16** (RX) ← `R1OUT`
* ESP **GPIO17** (TX) → `T1IN`
* Level converter powered from **3V3**, GND common with the battery

US2000C/US3000C/US5000 use an RJ45 plug (same schematic, different plug):

* RJ45 pin 3 (white-green) = `R1IN`
* RJ45 pin 6 (green)       = `T1OUT`
* RJ45 pin 8 (brown)       = `GND`

![image](https://user-images.githubusercontent.com/19826327/146428324-29e3f9bf-6cc3-415c-9d60-fa5ee3d65613.png)

> Do **not** use GPIO1/GPIO3 (shared with the onboard USB-UART).

**----Español----**

Consola de la batería (pines definidos por `BAT_RX_PIN` / `BAT_TX_PIN` en
`PylontechMonitoring/py_uart.h`):

* ESP **GPIO16** (RX) ← `R1OUT`
* ESP **GPIO17** (TX) → `T1IN`
* Conversor de niveles alimentado desde **3V3**, GND común con la batería

Los US2000C/US3000C/US5000 usan un conector RJ45 (mismo esquema, distinto conector):

* RJ45 pin 3 (blanco-verde) = `R1IN`
* RJ45 pin 6 (verde)        = `T1OUT`
* RJ45 pin 8 (marrón)       = `GND`

> **No** uses GPIO1/GPIO3 (están compartidos con el USB-UART de la placa).

## Getting started / Primeros pasos

1. Install the [Arduino IDE](https://www.arduino.cc/en/software) plus the ESP32 board support.
2. Copy the contents of the
   [PylontechMonitoring/libraries](PylontechMonitoring/libraries) subdirectory into your
   [Arduino IDE libraries folder](https://forum.arduino.cc/index.php?topic=88380.0).
3. Open [PylontechMonitoring/PylontechMonitoring.ino](PylontechMonitoring/PylontechMonitoring.ino) and
   select the board **LOLIN D32**.
4. Select the partition scheme **`partitions/pylontech_ota_spiffs.csv`** (dual OTA + 512 KB SPIFFS),
   located in [`PylontechMonitoring/partitions`](PylontechMonitoring/partitions).
5. Flash and power the ESP32 via USB.
6. Connect to the WiFi AP `pylontech-xxxx` (the last four digits of the MAC address), browse `192.168.4.1/filemanager` and upload **all** files
   from the [`PylontechMonitoring/data`](PylontechMonitoring/data) folder to SPIFFS.
7. Connect the ESP32 to the MAX3232, the MAX3232 to the RJ11/RJ45 console plug (all three lines),
   and the plug into the battery's serial/console port (the master battery if you have several).
8. Browse `http://192.168.4.1` → *Settings* → scan for WiFi and connect to your network.
   The AP switches off ~30 s after connecting (after a refresh you can see the ESP's IP address).
   The AP is open by default; you can protect it with a password in *Settings* → *Access point (AP)*.
   A WiFi reset keeps that password; only a factory reset removes it.
9. Optional: configure MQTT on the *Settings* page. `MQTT` = topic prefix, `Send` = Home Assistant
   autodiscovery. Use the *Console* page to talk to the battery directly.

Configuration pages and values are password protected. Default values are:

* user → `admin`
* pass → `12345`

*Settings* shows a warning until you change it. New passwords need 8 to 20 letters or digits.

**Careful with OTA:** only flash the `.bin` produced by a fresh build (see below). Never flash an old
artifact left over from a previous build — it silently downgrades the device.

**Arduino IDE over WiFi (ArduinoOTA):** off by default. Switch it on in *Update*; the IDE then asks for
the config password. Turn it off when you finish.

**----Español----**

1. Instala el [Arduino IDE](https://www.arduino.cc/en/software) más el soporte para placas ESP32.
2. Copia el contenido del subdirectorio
   [PylontechMonitoring/libraries](PylontechMonitoring/libraries) dentro de tu
   [carpeta de librerías del Arduino IDE](https://forum.arduino.cc/index.php?topic=88380.0).
3. Abre [PylontechMonitoring/PylontechMonitoring.ino](PylontechMonitoring/PylontechMonitoring.ino) y
   selecciona la placa **LOLIN D32**.
4. Selecciona el esquema de particiones **`partitions/pylontech_ota_spiffs.csv`** (OTA dual + 512 KB de
   SPIFFS), ubicado en [`PylontechMonitoring/partitions`](PylontechMonitoring/partitions).
5. Flashea y alimenta el ESP32 por USB.
6. Conéctate al AP WiFi `pylontech-xxxx` (los cuatro últimos dígitos de la dirección MAC), entra a `192.168.4.1/filemanager` y sube **todos** los archivos
   de la carpeta [`PylontechMonitoring/data`](PylontechMonitoring/data) a SPIFFS.
7. Conecta el ESP32 al MAX3232, el MAX3232 al conector RJ11/RJ45 de consola (las tres líneas) y el
   conector al puerto serie/consola de la batería (la batería maestra si tienes varias).
8. Entra a `http://192.168.4.1` → *Settings* → escanea y conéctate a tu red.
   El AP se apaga ~30 s después de conectar (tras refrescar puedes ver la IP del ESP).
   El AP es abierto por defecto; puedes protegerlo con contraseña en *Settings* → *Punto de acceso (AP)*.
   El reset de WiFi conserva esa contraseña; solo el reset de fábrica la elimina.
9. Opcional: configura MQTT en la página *Settings*. `MQTT` = prefijo del topic, `Send` =
   autodescubrimiento para Home Assistant. Usa la página *Console* para hablar directamente con la batería.

Las páginas y valores de configuración están protegidos por contraseña. Los valores por defecto son:

* usuario → `admin`
* contraseña → `12345`

*Settings* muestra un aviso hasta que la cambies. Las nuevas deben tener de 8 a 20 letras o números.

**Cuidado con el OTA:** flashea solo el `.bin` producido por una compilación reciente (ver abajo). Nunca
flashees un artefacto viejo de una compilación anterior — degrada el dispositivo.

**IDE de Arduino por WiFi (ArduinoOTA):** desactivado de forma predeterminada. Actívalo en *Update*; el
IDE pedirá la contraseña de configuración. Desactívalo cuando termines.

### Build from the command line (arduino-cli) / Compilar desde la línea de comandos (arduino-cli)

```bash
arduino-cli compile --fqbn esp32:esp32:d32:PartitionScheme=min_spiffs \
  --libraries PylontechMonitoring/libraries \
  PylontechMonitoring
```

The image lands in `~/.cache/arduino/sketches/<hash>/PylontechMonitoring.ino.bin`. Upload it through
the web UI (*Update* page) or via `POST /api/ota`.

**----Español----**

La imagen resultante queda en `~/.cache/arduino/sketches/<hash>/PylontechMonitoring.ino.bin`. Súbela a
través de la interfaz web (página *Update*) o vía `POST /api/ota`.

## Boot button / Botón de arranque

The LOLIN D32 has no Boot button: connecting **GPIO0 to GND** does the same. Do it while the device is
running; during a reset, it starts the flashing mode.

La LOLIN D32 no tiene botón Boot: conectar **GPIO0 a GND** hace lo mismo. Hazlo con el dispositivo en
marcha; durante un reinicio, arranca el modo de carga de firmware.

| Action | Effect |
| --- | --- |
| 1× short press | Enable a temporary WiFi AP (5 min, AP+STA — your home WiFi stays connected) |
| ≥5 s hold | Reset WiFi credentials (drops to AP only) |
| 5× short press | Reset WiFi credentials (same as above)|
| 15 s hold | Factory reset (clears all NVS + reboot) |

| Acción | Efecto |
| --- | --- |
| 1 pulsación corta | Activa un AP WiFi temporal (5 min, AP+STA — tu WiFi de casa sigue conectada) |
| Mantener ≥5 s | Resetea las credenciales WiFi (cae a modo AP únicamente) |
| 5 pulsaciones cortas | Resetea las credenciales WiFi (igual que el anterior)|
| Mantener 15 s | Restablecimiento de fábrica (borra toda la NVS + reinicio) |

## Configuration / Configuración

Everything is stored in **ESP32 NVS** (no config files) and edited from the web UI:

* `config` namespace — WiFi, MQTT, NTP, device settings
* `battery_pwr` / `battery_bat` / `battery_stat` — polling intervals, enabled flags, field configs
* `remote` — remote monitoring (server mode)

The scheduler polls the battery (`pwr` / `bat` / `stat`) at configurable intervals (defaults: 60 s /
5 min / 30 min). BAT and STAT parsers can be enabled/disabled individually.

**----Español----**

Todo se guarda en la **NVS del ESP32** (sin archivos de configuración) y se edita desde la interfaz web:

* namespace `config` — WiFi, MQTT, NTP, ajustes del dispositivo
* `battery_pwr` / `battery_bat` / `battery_stat` — intervalos de sondeo, flags de habilitación, configuración de campos
* `remote` — monitorización remota (modo servidor)

El planificador interroga la batería (`pwr` / `bat` / `stat`) a intervalos configurables (por defecto:
60 s / 5 min / 30 min). Los parsers BAT y STAT se pueden habilitar/deshabilitar individualmente.

## Remote monitoring / Monitorización remota

The device can share its battery data with other devices of the network, for example a CYD in client
mode, which shows them on its display without being connected to the battery.

* **Configuration**: Settings page → *Remote monitoring* → *Server mode* (off by default).
* **Data API (public, no authentication)**: `GET /api/remote/data` returns the current snapshot —
  stack SOC/status/voltage/current/temperature, per-module values and cell min/max/delta, event count.
  Add `?module=N` to also receive that module's individual cell voltages and today's min/max/delta
  extremes. The endpoint keeps no state between requests, so several clients can poll it concurrently.

**----Español----**

El dispositivo puede compartir los datos de la batería con otros de la red, por ejemplo una CYD en modo
cliente, que los muestra en su pantalla sin estar conectada a la batería.

* **Configuración**: página Settings → *Monitorización remota* → *Modo servidor* (desactivado de forma
  predeterminada).
* **API de datos (pública, sin autenticación)**: `GET /api/remote/data` devuelve la instantánea actual
  — SOC/estado/tensión/corriente/temperatura del stack, valores por módulo y mínimo/máximo/delta de
  celdas, número de eventos. Añade `?module=N` para recibir además las tensiones individuales de las
  celdas de ese módulo y los extremos mínimo/máximo/delta de hoy. El endpoint no guarda estado entre
  peticiones, por lo que varios clientes pueden sondearlo a la vez.

## HTTP APIs / APIs HTTP

The firmware exposes a series of HTTP APIs on port 80. Some are **public** (no authentication
required) — used by the remote-monitoring clients and the web SPA before login (battery
snapshot, dashboard, health, modules, cells, statistics, language) — and the rest are
protected with **HTTP Basic Auth** (log, configuration and control: WiFi, MQTT, network, time,
remote config, file manager, console, OTA, restart).

The complete specification of every endpoint — its input parameters and the values returned in
the response JSON — is documented in **[API.md](API.md)** (in English and Spanish).

**----Español----**

El firmware expone una serie de APIs HTTP en el puerto 80. Algunas son **públicas** (sin
autenticación) — las usan los clientes de monitorización remota y la SPA web antes de iniciar
sesión (instantánea de la batería, dashboard, salud, módulos, celdas, estadísticas,
idioma) — y el resto están protegidas con **HTTP Basic Auth** (log, configuración y control: WiFi,
MQTT, red, hora, config remota, file manager, consola, OTA,
reinicio).

La especificación completa de todos los endpoints — sus parámetros de entrada y los valores que
devuelven en el JSON de respuesta — está documentada en **[API.md](API.md)** (en inglés y
español).

## Architecture / Arquitectura

Two FreeRTOS tasks, `loop()` is intentionally empty:

* **Core 1 (priority 2)** — real-time UART pipeline: `Scheduler → UART → Parser → double buffer`
* **Core 0 (priority 1)** — everything else: scheduler loop, MQTT publish, web server, WiFi manager

```
PylontechMonitoring/
├── PylontechMonitoring.ino   entry point, boot sequence, task creation
├── config.cpp/h              AppConfig, NVS persistence, data structures
├── py_uart.cpp/h             UART (RX=16, TX=17), baud auto-detection
├── py_scheduler.cpp/h        command queue, periodic PWR/BAT/STAT polling
├── py_parser_pwr|bat|stat.*  protocol parsers (double-buffered)
├── py_mqtt*.cpp/h            MQTT + Home Assistant autodiscovery
├── py_wifimanager.cpp/h      WiFi AP/STA, scan, connection
├── py_systemmanager.cpp/h    boot button, scheduled reboot, factory reset, events
├── py_log.cpp/h              logging (serial + web)
├── data/                     SPIFFS web content (HTML/CSS/JS)
├── web/                      C++ webserver route handlers and API endpoints
├── partitions/               pylontech_ota_spiffs.csv (dual OTA + SPIFFS)
└── libraries/                vendored Arduino libraries
```

**----Español----**

Dos tareas FreeRTOS, `loop()` está vacío a propósito:

* **Núcleo 1 (prioridad 2)** — pipeline UART en tiempo real: `Scheduler → UART → Parser → doble búfer`
* **Núcleo 0 (prioridad 1)** — todo lo demás: bucle del planificador, publicación MQTT, servidor web,
  gestor WiFi

```
PylontechMonitoring/
├── PylontechMonitoring.ino   punto de entrada, secuencia de arranque, creación de tareas
├── config.cpp/h              AppConfig, persistencia en NVS, estructuras de datos
├── py_uart.cpp/h             UART (RX=16, TX=17), autodetección de baudios
├── py_scheduler.cpp/h        cola de comandos, sondeo periódico PWR/BAT/STAT
├── py_parser_pwr|bat|stat.*  parsers del protocolo (doble búfer)
├── py_mqtt*.cpp/h            MQTT + autodescubrimiento para Home Assistant
├── py_wifimanager.cpp/h      WiFi AP/STA, escaneo, conexión
├── py_systemmanager.cpp/h    botón de arranque, reinicio programado, reset de fábrica, eventos
├── py_log.cpp/h              registro (serie + web)
├── data/                     contenido web de SPIFFS (HTML/CSS/JS)
├── web/                      handlers de rutas del servidor web y endpoints de la API en C++
├── partitions/               pylontech_ota_spiffs.csv (OTA dual + SPIFFS)
└── libraries/                librerías Arduino vendorizadas
```

## Battery protocol / Protocolo de la batería

* **PWR** — power data: voltage, current, temperature, SOC per module
* **BAT** — cell data: individual cell voltages (Vlow, Vhigh, Vdiff)
* **STAT** — statistics: module health info
* Battery modes: **STACK** (daisy-chain) or **HUB** (with hub/Masterhub addressing)
  * Known limitation: in HUB mode the data is read only once, at startup, and is not updated afterwards
* Cell diff warnings: 100 mV (warn) / 150 mV (error) — configurable

**----Español----**

* **PWR** — datos de potencia: tensión, corriente, temperatura, SOC por módulo
* **BAT** — datos de celdas: tensiones individuales de cada celda (Vlow, Vhigh, Vdiff)
* **STAT** — estadísticas: información de salud de los módulos
* Modos de batería: **STACK** (en cadena/daisy-chain) o **HUB** (con direccionamiento por hub/Masterhub)
  * Limitación conocida: en modo HUB los datos se leen una sola vez, al arrancar, y después no se actualizan
* Avisos de diferencia entre celdas: 100 mV (aviso) / 150 mV (error) — configurables

## Credits / Créditos

* Original project: [irekzielinski/Pylontech-Battery-Monitoring](https://github.com/irekzielinski/Pylontech-Battery-Monitoring)
* ESP8266/D1 mini port: [hidaba](https://github.com/hidaba)
* ESP32 port: [HeldvomForst](https://github.com/HeldvomForst)

**----Español----**

* Proyecto original: [irekzielinski/Pylontech-Battery-Monitoring](https://github.com/irekzielinski/Pylontech-Battery-Monitoring)
* Puerto para ESP8266/D1 mini: [hidaba](https://github.com/hidaba)
* Puerto para ESP32: [HeldvomForst](https://github.com/HeldvomForst)
