#!/usr/bin/env python3
"""Print the first 8 instruction bytes of a method in a dex jar."""
import sys
import zipfile

HERE = r'C:\Users\Stanley Williamson\Desktop\Blackberry-Passport-Research\tools\a11-player\art'
sys.path.insert(0, HERE)
import gen_servers_stub as g  # noqa: E402
import patch_services_method as p  # noqa: E402


def main():
    jar, cls, name, sig = sys.argv[1:5]
    z = zipfile.ZipFile(jar)
    found = False
    for n in z.namelist():
        if not n.endswith('.dex'):
            continue
        d = z.read(n)
        dex = g.Dex(bytearray(d))
        try:
            code = p.find_method(dex, cls, name, sig)
        except Exception:
            code = None
        if code:
            found = True
            print(n, name, sig, 'code=0x%x' % code,
                  'first8=' + d[code + 16:code + 24].hex())
    if not found:
        print('NOT FOUND', cls, name, sig)
        sys.exit(1)


if __name__ == '__main__':
    main()
