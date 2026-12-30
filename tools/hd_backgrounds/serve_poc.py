#!/usr/bin/env python3
"""Serve only the local FF7 pack and catalog, including on an ephemeral test port."""

import argparse
import json
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
from pathlib import Path
from urllib.parse import urlsplit

OUTPUT = Path(__file__).resolve().parents[2] / "build" / "hd-poc"
ARCHIVE = "ff7-hd-poc.zip"
LATEST = "/api/mods/hd-backgrounds/latest"


class Handler(BaseHTTPRequestHandler):
    def do_GET(self):
        path = urlsplit(self.path).path
        if path in (LATEST, "/api/mods/upscale/latest"):
            catalog = json.loads((OUTPUT / "latest.json").read_text())
            catalog["url"] = f"http://127.0.0.1:{self.server.server_port}/{ARCHIVE}"
            body = json.dumps(catalog, indent=2).encode()
            kind = "application/json"
        elif path == "/" + ARCHIVE:
            body = (OUTPUT / ARCHIVE).read_bytes()
            kind = "application/zip"
        else:
            self.send_error(404)
            return
        self.send_response(200)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(body)))
        self.send_header("Cache-Control", "no-store")
        self.end_headers()
        if self.command != "HEAD":
            self.wfile.write(body)

    do_HEAD = do_GET


def server(port):
    for name in ("latest.json", ARCHIVE):
        if not (OUTPUT / name).is_file():
            raise SystemExit(f"Missing {name}. Run build_poc_pack.py first.")
    return ThreadingHTTPServer(("127.0.0.1", port), Handler)


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--port", type=int, default=8765)
    with server(parser.parse_args().port) as httpd:
        print(f"FF7_HD_SERVER=http://127.0.0.1:{httpd.server_port}", flush=True)
        try:
            httpd.serve_forever()
        except KeyboardInterrupt:
            pass
