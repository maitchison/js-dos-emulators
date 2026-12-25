// The play page's controller end to end (fury-jc85f), an integration check: the
// site's real player page in headless Chrome with a stand-in controller in
// navigator.getGamepads, and a bundle whose game is set to the joystick and
// goes straight into a race. Pictures at fixed times show whether the car left
// the grid; run it with rt and with none and compare them.
//
//   node padcheck.mjs SITE_DIR BUNDLE OUTDIR rt[@seconds]|none [SECONDS [key@seconds ...]]
//
// SITE_DIR is a site folder whose play page is static/play (a beta clone with
// the emulator and gamepad.js in). BUNDLE stands in for roms/airtime.jsdos, its
// game line e.g. airtime.exe --race=track11 --controller=joystick. rt holds the
// right trigger, from the given second on (the game takes the axes' rest when it
// finds the stick, so a trigger held then is its rest); none has no controller. Keys (enter,
// esc, up, down, left, right, space, or a letter) are pressed at their times,
// to reach a race from the title. Writes OUTDIR/<mode>-<seconds>s.png every
// 5 s and <mode>.json, the page's console.
import {spawn} from 'node:child_process';
import {createServer} from 'node:http';
import {mkdtemp, readFile, writeFile, mkdir} from 'node:fs/promises';
import {tmpdir} from 'node:os';
import {join, normalize, extname} from 'node:path';

const [site, bundle, out, how = 'rt', secs = '60', ...script] = process.argv.slice(2);
const [mode, holdAt = '0'] = how.split('@');
if (!site || !bundle || !out) {
  console.error('usage: node padcheck.mjs SITE_DIR BUNDLE OUTDIR rt|none [SECONDS]');
  process.exit(2);
}
const delay = ms => new Promise(r => setTimeout(r, ms));
await mkdir(out, {recursive: true});

const TYPES = {'.html': 'text/html', '.js': 'text/javascript', '.mjs': 'text/javascript', '.css': 'text/css',
  '.wasm': 'application/wasm', '.json': 'application/json', '.jpg': 'image/jpeg', '.png': 'image/png'};
const server = createServer(async (req, res) => {
  const path = decodeURIComponent(req.url.split('?')[0]);
  const file = path === '/play/roms/airtime.jsdos' && bundle !== '-' ? bundle : join(site, 'static', normalize(path));
  try {
    const body = await readFile(file);
    res.writeHead(200, {'Cache-Control': 'no-store', 'Content-Type': TYPES[extname(file)] || 'application/octet-stream'})
      .end(body);
  } catch {
    res.writeHead(404).end('not found');
  }
});
await new Promise(r => server.listen(0, '127.0.0.1', r));
const url = `http://127.0.0.1:${server.address().port}/play/player.html?game=${process.env.GAME || 'airtime'}`;

// before any of the page's own scripts
const STAND_IN = `(() => {
  const present = ${JSON.stringify(mode)} === 'rt', holdAt = ${Number(holdAt) * 1000};
  const button = on => ({pressed: on, touched: on, value: on ? 1 : 0});
  const pad = {id: 'padcheck', index: 0, connected: true, mapping: 'standard', timestamp: 0,
    axes: [0, 0, 0, 0], buttons: Array.from({length: 17}, () => button(false))};
  Object.defineProperty(Navigator.prototype, 'getGamepads', {configurable: true, value: () => {
    pad.buttons[7] = button(performance.now() >= holdAt);
    return present ? [pad, null, null, null] : [null, null, null, null];
  }});
  console.log('padcheck: stand-in controller, ' + (present ? 'right trigger held from ' + holdAt / 1000 + ' s' : 'none'));
})();`;

const profile = await mkdtemp(join(tmpdir(), 'padcheck-'));
const proc = spawn('/opt/google/chrome/chrome', ['--headless=new', '--no-sandbox', '--disable-dev-shm-usage',
  '--disable-background-timer-throttling', '--autoplay-policy=no-user-gesture-required', '--mute-audio', '--host-resolver-rules=MAP * ~NOTFOUND, EXCLUDE 127.0.0.1',
  '--remote-debugging-port=0', `--user-data-dir=${profile}`, '--window-size=900,760', 'about:blank'], {stdio: 'ignore'});
