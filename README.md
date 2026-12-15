# Off-Grid LoRa Emergency Mesh Communicator

Battery-powered ESP32 + SX1278 (433 MHz) multi-hop text mesh network with a local Wi-Fi phone chat interface and serial RSSI/SNR telemetry logging.

![Wokwi 3-Node Loopback Simulation](docs/wokwi_simulation.png)

## Repository Structure
* `simulation/` - Wokwi single-ESP32 dual-UART loopback simulation (`sketch.ino` and `diagram.json`)
* `web_ui/` - Lightweight phone chat interface (`index.html`) and local Python test server (`mock_server.py`)
* `logger/` - Python serial-to-CSV telemetry logger (`serial_logger.py`) and sample output (`mesh_log.csv`)
* `docs/` - ESP32-to-SX1278 3.3V SPI wiring guide (`hardware_wiring.md`) and simulation screenshots

## Packet Protocol Format
Nodes exchange 6-field comma-separated frames over UART (simulation) or 433 MHz LoRa (hardware):

```text
PKT,SRC,DST,MSG_ID,TTL,TEXT
```

* **`SRC` / `DST`:** Numeric node IDs (e.g., `1` to `3`)
* **`MSG_ID`:** Incrementing packet counter paired with `SRC` in a ring-buffer cache to drop duplicate echoes
* **`TTL`:** Time-to-live hop counter; decremented on each relay until `0`

*(On physical hardware, the receiving node appends local `RSSI` and `SNR` measurements before outputting 8-field lines to the serial CSV logger.)*

## Hardware Wiring
See [`docs/hardware_wiring.md`](docs/hardware_wiring.md) for the 3.3V SPI pinout between the ESP32 and SX1278 module, status LED connections, and India 433–434 MHz low-power (`10 dBm`) configuration notes.

## Quick Start (Without Hardware)
1. **Mesh Simulation:** Paste `simulation/sketch.ino` and `simulation/diagram.json` into a new ESP32 project on [Wokwi](https://wokwi.com/projects/new/esp32) and click **Play**.
2. **Phone Chat UI:**
   ```bash
   cd web_ui
   python mock_server.py
   ```
   Open `http://localhost:8000` in your browser.
3. **Telemetry Logger:**
   ```bash
   cd logger
   python serial_logger.py --demo
   ```
   Generates `mesh_log.csv` with sample timestamped RSSI/SNR rows.
