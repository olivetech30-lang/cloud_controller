from http.server import BaseHTTPRequestHandler
import json

DELAY_MIN = 500
DELAY_MAX = 5000

current_delay = 1000   # Default

class handler(BaseHTTPRequestHandler):

    def _send_json(self, data, status=200):
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.end_headers()
        self.wfile.write(json.dumps(data).encode())

    def do_GET(self):
        global current_delay
        self._send_json({ "delay": current_delay })

    def do_POST(self):
        global current_delay
        content_length = int(self.headers["Content-Length"])
        body = json.loads(self.rfile.read(content_length))

        new_delay = body.get("delay", current_delay)
        new_delay = max(DELAY_MIN, min(DELAY_MAX, int(new_delay)))

        current_delay = new_delay

        self._send_json({ "delay": current_delay })
