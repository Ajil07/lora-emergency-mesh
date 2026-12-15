# \# Off-Grid LoRa Emergency Mesh Communicator

# 

# Battery-powered ESP32 + SX1278 (433 MHz) multi-hop text mesh network with a local Wi-Fi phone chat interface and serial RSSI/SNR telemetry logging.

# 

# \## Repository Structure

# \* `simulation/` - Wokwi single-ESP32 dual-UART loopback simulation (`sketch.ino` and `diagram.json`)

# \* `web\_ui/` - Lightweight phone chat interface (`index.html`) and local Python test server (`mock\_server.py`)

# \* `logger/` - Python serial-to-CSV telemetry logger (`serial\_logger.py`) and sample log (`mesh\_log.csv`)

# \* `docs/` - ESP32-to-SX1278 3.3V SPI wiring table and hardware notes

# 

# \## Packet Protocol Format

# All nodes exchange comma-separated frames over UART (simulation) or 433 MHz LoRa (hardware):

# `PKT,SRC,DST,MSG\_ID,TTL,TEXT`

# 

# \* \*\*SRC / DST:\*\* Numeric node IDs (e.g., `1` to `3`)

# \* \*\*MSG\_ID:\*\* Incrementing packet counter paired with `SRC` in a ring-buffer cache to drop duplicate echoes

# \* \*\*TTL:\*\* Time-to-live hop counter; decremented on each relay until `0`

# 

# \## Quick Start (Without Hardware)

# 1\. \*\*Mesh Simulation:\*\* Open `simulation/sketch.ino` and `simulation/diagram.json` in Wokwi for ESP32.

# 2\. \*\*Phone Chat UI:\*\* Run `python web\_ui/mock\_server.py` and open `http://localhost:8000`.

# 3\. \*\*Telemetry Logger:\*\* Run `python logger/serial\_logger.py --demo` to generate `mesh\_log.csv`.

