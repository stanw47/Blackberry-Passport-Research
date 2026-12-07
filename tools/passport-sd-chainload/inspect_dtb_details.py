import os
import struct
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fdt_patch

DTB_ALL = r'F:\Passport-SD-Build\dtb-all'
OUT = r'F:\Passport-SD-Build\dtb-split'
os.makedirs(OUT, exist_ok=True)

# Split the FDT blobs out of dtb-all.
with open(DTB_ALL, 'rb') as f:
    blob = f.read()
pos = 0
idx = 0
paths = []
while True:
    off = blob.find(b'\xd0\x0d\xfe\xed', pos)
    if off < 0:
        break
    total = struct.unpack_from('>I', blob, off + 4)[0]
    if 0 < total <= len(blob) - off:
        path = os.path.join(OUT, 'dtb-%d.dtb' % idx)
        with open(path, 'wb') as g:
            g.write(blob[off:off + total])
        paths.append(path)
        idx += 1
    pos = off + 4


def prop(node, name):
    for k, v in node.props:
        if k == name:
            return v
    return None


def props(node):
    return {k: v for k, v in node.props}


def root_prop(root, name):
    v = prop(root, name)
    if v is None:
        return None
    if name in ('model', 'compatible'):
        return v.rstrip(b'\0').decode('ascii', 'replace')
    return ' '.join('%02x' % b for b in v)


def decode_cells(v):
    if not v:
        return '(empty)'
    if len(v) % 4 == 0:
        return ' '.join('%#x' % x for x in struct.unpack('>%dI' % (len(v) // 4), v))
    return v.hex()


def walk(node, depth=0):
    yield node, depth
    for c in node.children:
        yield from walk(c, depth + 1)


for path in paths:
    data, root, rsv, ver, last, cpu = fdt_patch.parse(path)
    print('=' * 78)
    print(os.path.basename(path), len(data), 'model=', root_prop(root, 'model'))
    print('  compatible=', root_prop(root, 'compatible'))
    for name in ('#address-cells', '#size-cells', 'qcom,msm-id', 'qcom,board-id',
                 'qcom,pmic-id', 'interrupt-parent'):
        v = prop(root, name)
        if v is not None:
            print('  %s = %s' % (name, decode_cells(v)))
    mem = None
    for c in root.children:
        if c.name == 'memory':
            mem = c
            break
    if mem is not None:
        p = props(mem)
        print('  memory props:')
        for k, v in p.items():
            print('    %s len=%d %s' % (k, len(v), decode_cells(v) if k != 'device_type' else v))
    else:
        print('  NO memory node')
    for node, depth in walk(root):
        name = node.name
        p = props(node)
        interesting = ('panel' in name or 'mdss' in name or 'sdhci' in name or
                       'sdcc' in name or 'touch' in name or 'regulator' in name)
        if not interesting:
            continue
        keys = [k for k in p if any(s in k for s in
                ('panel-name', 'panel-width', 'panel-height', 'compatible', 'cd-gpios',
                 'non-removable', 'reg', 'status', 'label', 'vdd', 'bus-width'))]
        if not keys:
            continue
        print('  node %s%s' % ('  ' * depth, name))
        for k in keys:
            v = p[k]
            if k == 'compatible':
                s = v.rstrip(b'\0').decode('ascii', 'replace')
                print('    %s = %s' % (k, s))
            elif k in ('panel-name',):
                print('    %s = %s' % (k, v.rstrip(b'\0').decode('ascii', 'replace')))
            elif k in ('panel-width', 'panel-height', 'bus-width'):
                print('    %s = %s' % (k, decode_cells(v)))
            else:
                print('    %s len=%d %s' % (k, len(v), decode_cells(v)))
