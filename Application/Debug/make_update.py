import struct
import subprocess
import zlib
import sys                      # put with the other imports

if len(sys.argv) != 2:
    raise SystemExit("Usage: python make_update.py <version>")
version = int(sys.argv[1])

# make a raw binary of the app WITHOUT its header
subprocess.run(["arm-none-eabi-objcopy", "-O", "binary", "-R", ".header",
                "Application.elf", "app.bin"], check=True)

with open("app.bin", "rb") as f:
    data = f.read()

data += b"\xff" * (-len(data) % 4)      # whole words only

size = len(data)
crc = zlib.crc32(data)
version = 1

# same order as app_header_t: ota_flag, magic, size, crc, version
header = struct.pack("<IIIII", 0, 0xABCDEFAB, size, crc, version)

with open("update.bin", "wb") as f:
    f.write(header + data)

print("size:", size, "crc:", hex(crc))

print("version:", version)