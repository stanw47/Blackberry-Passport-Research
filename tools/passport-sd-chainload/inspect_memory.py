import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fdt_patch

PATH = r'F:\Passport-SD-Build\dtb-wolverine-v5-sd.dtb'


def prop(node, name):
    for k, v in node.props:
        if k == name:
            return v
    return None


def s(v):
    return v.rstrip(b'\0').decode('ascii', 'replace') if v else ''


def cells(v):
    if not v:
        return '(empty)'
    if len(v) % 4 == 0:
        return ' '.join('%#x' % x for x in struct.unpack('>%dI' % (len(v) // 4), v))
    return v.hex()


def walk(node, path=''):
    p = path + '/' + node.name
    yield p, node
    for c in node.children:
        yield from walk(c, p)


data, root, rsv, ver, last, cpu = fdt_patch.parse(PATH)
print('size', len(data), 'model', s(prop(root, 'model')))
print('root props:')
for k, v in root.props:
    print('  %-28s len=%-3d %s' % (k, len(v), s(v) if k in ('model', 'compatible') else cells(v)))
print()
for path, node in walk(root):
    low = path.lower()
    if any(x in low for x in ('memory', 'reserved', 'ram', 'smem', 'firmware', 'chosen')):
        print('%s' % path)
        for k, v in node.props:
            print('    %-28s len=%-3d %s' % (k, len(v), s(v) if k in ('compatible', 'status', 'label') else cells(v)))
