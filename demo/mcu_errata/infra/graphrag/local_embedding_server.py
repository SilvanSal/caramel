from __future__ import annotations

import json
from http.server import BaseHTTPRequestHandler, ThreadingHTTPServer
import time

from sentence_transformers import SentenceTransformer

MODEL_NAME = "sentence-transformers/all-MiniLM-L6-v2"
HOST = "127.0.0.1"
PORT = 8123


class EmbeddingHandler(BaseHTTPRequestHandler):
    model: SentenceTransformer | None = None

    def log_message(self, fmt: str, *args) -> None:
        return

    def do_GET(self) -> None:
        if self.path == "/health":
            self._json(200, {"ok": True, "model": MODEL_NAME})
            return
        self._json(404, {"error": "not found"})

    def do_POST(self) -> None:
        if self.path != "/v1/embeddings":
            self._json(404, {"error": "not found"})
            return
        length = int(self.headers.get("Content-Length", "0"))
        body = json.loads(self.rfile.read(length).decode("utf-8"))
        inputs = body.get("input", [])
        if isinstance(inputs, str):
            inputs = [inputs]
        vectors = self.model.encode(inputs, normalize_embeddings=True).tolist()
        data = [
            {"object": "embedding", "index": i, "embedding": vector}
            for i, vector in enumerate(vectors)
        ]
        usage = {"prompt_tokens": sum(len(str(x).split()) for x in inputs), "total_tokens": 0}
        self._json(200, {"object": "list", "model": MODEL_NAME, "data": data, "usage": usage})

    def _json(self, status: int, payload: dict) -> None:
        raw = json.dumps(payload).encode("utf-8")
        self.send_response(status)
        self.send_header("Content-Type", "application/json")
        self.send_header("Content-Length", str(len(raw)))
        self.end_headers()
        self.wfile.write(raw)


def main() -> int:
    EmbeddingHandler.model = SentenceTransformer(MODEL_NAME)
    server = ThreadingHTTPServer((HOST, PORT), EmbeddingHandler)
    print(json.dumps({"event": "embedding_server_ready", "host": HOST, "port": PORT, "model": MODEL_NAME}), flush=True)
    try:
        server.serve_forever()
    finally:
        server.server_close()
        time.sleep(0.1)
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
