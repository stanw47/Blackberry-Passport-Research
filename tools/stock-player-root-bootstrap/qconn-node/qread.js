const { FileService } = require('qconn');

const host = process.env.BB_HOST || '169.254.0.1';
const port = parseInt(process.env.BB_QCONN_PORT || '8000', 10);
const p = process.argv[2] || '/var/android/start_probe.log';

async function readAll(f, path) {
  try {
    const fd = await f.open(path, 0, 0o777);
    let off = 0, chunks = [];
    for (;;) { const b = await f.read(fd, 2048, off); if (!b || b.length === 0) break; chunks.push(b); off += b.length; }
    await f.close(fd);
    return Buffer.concat(chunks).toString('utf8');
  } catch (e) { return '[' + path + ': ' + e.message + ']'; }
}

(async () => {
  const f = await FileService.connect(host, port);
  console.log(await readAll(f, p));
  await f.disconnect();
})().catch(e => { console.error('ERR', e); process.exit(1); });
