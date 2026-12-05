import os

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
INSTALL_SRC = os.path.join(ROOT, 'backups', 'stock_player_chain_20261106', 'install.sh')
INSTALL_DST = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'install_stock.sh')
STOCK_START = os.path.join(ROOT, 'analysis', 'stock-player', 'stock', 'native',
                           'scripts', 'start-android-core.sh')
PROBE_DST = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'start_probe.sh')


def make_install():
    s = open(INSTALL_SRC, 'rb').read().decode('latin1')
    old_btool = '/apps/${ANDROID_PLAYER}/native/system/xbin/btool'
    if s.count(old_btool) != 1:
        raise SystemExit('unexpected btool count: %d' % s.count(old_btool))
    s = s.replace(old_btool, '/var/rootdata/btool_root')
    old_payload = '#!/bin/sh\\nln -sPf'
    if s.count(old_payload) != 1:
        raise SystemExit('unexpected payload count: %d' % s.count(old_payload))
    s = s.replace(old_payload, '#!/bin/sh\\nmkdir -p /dev/android\\nln -sPf')
    open(INSTALL_DST, 'wb').write(s.encode('latin1'))
    print('wrote', INSTALL_DST, len(s))


def make_probe():
    stock = open(STOCK_START, 'rb').read().replace(b'\r\n', b'\n')
    probe = (
        'exec >> /var/android/start_probe.log 2>&1\n'
        'echo "=== start probe $(date) ==="\n'
        'ls -ld /proc/$$ /proc/$$/as 2>&1\n'
        'ls -ld /dev /base/bin 2>&1\n'
        'mkdir -p /dev/android\n'
        'echo mkdir_rc=$?\n'
        'ls -ld /dev/android 2>&1\n'
        'ln -sPf /var/android/a11root/btool /base/bin/.probe_link\n'
        'echo probe_ln_rc=$?\n'
        'ls -l /base/bin/.probe_link 2>&1\n'
        'rm -f /base/bin/.probe_link\n'
        'ln -sPf /var/rootdata/btool_root /base/bin/mount\n'
        'echo mount_ln_rc=$?\n'
        'ls -l /base/bin/mount 2>&1\n'
        'echo "=== probe done ==="\n'
    ).encode('ascii')
    out = b'#!/bin/sh\n' + probe + stock
    open(PROBE_DST, 'wb').write(out)
    print('wrote', PROBE_DST, len(out))


if __name__ == '__main__':
    make_install()
    make_probe()
