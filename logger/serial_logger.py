import csv
import sys
import time

SAMPLE_LINES = [
    "PKT,1,3,101,2,-72,8.5,Medical kit needed at Block B",
    "PKT,2,3,102,3,-85,4.0,Water supply confirmed at canteen",
    "PKT,1,3,103,1,-98,-2.5,Relay signal check near auditorium",
    "PKT,3,1,104,2,-79,6.2,Base camp acknowledged alert",
]

def parse_and_write(line_stream, filename="mesh_log.csv"):
    with open(filename, "w", newline="", encoding="utf-8") as f:
        writer = csv.writer(f)
        writer.writerow(["Timestamp", "Src", "Dst", "MsgID", "TTL", "RSSI_dBm", "SNR_dB", "Message"])
        f.flush()
        print(f"Logging telemetry to {filename}...")

        for raw_line in line_stream:
            line = raw_line.strip()
            parts = line.split(",", 7)
            if len(parts) == 8 and parts[0] == "PKT":
                row = [time.strftime("%Y-%m-%d %H:%M:%S")] + parts[1:]
                writer.writerow(row)
                f.flush()
                print("Logged:", row)

if __name__ == "__main__":
    if len(sys.argv) < 2 or sys.argv[1] == "--demo":
        parse_and_write(SAMPLE_LINES)
        print("Demo complete. Saved sample telemetry to mesh_log.csv.")
    else:
        port = sys.argv[1]
        try:
            import serial
        except ImportError:
            print("pyserial is not installed yet. Run 'pip install pyserial' when your ESP32 arrives.")
            sys.exit(1)

        with serial.Serial(port, 115200, timeout=1) as ser:
            lines = (raw.decode("utf-8", errors="ignore") for raw in ser)
            try:
                parse_and_write(lines)
            except KeyboardInterrupt:
                print("\nStopped serial logging.")