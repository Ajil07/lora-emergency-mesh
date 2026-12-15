\# ESP32 to SX1278 (433 MHz) Wiring Guide



\## SPI Radio Connections

| SX1278 Pin | ESP32 Pin | Function |

| :--- | :--- | :--- |

| VCC | 3V3 | 3.3V Power (Do NOT use 5V) |

| GND | GND | Common Ground |

| SCK | GPIO 18 | SPI Clock |

| MISO | GPIO 19 | Master In Slave Out |

| MOSI | GPIO 23 | Master Out Slave In |

| NSS (CS) | GPIO 5 | SPI Chip Select |

| RST | GPIO 14 | Radio Reset |

| DIO0 | GPIO 26 | Packet RX/TX Interrupt |



\## Status LEDs (Use 220-330 Ohm Resistors)

\* \*\*GPIO 2:\*\* TX / Packet Sent indicator

\* \*\*GPIO 4:\*\* Relay / Forward indicator

\* \*\*GPIO 15:\*\* RX / Delivered indicator

