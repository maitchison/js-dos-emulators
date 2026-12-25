#!/usr/bin/env python3
"""runpage.py DIR PAGE OUT.json [VAR] [SECS]: serve DIR, open PAGE in headless Chrome with no outside network, and save window.VAR once its .done is set"""
import sys, json, os, threading, time, http.server, functools
sys.path.insert(0, os.path.expanduser('~/fury/hdrv/py'))
import browsers, cdp
d, page, out = sys.argv[1:4]; d = os.path.abspath(d); var = sys.argv[4] if len(sys.argv) > 4 else 'report'; secs = float(sys.argv[5]) if len(sys.argv) > 5 else 90
class H(http.server.SimpleHTTPRequestHandler):
    extensions_map = {**http.server.SimpleHTTPRequestHandler.extensions_map, '.wasm': 'application/wasm', '.mjs': 'text/javascript'}
    def log_message(self, *a): pass
    def do_POST(self):
        open(os.path.join(d, os.path.basename(self.path.split('?')[1])), 'wb').write(self.rfile.read(int(self.headers['Content-Length'])))
        self.send_response(200); self.end_headers()
s = http.server.ThreadingHTTPServer(('127.0.0.1', 0), functools.partial(H, directory=d)); threading.Thread(target=s.serve_forever, daemon=True).start()
log = open(out + '.log', 'wb')
b = browsers.Browser('chrome', 'about:blank', log, size=(900, 760), pipe=True, extra=('--host-resolver-rules=MAP * ~NOTFOUND, EXCLUDE 127.0.0.1', '--disable-background-timer-throttling'))
try:
    p = cdp.Pipe(*b.pipe); t = p.attach_page(); p.call('Runtime.enable', session=t); p.call('Page.enable', session=t)
    p.call('Page.navigate', {'url': f'http://127.0.0.1:{s.server_address[1]}/{page}'}, session=t)
    ev = lambda e: p.call('Runtime.evaluate', {'expression': e, 'returnByValue': True}, session=t)['result'].get('value')
    end = time.time() + secs
    while time.time() < end and not ev(f'!!(window.{var} && window.{var}.done)'): time.sleep(.5)
    # a game's ci object is not JSON
    r = ev(f'JSON.stringify(window.{var} || null, (k, v) => k === "ci" ? undefined : v)')
    shot = p.call('Page.captureScreenshot', {'format': 'png'}, session=t); import base64
    open(out[:-5] + '.png', 'wb').write(base64.b64decode(shot['data'])); open(out, 'w').write(r or 'null')
    lines = []
    while (m := p.next(0.01)):
        if m.get('method') in ('Runtime.consoleAPICalled', 'Runtime.exceptionThrown'): lines.append(json.dumps(m['params'].get('args') or m['params'].get('exceptionDetails'))[:300])
    open(out + '.log', 'a').write('\n'.join(lines)); print(out, 'done' if json.loads(r or 'null') and json.loads(r).get('done') else 'NOT DONE')
finally:
    b.stop(); s.shutdown()
