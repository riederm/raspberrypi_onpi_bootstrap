# raspberrypi_onpi_bootstrap

Bootstrap repository for a C++ server that runs on a Raspberry Pi and a Python client. Compilation happens on the Pi itself (open the project over VSCode Remote-SSH).

## Layout

```
.
├── server/            # C++ TCP echo server (built with CMake)
│   ├── CMakeLists.txt
│   └── src/main.cpp
├── client/            # Python client (stdlib only)
│   └── client.py
├── CMakeLists.txt     # top-level
├── CMakePresets.json  # debug / release presets
└── .vscode/           # tasks, launch, recommended extensions
```

## Prerequisites (on the Pi)

```sh
sudo apt update
sudo apt install build-essential cmake python3
```

Optional, for faster builds: `sudo apt install ninja-build` (and add `"generator": "Ninja"` to the preset's `base`).

## Build & run from the command line

```sh
cmake --preset debug          # configure
cmake --build --preset debug  # build
./build/debug/server/server   # run server (port 5555)
python3 client/client.py      # run client (in another shell)
```

## Build & run from VSCode

Open the folder in VSCode (with Remote-SSH onto the Pi), then `Ctrl+Shift+P` → **Tasks: Run Task**:

- **CMake: configure (debug / release)** — generate the build tree
- **Build server (debug / release)** — compile (debug is the default build task, `Ctrl+Shift+B`)
- **Run server (debug)** — builds first, then runs
- **Run client** — connects to `127.0.0.1:5555` and prints the echo
- **Clean** — wipes `build/`

`Run and Debug` (F5) launches the server under gdb or the client under debugpy.
