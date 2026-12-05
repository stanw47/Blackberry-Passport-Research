#!/usr/bin/env python3
"""Host CLI for the ESP32-S3 eMMC console.

  python emmc_cli.py -s COM9 info
  python emmc_cli.py -t 192.168.100.128 help
  python emmc_cli.py -t 192.168.100.128 dump 0 8192 boot0_tmp.bin
  python emmc_cli.py -t 192.168.100.128 writefile 0 boot0.img
  python emmc_cli.py -t 192.168.100.128 part 1
"""
import argparse, re, socket, sys, time

BS = 512
CHUNK = 8            # blocks per "read" command (firmware cap)


class Conn:
    def __init__(self, serial_port=None, host=None, port=8080, baud=115200):
        self.sock = None
        self.ser = None
        if serial_port:
            import serial
            self.ser = serial.Serial(serial_port, baud, timeout=0.2)
            time.sleep(0.5)
            self.ser.reset_input_buffer()
        else:
            self.sock = socket.create_connection((host, port), timeout=10)
            self.sock.settimeout(0.2)
            time.sleep(0.4)
            self._drain()

    def _read(self, sec):
        end = time.time() + sec
        buf = b""
        while time.time() < end:
            try:
                if self.sock:
                    d = self.sock.recv(65536)
                    if not d:
                        break
                else:
                    d = self.ser.read(65536)
            except (socket.timeout, OSError):
                d = b""
            buf += d
            if not d:
                time.sleep(0.02)
        return buf

    def _drain(self):
        self._read(0.3)

    def send(self, cmd, settle=0.35):
        self._drain()
        self._write((cmd + "\n").encode())
        return self._read(settle).decode("utf-8", "replace")

    def _write(self, b):
        if self.sock:
            self.sock.sendall(b)
        else:
            self.ser.write(b)

    def close(self):
        if self.sock:
            self.sock.close()
        if self.ser:
            self.ser.close()


def parse_hex_dump(text):
    out = bytearray()
    for line in text.splitlines():
        m = re.match(r"^\s*[0-9a-fA-F]{4}:\s*((?:[0-9a-fA-F]{2}\s*)+)$", line)
        if m:
            out += bytes.fromhex(m.group(1))
    return bytes(out)


def cmd_dump(c, lba, count, path, boot=False):
    data = bytearray()
    done = 0
    while done < count:
        n = min(CHUNK, count - done)
        r = c.send(f"read {lba + done} {n}", settle=0.25 + 0.05 * n)
        if "ERR" in r:
            print(f"read error at {lba + done}: {r.strip()}", file=sys.stderr)
            return False
        chunk = parse_hex_dump(r)
        if len(chunk) != n * BS:
            print(f"short read at {lba + done}: got {len(chunk)} of {n*BS}", file=sys.stderr)
            return False
        data += chunk
        done += n
        if done % (CHUNK * 32) == 0 or done == count:
            pct = 100 * done / count
            print(f"\r{done}/{count} blocks ({pct:5.1f}%)", end="", flush=True)
    print()
    with open(path, "wb") as f:
        f.write(data)
    print(f"wrote {len(data)} bytes -> {path}")
    return True


def cmd_writefile(c, lba, path):
    blob = open(path, "rb").read()
    if len(blob) % BS:
        blob += b"\xff" * (BS - len(blob) % BS)
    blocks = len(blob) // BS
    for i in range(blocks):
        chunk = blob[i * BS:(i + 1) * BS]
        r = c.send(f"write {lba + i} {chunk.hex()}", settle=0.3)
        if "ERR" in r:
            print(f"\nwrite error at {lba+i}: {r.strip()}", file=sys.stderr)
            return False
        if (i + 1) % 32 == 0 or i + 1 == blocks:
            print(f"\r{i+1}/{blocks} blocks", end="", flush=True)
    print()
    print(f"wrote {blocks} blocks ({blocks*BS} bytes) @ {lba}")
    return True


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("-s", "--serial")
    ap.add_argument("-t", "--tcp")
    ap.add_argument("-p", "--port", type=int, default=8080)
    ap.add_argument("cmd", nargs=argparse.REMAINDER)
    a = ap.parse_args()
    if not a.cmd:
        ap.error("missing command")
    if not a.serial and not a.tcp:
        ap.error("need -s COMx or -t host")

    c = Conn(serial_port=a.serial, host=a.tcp, port=a.port)
    try:
        cmd = a.cmd
        if cmd[0] == "dump" and len(cmd) >= 3:
            cmd_dump(c, int(cmd[1], 0), int(cmd[2], 0), cmd[3] if len(cmd) > 3 else "dump.bin")
        elif cmd[0] == "writefile" and len(cmd) >= 3:
            cmd_writefile(c, int(cmd[1], 0), cmd[2])
        elif cmd[0] == "bootread" and len(cmd) >= 4:
            cmd_dump(c, int(cmd[1], 0), int(cmd[2], 0), cmd[3], boot=True)
        else:
            print(c.send(" ".join(cmd), settle=1.2), end="")
    finally:
        c.close()


if __name__ == "__main__":
    main()
