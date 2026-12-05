const fs = require('fs');
const path = require('path');
const { FileService, LauncherService, OpenFlags } = require('qconn');

const host = process.env.BB_HOST || '169.254.0.1';
const port = parseInt(process.env.BB_QCONN_PORT || '8000', 10);
const local = process.argv[2];
const remote = process.argv[3] || '/var/android/_run.sh';
const log = process.argv[4] || '/var/android/_run.log';
const wait = parseInt(process.argv[5] || '12000', 10);

async function put(f, r, l) {
  try { await f.delete(r); } catch (e) {}
  const fd = await f.open(r, OpenFlags.O_WRONLY | OpenFlags.O_CREAT | OpenFlags.O_TRUNC, 0o777);
  const data = fs.readFileSync(l);
  for (let off = 0; off < data.length; off += 2048)
    await f.write(fd, data.subarray(off, Math.min(off + 2048, data.length)), off);
  await f.close(fd);
}

async function readAll(f, p) {
  try {
    const fd = await f.open(p, 0, 0o777);
    let off = 0, chunks = [];
    for (;;) { const b = await f.read(fd, 2048, off); if (!b || b.length === 0) break; chunks.push(b); off += b.length; }
    await f.close(fd);
    return Buffer.concat(chunks).toString('utf8');
  } catch (e) { return '[' + p + ': ' + e.message + ']'; }
}

(async () => {
  const f = await FileService.connect(host, port);
  await put(f, remote, local);
  try { await f.delete(log); } catch (e) {}
  const l = await LauncherService.connect(host, port);
  await l.execute('/var/android/a11root/ksh', [remote]);
  await new Promise(r => setTimeout(r, wait));
  console.log(await readAll(f, log));
  await f.disconnect();
  await l.disconnect();
})().catch(e => { console.error('ERR', e); process.exit(1); });
