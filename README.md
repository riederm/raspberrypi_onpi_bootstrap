# raspberrypi_onpi_bootstrap

Bootstrap repository for a C++ MQTT server that runs on a Raspberry Pi and a Python MQTT client. Compilation happens on the Pi itself (open the project over VSCode Remote-SSH).

The server subscribes to `bootstrap/in` and echoes each message to `bootstrap/out`. The client publishes one message to `bootstrap/in` and prints the response from `bootstrap/out`.

## Layout

```
.
├── server/            # C++ MQTT echo server (built with CMake)
│   ├── CMakeLists.txt
│   └── src/main.cpp
├── client/            # Python MQTT client
│   └── client.py
├── CMakeLists.txt     # top-level
├── CMakePresets.json  # debug / release presets
└── .vscode/           # tasks, launch, recommended extensions
```

## Prerequisites (on the Pi)

```sh
sudo apt update
sudo apt install build-essential cmake python3 \
    libpaho-mqttpp-dev libpaho-mqtt-dev \
    python3-paho-mqtt \
    mosquitto mosquitto-clients
```

`mosquitto` auto-starts as a systemd service listening on `127.0.0.1:1883`. Verify with:

```sh
systemctl status mosquitto
mosquitto_sub -t 'bootstrap/#' -v   # leave running to watch traffic
```

Optional, for faster builds: `sudo apt install ninja-build` (and add `"generator": "Ninja"` to the preset's `base`).

## Build & run from the command line

```sh
cmake --preset debug          # configure
cmake --build --preset debug  # build
./build/debug/server/server   # run server (connects to localhost:1883)
python3 client/client.py      # run client (in another shell)
```

The server takes an optional broker URI: `./server tcp://other-host:1883`.

## Build & run from VSCode

Open the folder in VSCode (with Remote-SSH onto the Pi), then `Ctrl+Shift+P` → **Tasks: Run Task**:

- **CMake: configure (debug / release)** — generate the build tree
- **Build server (debug / release)** — compile (debug is the default build task, `Ctrl+Shift+B`)
- **Run server (debug)** — builds first, then runs
- **Run client** — publishes a message and prints the echo
- **Clean** — wipes `build/`

`Run and Debug` (F5) launches the server under gdb or the client under debugpy.

## How the MQTT lib is wired up

`server/CMakeLists.txt`:

```cmake
find_package(PahoMqttCpp REQUIRED)
target_link_libraries(server PRIVATE PahoMqttCpp::paho-mqttpp3)
```

`find_package` reads the CMake config installed by `libpaho-mqttpp-dev` under `/usr/lib/.../cmake/`. Add more libs the same way — install the `-dev` package, then `find_package` + `target_link_libraries`.
