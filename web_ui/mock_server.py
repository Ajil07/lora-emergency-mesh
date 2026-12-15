import json
from http.server import BaseHTTPRequestHandler, HTTPServer

messages = [{"src": 2, "text": "Base camp online. Signal clear."}]

class MeshHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/":
            self.send_response(200)
            self.send_header("Content-Type", "text/html")
            self.end_headers()
            with open("index.html", "rb") as f:
                self.wfile.write(f.read())
        elif self.path == "/messages":
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            self.end_headers()
            self.wfile.write(json.dumps(messages).encode())

    def do_POST(self):
        if self.path == "/send":
            length = int(self.headers["Content-Length"])
            body = json.loads(self.rfile.read(length))
            messages.append(body)
            self.send_response(200)
            self.end_headers()

print("Open http://localhost:8000 in your browser...")
HTTPServer(("localhost", 8000), MeshHandler).serve_forever()