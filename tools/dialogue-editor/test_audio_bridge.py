"""Loopback tests; native parity is opt-in with local extracted assets."""
import base64
import json
import os
from pathlib import Path
import tempfile
import threading
import time
import unittest
from unittest.mock import patch
from urllib.error import HTTPError
from urllib.request import Request, urlopen

import start
from audio_bridge import AudioBridge, load_engine


class FakeStream:
    rate, frames, silent = 32000, 544, False

    def __init__(self):
        self._cancel = threading.Event()

    @property
    def cancelled(self):
        return self._cancel.is_set()

    def cancel(self):
        self._cancel.set()

    def __enter__(self):
        return self

    def __exit__(self, *args):
        self.cancel()

    def __iter__(self):
        for _ in range(4):
            if self.cancelled:
                return
            yield bytes((1, 0, 2, 0)) * self.frames


class FakeEngine:
    catalog = {0x6880: "NA_SE_VO_TEST_GREETING"}

    def stream(self, ident, **settings):
        self.latest = ident, settings
        return FakeStream()


class Harness:
    def __init__(self, audio, previews=None):
        self.server = start.ThreadingHTTPServer(("127.0.0.1", 0), start.Handler)
        self.server.audio = audio
        self.server.previews = previews or {}
        self.thread = threading.Thread(target=self.server.serve_forever, daemon=True)
        self.thread.start()
        self.url = f"http://127.0.0.1:{self.server.server_port}"

    def close(self):
        self.server.audio.cancel()
        self.server.shutdown()
        self.thread.join()
        self.server.server_close()

    def post(self, endpoint="/audio/play", origin=True, **args):
        request = Request(self.url+endpoint, data=json.dumps(args).encode(),
                          headers={"Content-Type": "application/json",
                                   "Origin": self.url if origin else "https://example.com"})
        return urlopen(request, timeout=30)

    def play(self, **args):
        return self.post(**{"request": str(time.monotonic_ns()), "id": 0x6880,
                            "spec": 0, "echo": 0, "seed": 1, **args})

    def catalog(self):
        with urlopen(self.url+"/catalog.json") as response:
            return json.load(response)


def consume(response):
    with response:
        messages = [json.loads(line) for line in response]
    return messages, b"".join(base64.b64decode(m["data"], validate=True)
                              for m in messages if m["type"] == "pcm")


class BridgeTests(unittest.TestCase):
    def setUp(self):
        self.engine = FakeEngine()
        self.harness = Harness(AudioBridge(self.engine, {0: "Default", 4: "Echo"}))
        self.addCleanup(self.harness.close)

    def test_metadata_and_mixed_pcm(self):
        catalog = self.harness.catalog()
        self.assertEqual(catalog["mixed"], {"NA_SE_VO_TEST_GREETING": 0x6880})
        self.assertTrue(catalog["engineAvailable"])
        with urlopen(self.harness.url+"/audio-preview.js") as response:
            self.assertIn(b"DialoguePreview", response.read())
        messages, pcm = consume(self.harness.play(spec=4, echo=5, seed=9))
        self.assertEqual(messages[0], {"type": "format", "rate": 32000, "channels": 2})
        self.assertEqual(messages[-1], {"type": "done", "frames": 2176, "silent": False})
        self.assertEqual(pcm, bytes((1, 0, 2, 0))*2176)
        self.assertEqual(self.engine.latest, (0x6880, dict(spec=4, echo=5, seed=9, mix="full", live=True)))

    def test_invalid_requests_and_save_separation(self):
        for params in ({"id": -1}, {"spec": 99}, {"echo": 128}, {"seed": -1}, {"id": True}):
            with self.assertRaises(HTTPError) as err:
                self.harness.play(**params)
            self.assertEqual(err.exception.code, 400)
        with self.assertRaises(HTTPError) as err:
            self.harness.play(origin=False)
        self.assertEqual(err.exception.code, 403)
        with patch.object(start, "write_messages", return_value="saved") as save:
            with self.harness.post("/save", messages=[]) as response:
                self.assertEqual(response.read(), b"saved")
            save.assert_called_once()

    def test_token_scoped_cancellation(self):
        bridge = self.harness.server.audio
        _, first = bridge.open(dict(request="first", id=0x6880, spec=0, echo=0, seed=0))
        _, second = bridge.open(dict(request="second", id=0x6880, spec=0, echo=0, seed=1))
        self.assertTrue(first.cancelled)
        with self.harness.post("/audio/cancel", request="first") as response:
            self.assertFalse(json.load(response)["cancelled"])
        self.assertFalse(second.cancelled)
        with self.harness.post("/audio/cancel", request="second") as response:
            self.assertTrue(json.load(response)["cancelled"])
        self.assertTrue(second.cancelled)

    def test_raw_only_fallback(self):
        with tempfile.TemporaryDirectory() as folder:
            wav = Path(folder)/"test.wav"
            wav.write_bytes(b"RIFF-fixture")
            harness = Harness(AudioBridge(), {"NA_SE_VO_TEST_GREETING": wav})
            try:
                catalog = harness.catalog()
                self.assertFalse(catalog["engineAvailable"])
                self.assertEqual(catalog["previews"], ["NA_SE_VO_TEST_GREETING"])
                with urlopen(harness.url+"/preview/NA_SE_VO_TEST_GREETING") as response:
                    self.assertEqual(response.read(), b"RIFF-fixture")
                with self.assertRaises(HTTPError) as err:
                    harness.play()
                self.assertEqual(err.exception.code, 503)
            finally:
                harness.close()


@unittest.skipUnless(os.environ.get("Z64_TEST_NATIVE") == "1", "requires local build/assets")
class NativeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.harness = Harness(load_engine(build=False))

    @classmethod
    def tearDownClass(cls):
        cls.harness.close()

    def test_finite_pcm_matches_engine(self):
        engine = self.harness.server.audio.engine
        self.assertEqual(len(self.harness.catalog()["mixed"]), 1153)
        for ident, spec, echo, seed in [(0x6880, 0, 0, 1), (0x3900, 4, 22, 1),
                                       (0x6800, 16, 0, 9), (0x4809, 0, 0, 1)]:
            with self.subTest(id=hex(ident), spec=spec):
                messages, pcm = consume(self.harness.play(id=ident, spec=spec, echo=echo, seed=seed))
                with engine.stream(ident, spec=spec, echo=echo, seed=seed, mix="full") as ref:
                    expected = b"".join(ref)
                self.assertEqual(messages[-1]["type"], "done")
                self.assertEqual(pcm, expected)

    def test_sustained_cancel(self):
        token = "sustained"
        with self.harness.play(id=0x2857, request=token) as response:
            self.assertEqual(json.loads(response.readline())["type"], "format")
            self.assertEqual(json.loads(response.readline())["type"], "pcm")
            with self.harness.post("/audio/cancel", request=token) as cancel:
                self.assertTrue(json.load(cancel)["cancelled"])
            lines = [json.loads(line) for line in response]
            self.assertNotIn("done", [line["type"] for line in lines])
        self.assertIsNone(self.harness.server.audio.active)


if __name__ == "__main__":
    unittest.main()
