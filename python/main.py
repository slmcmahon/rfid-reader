import json
import sys
import time
import serial

PORT = "/dev/cu.usbserial-10"
BAUD = 115200
TIMEOUT = 1.0

def main():
    try:
        ser = serial.Serial(PORT, BAUD, timeout=TIMEOUT)
    except Exception as e:
        print(f"Could not open {PORT}: {e}")
        sys.exit(1)

    print(f"Listening on {PORT} at {BAUD} baud... (Ctrl+C to stop)")
    try:
        while True:
            line = ser.readline().decode(errors="ignore").strip()
            if not line:
                continue

            # Try parse JSON lines from Arduino
            if line.startswith("{") and line.endswith("}"):
                try:
                    msg = json.loads(line)
                    if msg.get("event") == "scan":
                        ts = time.strftime("%Y-%m-%d %H:%M:%S")
                        uid = msg.get("uid")
                        typ = msg.get("type")
                        print(f"[{ts}] UID={uid}  Type={typ}")
                    else:
                        print(f"Other: {msg}")
                except json.JSONDecodeError:
                    # If it wasn't valid JSON, just print it raw
                    print(f"RAW: {line}")
            else:
                print(f"RAW: {line}")

    except KeyboardInterrupt:
        pass
    finally:
        ser.close()

if __name__ == "__main__":
    main()
