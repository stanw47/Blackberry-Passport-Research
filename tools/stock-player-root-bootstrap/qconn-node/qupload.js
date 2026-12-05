const fs = require('fs');
const { FileService, OpenFlags } = require('qconn');

const host = process.env.BB_HOST || '169.254.0.1';
const port = parseInt(process.env.BB_QCONN_PORT || '8000', 10);
const local = process.argv[2];
const remote = process.argv[3];

async function put(f, r, l) {
  try { await f.delete(r); } catch (e) {}
  const fd = await f.open(r, OpenFlags.O_WRONLY | OpenFlags.O_CREAT | OpenFlags.O_TRUNC, 0o777);
  const data = fs.readFileSync(l);
  for (let off = 0; off < data.length; off += 2048)
    await f.write(fd, data.subarray(off, Math.min(off + 2048, data.length)), off);
  await f.close(fd);
  console.log('uploaded', r, data.length);
}

(async () => {
  const f = await FileService.connect(host, port);
  await put(f, remote, local);
  await f.disconnect();
})().catch(e => { console.error('ERR', e); process.exit(1); });
