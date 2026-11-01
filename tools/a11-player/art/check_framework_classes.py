#!/usr/bin/env python3
"""Check whether framework.jar defines a set of framework classes."""
import sys
import zipfile

sys.path.insert(0, r'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art')
import gen_servers_stub as g  # noqa: E402

JAR = r'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art\out\jars\framework.jar'

WANT = [
    'Landroid/provider/MediaStore$Images$Media;',
    'Landroid/provider/MediaStore$Images;',
    'Landroid/provider/MediaStore$MediaColumns;',
    'Landroid/provider/MediaStore;',
    'Landroid/os/SharedMemory;',
    'Landroid/graphics/GraphicsStatsService;',
]


def classes_in(dex):
    base = dex.u32(100)
    n = dex.u32(96)
    out = set()
    for i in range(n):
        off = base + 32 * i
        out.add(dex.type_str(dex.u32(off)))
    return out


def main():
    z = zipfile.ZipFile(JAR)
    found = set()
    per_dex = []
    for n in z.namelist():
        if not n.endswith('.dex'):
            continue
        d = z.read(n)
        try:
            dex = g.Dex(bytearray(d))
            cs = classes_in(dex)
        except Exception as e:
            print('parse', n, 'failed', e)
            continue
        per_dex.append((n, len(d), len(cs)))
        found |= cs
    print('dex files:', per_dex)
    for w in WANT:
        print(('FOUND ' if w in found else 'MISS  ') + w)
    # references from services.jar JobStatus
    print('--- services Watchdog/JobStatus check ---')
    sj = r'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art\out\jars\services.watchdogfix.jar'
    z2 = zipfile.ZipFile(sj)
    for n in z2.namelist():
        if not n.endswith('.dex'):
            continue
        d = z2.read(n)
        if b'MediaStore$Images$Media' in d:
            print('services dex', n, 'references MediaStore$Images$Media')
        if b'Watchdog' in d:
            pass


if __name__ == '__main__':
    main()
