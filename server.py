import json
import os
import subprocess
import webbrowser
from http.server import SimpleHTTPRequestHandler, ThreadingHTTPServer
from urllib.parse import urlparse

BASE_DIR = os.path.dirname(os.path.abspath(__file__))
EXE_PATH = os.path.join(BASE_DIR, "app.exe")
PORT = 5050


def get_cpp_passcode() -> str:
    if not os.path.exists(EXE_PATH):
        return "LIB-2026"
    try:
        res = subprocess.run(
            [EXE_PATH, "--get-passcode"],
            capture_output=True,
            text=True,
            timeout=5,
            cwd=BASE_DIR,
        )
        code = res.stdout.strip()
        return code if code else "LIB-2026"
    except Exception:
        return "LIB-2026"


class LibraryHandler(SimpleHTTPRequestHandler):
    def __init__(self, *args, **kwargs):
        super().__init__(*args, directory=BASE_DIR, **kwargs)

    def do_GET(self):
        parsed = urlparse(self.path)
        if parsed.path == "/api/config":
            payload = json.dumps({"librarianPasscode": get_cpp_passcode()}).encode("utf-8")
            self.send_response(200)
            self.send_header("Content-Type", "application/json; charset=utf-8")
            self.send_header("Content-Length", str(len(payload)))
            self.end_headers()
            self.wfile.write(payload)
            return

        if parsed.path == "/":
            self.path = "/library_ui.html"

        return super().do_GET()

    def log_message(self, format, *args):
        # Keep terminal clean
        return


def main():
    server = ThreadingHTTPServer(("127.0.0.1", PORT), LibraryHandler)
    url = f"http://127.0.0.1:{PORT}/"
    print(f"Library System running at {url}")
    print(f"Synced Librarian Passcode from C++: {get_cpp_passcode()}")
    webbrowser.open(url)
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nShutting down Library System...")
    finally:
        server.server_close()


if __name__ == "__main__":
    main()