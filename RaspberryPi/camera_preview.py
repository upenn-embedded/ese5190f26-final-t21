#!/usr/bin/env python3
"""Serve a local live MJPEG preview from a Raspberry Pi camera."""

import io
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer

from picamera2 import Picamera2


HOST = "127.0.0.1"
PORT = 8000
BOUNDARY = b"frame"


class PreviewHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        if self.path == "/":
            page = b"""<!doctype html>
<html><head><title>Raspberry Pi Camera Preview</title></head>
<body style="margin:0;background:#111;color:#eee;font:16px sans-serif;text-align:center">
<h2>Raspberry Pi Camera Preview</h2>
<img src="/stream.mjpg" style="max-width:100%;height:auto">
</body></html>"""
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
            self.send_header("Content-Length", str(len(page)))
            self.end_headers()
            self.wfile.write(page)
            return

        if self.path != "/stream.mjpg":
            self.send_error(404)
            return

        self.send_response(200)
        self.send_header(
            "Content-Type",
            f"multipart/x-mixed-replace; boundary={BOUNDARY.decode()}",
        )
        self.send_header("Cache-Control", "no-cache")
        self.end_headers()

        camera = self.server.camera
        while True:
            jpeg = io.BytesIO()
            camera.capture_file(jpeg, format="jpeg")
            frame = jpeg.getvalue()
            self.wfile.write(b"--" + BOUNDARY + b"\r\n")
            self.wfile.write(b"Content-Type: image/jpeg\r\n")
            self.wfile.write(f"Content-Length: {len(frame)}\r\n\r\n".encode())
            self.wfile.write(frame + b"\r\n")

    def log_message(self, format_string, *args):
        print(f"Preview: {args[0]}")


def main():
    camera = Picamera2()
    camera.configure(
        camera.create_video_configuration(
            main={"size": (640, 480), "format": "RGB888"}
        )
    )
    camera.start()

    server = ThreadingHTTPServer((HOST, PORT), PreviewHandler)
    server.camera = camera
    print(f"Camera preview: http://{HOST}:{PORT}/ (Ctrl+C to stop)")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        print("\nStopping camera preview.")
    finally:
        server.server_close()
        camera.stop()
        camera.close()


if __name__ == "__main__":
    main()
