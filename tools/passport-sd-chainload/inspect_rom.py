import io
import os
import struct
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import fdt_patch

ROM = r'F:\FLASH-AFTER-REPAIR\lineage-18.1-20250101-UNOFFICIAL-wseries.zip'
DTB_ALL = r'F:\Passport-SD-Build\dtb-all'
ROM_DTB_DIR = r'F:\FLASH-AFTER-REPAIR\lineage-18.1-20250101-UNOFFICIAL-wseries'


def root_prop(root, name):
    for k, v in root.props:
        if k == name:
            return v.rstrip(b'\0').decode('ascii', 'replace')
    return None


def show_dtb(path):
    data, root, rsv, ver, last, cpu = fdt_patch.parse(path)
    model = root_prop(root, 'model')
    compat = root_prop(root, 'compatible')
    print('%-58s %8d  model=%s' % (os.path.basename(path), len(data), model))
    print('    compatible=%s' % compat)


print('=== ROM directory DTBs ===')
for name in sorted(os.listdir(ROM_DTB_DIR)):
    if name.lower().endswith('.dtb'):
        show_dtb(os.path.join(ROM_DTB_DIR, name))

print()
print('=== FDT blobs inside dtb-all ===')
with open(DTB_ALL, 'rb') as f:
    blob = f.read()
pos = 0
idx = 0
while True:
    off = blob.find(b'\xd0\x0d\xfe\xed', pos)
    if off < 0:
        break
    total = struct.unpack_from('>I', blob, off + 4)[0]
    if 0 < total <= len(blob) - off:
        chunk = blob[off:off + total]
        try:
            # parse from bytes: fdt_patch.parse expects a path, so write a temp
            tmp = os.path.join(os.environ.get('TEMP', '.'), 'fdt_scan_%d.dtb' % idx)
            with open(tmp, 'wb') as g:
                g.write(chunk)
            data, root, rsv, ver, last, cpu = fdt_patch.parse(tmp)
            model = root_prop(root, 'model')
            compat = root_prop(root, 'compatible')
            print('  [%d] offset=%#x size=%d model=%s' % (idx, off, total, model))
            print('      compatible=%s' % compat)
            os.unlink(tmp)
            idx += 1
        except Exception as e:
            print('  [%d] offset=%#x size=%d parse error %s' % (idx, off, total, e))
    pos = off + 4

print()
print('=== ROM zip identity ===')
with zipfile.ZipFile(ROM) as z:
    names = z.namelist()
    for target in ('META-INF/com/google/android/updater-script',
                   'system/build.prop', 'system/system/build.prop',
                   'vendor/build.prop', 'system/vendor/build.prop',
                   'boot.img', 'system/etc/recovery.fstab'):
        if target not in names:
            continue
        print('--- %s' % target)
        try:
            text = z.read(target).decode('utf-8', 'replace')
        except Exception as e:
            print('read error: %s' % e)
            continue
        if target.endswith('build.prop'):
            for line in text.splitlines():
                if any(k in line for k in ('ro.product.device', 'ro.product.model',
                                           'ro.product.name', 'ro.build.fingerprint',
                                           'ro.board.platform', 'ro.product.board')):
                    print(line)
        elif target.endswith('updater-script'):
            for line in text.splitlines():
                if 'assert' in line or 'getprop' in line or 'device' in line:
                    print(line)
        else:
            print(text[:2000])