let port;
for (let i = 0; i < 200 && !port; i++) {
  try { port = Number((await readFile(join(profile, 'DevToolsActivePort'), 'utf8')).split('\n')[0]); }
  catch { await delay(50); }
}
const target = await (await fetch(`http://127.0.0.1:${port}/json/new?about:blank`, {method: 'PUT'})).json();
const ws = new WebSocket(target.webSocketDebuggerUrl);
await new Promise((r, j) => { ws.onopen = r; ws.onerror = j; });
let id = 0;
const pending = new Map(), lines = [];
ws.onmessage = e => {
  const m = JSON.parse(e.data);
  if (m.id) { const p = pending.get(m.id); pending.delete(m.id); m.error ? p.reject(new Error(JSON.stringify(m.error))) : p.resolve(m.result); }
  else if (m.method === 'Runtime.consoleAPICalled' && lines.length < 400) {
    const text = m.params.args.map(a => a.value ?? a.description).join(' ');
    // the network layer's socket chatter would fill the log
    if (!/^\d+ -> /.test(text)) lines.push(text);
  }
  else if (m.method === 'Runtime.exceptionThrown') lines.push('EXCEPTION ' + JSON.stringify(m.params.exceptionDetails).slice(0, 300));
};
const send = (method, params = {}) => new Promise((resolve, reject) => {
  pending.set(++id, {resolve, reject}); ws.send(JSON.stringify({id, method, params}));
});
const KEYS = {up: ['ArrowUp', 38], down: ['ArrowDown', 40], left: ['ArrowLeft', 37], right: ['ArrowRight', 39],
  enter: ['Enter', 13], esc: ['Escape', 27], space: [' ', 32]};
async function press(k) {
  const [key, code] = KEYS[k] || [k, k.toUpperCase().charCodeAt(0)];
  const codeName = KEYS[k] ? (k === 'space' ? 'Space' : key) : 'Key' + k.toUpperCase();
  for (const type of ['keyDown', 'keyUp']) {
    await send('Input.dispatchKeyEvent', {type, key, code: codeName, windowsVirtualKeyCode: code, nativeVirtualKeyCode: code});
    await delay(type === 'keyDown' ? 120 : 10);
  }
}
const evaluate = async expr => (await send('Runtime.evaluate', {expression: expr, returnByValue: true, awaitPromise: true})).result.value;

try {
  await send('Runtime.enable');
  await send('Page.enable');
  await send('Page.addScriptToEvaluateOnNewDocument', {source: STAND_IN});
  await send('Page.navigate', {url});
  await delay(4000);
  // the js-dos player may wait for a click on its start screen
  const box = JSON.parse(await evaluate(`(() => { const r = document.getElementById('app').getBoundingClientRect(); return JSON.stringify({x: r.x + r.width / 2, y: r.y + r.height / 2}); })()`));
  for (const type of ['mousePressed', 'mouseReleased'])
    await send('Input.dispatchMouseEvent', {type, x: box.x, y: box.y, button: 'left', clickCount: 1});
  const t0 = Date.now();
  const presses = script.map(s => { const [k, at] = s.split('@'); return {k, at: Number(at) * 1000}; });
  for (const p of presses) setTimeout(() => press(p.k).catch(() => {}), p.at);
  const every = Number(process.env.PADCHECK_EVERY || 5);
  for (let t = every; t <= Number(secs); t += every) {
    await delay(t * 1000 - (Date.now() - t0));
    const r = await send('Page.captureScreenshot', {format: 'png'});
    await writeFile(join(out, `${process.env.NAME || mode}-${t.toFixed(1).padStart(5, "0")}s.png`), Buffer.from(r.data, 'base64'));
  }
} finally {
  await writeFile(join(out, `${process.env.NAME || mode}.json`), JSON.stringify({mode, console: lines}, null, 1));
  ws.close();
  proc.kill();
  server.close();
}
