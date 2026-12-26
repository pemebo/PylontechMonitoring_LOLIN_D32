# AGENTS.md — Pylontech Monitoring, LOLIN D32 (no display)

## Project Overview
ESP32 Arduino firmware that monitors Pylontech US2000B/C, US3000C, US5000 batteries via RS-232 console port and exposes data over WiFi (web UI + MQTT). It runs on a **LOLIN D32** without display, touch or SD card; it comes from the [CYD project](https://github.com/pemebo/PylontechMonitoring_CYD). **No Makefile, no PlatformIO, no CI** — pure Arduino IDE project.

## Code Conventions
- **All code comments must be in English** — never Spanish. Spanish is only allowed in user-facing i18n content (`dict.es` in `data/static_i18n.js`, the ES half of `tr("en","es")` pairs). Applies to firmware, web handlers, JS, HTML and CSS.

## Build & Flash
- **Arduino IDE only** — open `PylontechMonitoring.ino`
- **Vendored libraries** in `libraries/`: ArduinoJson, PubSubClient
  - These must also be placed in the Arduino IDE's `libraries/` folder for compilation
- **Partition scheme**: `partitions/pylontech_ota_spiffs.csv` (dual OTA + 512KB SPIFFS)
- **Flash over WiFi** (OTA) is supported — no USB cable needed after initial flash

### Arduino CLI compile, USB flash and OTA (verified 2026-12-26 with core 3.3.11)
- **compile** (from the repo root):
  ```
  arduino-cli compile --fqbn esp32:esp32:d32:PartitionScheme=min_spiffs \
    --libraries PylontechMonitoring/libraries --output-dir <out> PylontechMonitoring
  ```
  - `min_spiffs` only raises the **compile-time check**. The flashed table is the sketch-root `partitions.csv`: app0 `0x10000/0x1B0000`, app1 `0x1C0000/0x1B0000`, spiffs `0x370000/0x90000`. So the real limit of the image is 1,769,472 bytes, less than the one the compiler prints
  - **Never override `build.extra_flags`**: it replaces the flags of the core instead of extending them
  - Reference image size: 1,325,248 bytes
  - The CPU load needs core 3.3.11 or another one with run time stats (`ulTaskGetIdleRunTimeCounterForCore()`)
- **Web files as an image**: `mkspiffs -c PylontechMonitoring/data -p 256 -b 4096 -s 0x90000 spiffs.bin` (tool of the ESP32 core)
- **First flash over USB** (`/dev/ttyUSB0`; the settings are lost with `erase-flash`): bootloader `0x1000`, partitions `0x8000`, `boot_app0.bin` `0xE000`, app `0x10000`, spiffs `0x370000`, with the `esptool` of the ESP32 core (the one of the Ubuntu package has no flasher stub)
- The `.merged.bin` of the output has no web files
- **OTA upload** (Basic Auth `admin:<configPassword>`, filename must contain `Pylontech` and end in `.bin`):
  ```
  curl -u admin:<pass> -F "firmware=@<fresh .ino.bin>;filename=PylontechMonitoring.ino.bin" \
    http://<esp-ip>/api/ota
  ```
  Device reboots after `OK`. Verify battery recovery after ~40 s with `curl -u admin:<pass> http://<esp-ip>/api/dashboard` (`battery.overview.soc != null`).

## Architecture (2 FreeRTOS Tasks)
- **Task 1 (Core 1, priority 2)** — Real-time UART pipeline: `Scheduler → UART → Parser → double buffer`
  - Battery pins (LOLIN D32): **RX=16, TX=17** (`BAT_RX_PIN`/`BAT_TX_PIN` in `py_uart.h`). They are the ones of the firmware that the board had before (MicroPython, `machine.UART(2)`), so its wiring stays
  - Baud rate auto-detection supported
- **Task 2 (Core 0, priority 1)** — Everything else: Scheduler loop, MQTT publish, Webserver, WiFi manager
- **`loop()` is empty** — all logic runs in tasks. Do not add code to `loop()`.

## Entry Point & Flow
- `PylontechMonitoring.ino:setup()` — boot sequence: config load → scheduler → WiFi → MQTT → SPIFFS → webserver → create tasks. Task 1 then opens the battery UART (14 to 32 s); nothing in `setup()` may wait for the battery
- Initial scheduler command: `"pwr"`
- Scheduler cycles through PWR/BAT/STAT commands at configurable intervals (defaults: 60s / 5min / 30min)

## Configuration (NVS via Preferences)
- All config stored in ESP32 NVS, **not in files**:
  - `config` namespace: WiFi, MQTT, NTP, device settings
  - `battery_pwr` / `battery_bat` / `battery_stat` namespaces: intervals, enabled flags, field configs (chunked JSON)
  - `remote` namespace: `RemoteConfig` — server mode (off by default)
- Field configs use pipe-delimited packed format: `name|display|factor|unit|mqtt|send`
- **`config.load()`** (called in setup) reads all namespaces and applies factory defaults if empty
- No static config file — everything is web UI or code

## Web UI & OTA
- **Initial setup**: ESP creates AP `pylontech-XXXX` → browse `192.168.4.1/filemanager` → upload all files from `data/` to SPIFFS
- After WiFi connection (30s), AP shuts off → browse ESP's IP
- **`data/`** — HTML/CSS/JS pages served from SPIFFS (index.html, layout.html, pages_*.html, static_*.js, static_style.css, timezone.json)
- **`web/`** — C++ header files with route handlers and API endpoints for the webserver
- OTA firmware update available via web UI
- `GET` handlers must never change anything: cross-site requests are only rejected for other methods (`isForeignRequest()` in `web/auth.h`)
- Never insert data (battery, WiFi, file or user text) into HTML strings or inline handlers without `escHtml()` (global, `static_i18n.js`); prefer `textContent`
- ArduinoOTA (Arduino IDE network port 3232) is off by default; switch in the Update page (NVS `aota_en`), protected by the config password

### i18n — MANDATORY for every new/changed field or button
- **Rule**: any new field, label, button, dropdown option, placeholder, table header, tooltip, alert/confirm or message added or modified in the web UI **must ship its text in BOTH English and Spanish**.
- **Where**: add the key to `data/static_i18n.js` under **both** `dict.en` and `dict.es` (identical key sets — never one without the other). Key convention: namespaced lowercase dot-separated (`nav.*`, `layout.*`, `conn.*`, `dash.*`, `mod.*`, `health.*`, `log.*`, `bv.*`, `cell.*`, `stat.*`, `fm.*`, `upd.*`, `con.*`, `fd.*`, `status.*`, `event.*`).
- **HTML**: static text via `data-i18n` (or `data-i18n-html` / `data-i18n-ph` / `data-i18n-title` / `data-i18n-aria`). Wrap `<label>` text in a `<span data-i18n="key">` so the input is preserved.
- **JS**: dynamic text via `t("key")`.
- **Server response strings stay English**: never translate the C++ strings; map known responses to a `*.msg_*` key client-side for display only, keeping the raw string for any logic/comparison.
- **Battery status / health events from the backend stay English protocol tokens**: translate client-side with `statusLabel()` / `eventLabel()` (handle exact and composite comma-joined strings).
- **Log messages stay English** (not translated).
- **Verify before deploy**: check that EN and ES have identical key sets and that no referenced key is missing; then md5-verify the uploaded files against the device (see SPIFFS upload pitfall below).
- Reference implementation: `data/pages_connection.html` + `data/static_connection.js`.

## Battery Protocol
- **PWR** — Power data: voltage, current, temperature, SOC per module
- **BAT** — Cell data: individual cell voltages (Vlow, Vhigh, Vdiff)
- **STAT** — Statistics: module health info
- Battery modes: **STACK** (daisy-chain) or **HUB** (with hub/Masterhub addressing). HUB is incomplete: only the `pwr` queued at boot is read, nothing reads the frames the hub sends later. It needs a real hub to test
- Cell diff warnings: 100mV (warn), 150mV (error) — configurable
- **Stack SOC policy (`computeStackSoc` in `py_parser_pwr.cpp`)**: rounded mean of per-module SOCs for every stack status.

## MQTT
- Home Assistant autodiscovery supported
- Topics: `{prefix}/{topicStack}/{pwr|bat|stat}` (prefix default: "Pylontech")
- Cell topics: `{prefix}/{cellPrefix}{cellIndex}/...`
- Modes: `active` (publish on change) or `passive`
- MQTT messages flow via FreeRTOS queue from Task 1 → Task 2

## Remote monitoring (server)
- `config.remote.serverMode` (NVS namespace `remote`, key `server`, off by default; Settings card "Remote monitoring", authenticated `GET/POST /api/remote`) enables `GET /api/remote/data`: a public JSON snapshot (stack, modules, health/events) for the client mode of the CYD project. Keep its format: CYD devices read it
- `?module=N` adds the cell voltages of that module (`cells`) and its summary (`stats`)
- There is no client mode here: it only fed the display

## Boot Button (GPIO0)
- The LOLIN D32 has no Boot button: connect GPIO0 to GND with the device running
- **1x short** → enable WiFi AP mode (temporary, 5 min; AP+STA, home WiFi stays connected)
- **≥5s hold** → reset WiFi credentials (clears the `wifi` namespace, drops to AP only)
- **5x short** → reset WiFi credentials (same action, kept as an alternative trigger)
- **15s long** → factory reset (clears NVS + reboot)

## Key Globals (config.h)
- `config` — AppConfig singleton
- `pwrA/pwrB`, `batA/batB`, `statA/statB` — double-buffered parsed data
- `pwrUseA/batUseA/statUseA` — buffer swap flags
- `g_batteryMode` — BatteryMode enum (UNKNOWN/STACK/HUB)
- `health` — shared by both tasks: take `HealthLock lock(healthMutex)` for every access. It is not recursive; copy what is needed and release it before network or NVS work. The last battery frame has its own lock inside `PyUart`
- `health` — HealthStatus struct for module health tracking

## Common Pitfalls
- **Do not add to `loop()`** — it's intentionally empty; all logic is in FreeRTOS tasks
- **`long` is 32-bit on ESP32 (ILP32)** — any `mV × mA` product overflows `INT32_MAX` above ~42.3 A at 50.7 V and wraps to a negative number. Compute power in `long long`: `(long)((long long)voltage_mV * current_mA / 1000000LL)`. This bit the stack `powerW` on the dashboard (`web/api_combined.h`): charging at +42665 mA at 50740 mV showed **−2130 W instead of +2164 W** (fixed in `382442a`). MQTT is immune (it publishes V/A as float, no wattage).
- **Battery wiring**: the console is RS-232, NOT 3V3: use an SP3232/MAX3232 powered from the **3V3** pin. ESP GPIO16 ← `R1OUT`, ESP GPIO17 → `T1IN`, RJ45 **pin 3 (white-green) → R1IN**, **pin 6 (green) ← T1OUT**, **pin 8 (brown) = GND**. GPIO1/GPIO3 belong to the USB chip
- **Without a battery** the log shows `timeout waiting for response` and `wakeUpConsole()` again and again: it is expected
- **The console refuses `datalist`**: its answer has many pages and does not fit in the 7000 bytes of `g_szRecvBuff`
- **SPIFFS must be populated** before web UI works — upload `data/` via filemanager AP mode
- **SPIFFS upload pitfall (2026-10-04)** — `POST /fm/upload` (Basic Auth, field `file`) can silently fail: an upload launched while the device is still rebooting after an OTA returns empty and the file is lost, so the device keeps serving a STALE web asset (e.g. an old `static_i18n.js` missing keys → the whole UI renders untranslated). **After every upload, verify `md5sum` local == device.** Note `pages_*.html` are password-protected, so the verification `curl` needs `-u admin:<pass>` or it reports a false DIFF (401/redirect body).
- **Library vendoring** — `libraries/` folder is local; Arduino IDE needs them in its own libraries path too
- **NVS chunking** — field configs and the health history are split into 1500-byte chunks (max 50) due to NVS string limits, in `<prefix>_<n>`. `saveJsonChunked()` writes nothing when the text is unchanged; otherwise it writes a complete copy to `<prefix>b_<n>`, marks it with `<prefix>_new`, rewrites the text from it and drops the copy. Never delete the text while there is no marked copy

## File Structure
```
PylontechMonitoring.ino    — entry point, task definitions
config.cpp/h               — AppConfig, NVS persistence, data structures
py_uart.cpp/h              — UART communication (RX=16, TX=17)
py_scheduler.cpp/h         — command queue, periodic polling
py_parser_pwr.cpp/h        — PWR frame parser
py_parser_bat.cpp/h        — BAT cell data parser
py_parser_stat.cpp/h       — STAT frame parser
py_text.h                  — Text helpers shared by the parsers
py_mqtt.cpp/h              — MQTT + Home Assistant discovery
py_wifimanager.cpp/h       — WiFi AP/STA, scan, connection
wp_webserver.cpp/h         — Web server (ESP32WebServer)
wp_routes.cpp/h            — Route registration
py_systemmanager.cpp/h     — Boot button, factory reset, events
py_log.cpp/h               — Logging (serial + web)
data/                      — SPIFFS web content (HTML/CSS/JS)
web/                       — Webserver route handlers (.h files)
libraries/                 — Vendored Arduino libraries
partitions/                — OTA + SPIFFS partition table
```

## Cell "today" stats (V min/max/delta today of the web Health table)
- They live in the global `cellDayStats` (`config.h`), written and read only in Task 2, by `py_cellstats.cpp`:
  - `updateCellStatsFromStore()` after each BAT frame, with cell number and time, only while `config.battery.enableBat`: a manual `bat N` must not leave a cell and time that nothing refreshes
  - `updateCellStats()` from the PWR frames (`Vlow`/`Vhigh`, without cell or time) while BAT is off
  - `resetCellStatsOnNewDay()` once per second: clears every module at 00:00 even without a new frame; an invalid clock never clears
- `web/wp_health_api.h` emits the cell and time only while `enableBat`
- A one-time migration (`config.load()`, NVS marker `mig_cellstats`) sets `enableBat=true` on the first start; afterwards the web checkbox decides
