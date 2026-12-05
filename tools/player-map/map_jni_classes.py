#!/usr/bin/env python3
"""Attribute JNINativeMethod arrays to classes by parsing objdump for PC-relative
address formation (add rX, pc, #imm / ldr rX, [pc, #imm]) that lands on an array,
then reading the FindClass string used by the same function."""
import re, struct, subprocess, sys
from collections import defaultdict

OBJDUMP = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-objdump.exe"
READELF = r"C:\Program Files (x86)\Arm GNU Toolchain arm-none-eabi\12.2 mpacbti-rel1\bin\arm-none-eabi-readelf.exe"
path, out = sys.argv[1], sys.argv[2]
data = open(path, "rb").read()

sec = subprocess.run([READELF, "-SW", path], capture_output=True, text=True, errors="replace").stdout
secs = []
for line in sec.splitlines():
    m = re.match(r"\s*\[\s*\d+\]\s+(\S+)\s+(\S+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+([0-9a-f]+)\s+\S+\s+(\S*)", line)
    if m:
        secs.append((m.group(1), int(m.group(3), 16), int(m.group(4), 16), int(m.group(5), 16), m.group(6)))

def va2off(va):
    for n, a, o, s, f in secs:
        if a <= va < a + s:
            return o + (va - a)
    return None

def read_u32(va):
    o = va2off(va)
    return struct.unpack_from("<I", data, o)[0] if o is not None else None

def read_str(va):
    o = va2off(va)
    if o is None:
        return None
    end = data.find(b"\x00", o, min(o + 200, len(data)))
    if end <= o:
        return None
    raw = data[o:end]
    if not raw or any(c < 0x20 or c > 0x7e for c in raw):
        return None
    return raw.decode("ascii")

# arrays
arrays, cur = [], []
for n, a, o, s, f in secs:
    if "W" not in f or s < 12:
        continue
    i = 0
    while i <= s - 12:
        v0, v1, v2 = struct.unpack_from("<III", data, o + i)
        nm = read_str(v0); sg = read_str(v1) if nm else None
        if nm and sg and sg.startswith("(") and va2off(v2) is not None:
            cur.append((a + i, nm, sg)); i += 12; continue
        if cur:
            arrays.append(cur); cur = []
        i += 4
    if cur:
        arrays.append(cur); cur = []
arrays = [x for x in arrays if len(x) >= 3]
array_of = {x[0][0]: x for x in arrays}
lo = min(array_of); hi = max(x[0][0] for x in arrays) + 12 * 1000

# relocation addends (to resolve ldr literals that point at GOT slots)
reloc = {}
for n, a, o, s, f in secs:
    if n in (".rel.dyn", ".rela.dyn") and s >= 12:
        for i in range(0, s - 11, 12):
            off, info, add = struct.unpack_from("<IIi", data, o + i)
            reloc[off] = add & 0xffffffff

dis = subprocess.run([OBJDUMP, "-d", path], capture_output=True, text=True, errors="replace").stdout
RE_FUNC = re.compile(r"^([0-9a-f]{8}) <(.+)>:$")
RE_ADD = re.compile(r"^\s*([0-9a-f]+):\s+[0-9a-f ]+\s+add\w*\s+r\d+,\s*pc,\s*#(\d+)")
RE_LDR = re.compile(r"^\s*([0-9a-f]+):\s+[0-9a-f ]+\s+ldr\s+r\d+,\s*\[pc,\s*#(\d+)\]")
RE_STR = re.compile(r"^\s*([0-9a-f]+):\s+[0-9a-f ]+\s+ldr\s+r\d+,\s*\[pc,\s*#(-?\d+)\]")

hits = defaultdict(list)   # array va -> [function names]
func_cur = None
func_start = 0
strings = defaultdict(list)  # function -> [class strings]

for line in dis.splitlines():
    m = RE_FUNC.match(line)
    if m:
        func_cur = m.group(2); func_start = int(m.group(1), 16)
        continue
    if not func_cur:
        continue
    a = RE_ADD.match(line)
    if a:
        addr = int(a.group(1), 16); tgt = addr + 8 + int(a.group(2))
        if lo <= tgt <= hi:
            hits[tgt].append(func_cur)
        continue
    l = RE_LDR.match(line)
    if l:
        addr = int(l.group(1), 16); lit = addr + 8 + int(l.group(2))
        val = read_u32(lit)
        cls = read_str(val) if val else None
        if cls and re.match(r"^[a-z][A-Za-z0-9_$]*(\/[A-Za-z0-9_$]+)+$", cls) and len(cls) < 90:
            strings[func_cur].append(cls)
        if val in array_of:
            hits[val].append(func_cur)
        elif val in reloc and reloc[val] in array_of:
            hits[reloc[val]].append(func_cur)
        continue

rows = []
for va, arr in array_of.items():
    fns = hits.get(va, [])
    cls = ""
    for fn in fns:
        if strings.get(fn):
            cls = strings[fn][0]; break
    rows.append((cls, fns[0] if fns else "", len(arr), arr[0][1], va))

rows.sort(key=lambda r: r[3])
with open(out, "w", encoding="utf-8") as f:
    f.write("class\tregister_function\tentries\tfirst_method\tarray_va\n")
    for r in rows:
        f.write(f"{r[0]}\t{r[1] or '(unknown)'}\t{r[2]}\t{r[3]}\t0x{r[4]:08x}\n")
print(f"arrays={len(arrays)} entries={sum(len(a) for a in arrays)} attributed={sum(1 for r in rows if r[0])}")
for r in rows:
    print(f"  {r[0] or '?':<44} {(r[1] or '?')[:50]:<50} {r[2]:>4}  {r[3]}")
