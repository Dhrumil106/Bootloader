import serial, struct
import time

with open("update.bin", "rb") as f:
    update = f.read()

version = struct.unpack_from("<I", update, 16)[0]  # 5th header word

port = serial.Serial("COM4", 115200, timeout=60)
port.reset_input_buffer()

def wait_ack():
    reply = port.read(1)
    if reply != b"\x79":
        raise SystemExit(f"Failed, got {reply}")

print("Press the button now...")
if not port.read_until(b"Flashing..\r\n").endswith(b"Flashing..\r\n"):
    raise SystemExit("Bootloader not detected")

port.write(struct.pack("<I", len(update)))
wait_ack()

for i in range(0, len(update), 256):
    port.write(update[i:i+256])
    wait_ack()
    time.sleep(0.2)          # only for testing; remove afterwards

print("Update sent")

print("Listening... press Ctrl+C to stop")

print("version:", version)

while True:
    line = port.readline()
    if line:
        print(line.decode(errors="replace").strip())

