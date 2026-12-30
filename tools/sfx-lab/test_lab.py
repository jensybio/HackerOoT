"""Integration checks with real local engine assets; no browser dependency."""
import base64
import json
import threading
import time
import unittest
from urllib.error import HTTPError
from urllib.request import Request, urlopen

from start import Server, playback
import decode
import run_task
import sfx_scan
import source_index


class LabTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        cls.server = Server(("127.0.0.1", 0), playback.Engine())
        cls.thread = threading.Thread(target=cls.server.serve_forever, daemon=True)
        cls.thread.start()
        cls.url = f"http://127.0.0.1:{cls.server.server_port}"
        cls.reference = run_task.prepare_runner("seq0")

    @classmethod
    def tearDownClass(cls):
        cls.server.shutdown()
        cls.thread.join()
        cls.server.server_close()

    def post(self, endpoint="/api/play", **args):
        data = {"request": str(time.monotonic_ns()), "id": 0x6880,
                "spec": 0, "echo": 0, "mix": "full", **args}
        return urlopen(Request(self.url + endpoint, data=json.dumps(data).encode(),
                               headers={"Content-Type": "application/json"}), timeout=70)

    def test_catalog(self):
        with urlopen(self.url + "/api/catalog") as response:
            data = json.load(response)
        by_id = {s["id"]: s for s in data["sounds"]}
        self.assertIn(0x6880, by_id)
        self.assertEqual(len(by_id[0x0800]["presets"]), 4)
        self.assertEqual(by_id[0x6880]["presets"], [])
        self.assertEqual(by_id[0x3858]["presets"][0]["duration"], .95)
        self.assertEqual(list(range(18)), [s["id"] for s in data["specs"]])
        for path in ("/", "/app.js", "/workspace.js", "/style.css"):
            with urlopen(self.url + path) as response:
                self.assertTrue(response.read())

    def test_sequence_inspector(self):
        with self.post("/api/analyze", id=0x3900, seed=1) as response:
            data = json.load(response)
        self.assertEqual(data["id"], 0x3900)
        self.assertEqual(data["seed"], 1)
        self.assertEqual(data["unmappedUpdates"], 0)
        self.assertEqual(len(data["channels"][0]["layers"]), 2)
        self.assertTrue(data["finished"])
        with self.assertRaises(HTTPError) as error:
            self.post("/api/analyze", id=0x3900, seed=-1)
        self.assertEqual(error.exception.code, 400)

    def test_source_index_and_raw(self):
        sounds = {s["id"]: s for s in self.server.catalog["sounds"]}
        self.assertEqual(len(sounds[0x6800]["sources"]), 4)
        self.assertEqual(len(sounds[0x6803]["sources"]), 2)
        self.assertEqual(len(sounds[0x5800]["sources"]), 6)
        self.assertEqual(sounds[0x0800]["sources"], ["SampleBank_0_SAMPLE_0_20_Off"])
        self.assertEqual(sounds[0x687C]["sources"], [])
        for source in ("SampleBank_0_SAMPLE_0_115_Off", "SampleBank_0_SAMPLE_0_201_Off", "wave-2"):
            if not self.server.catalog["sourceMeta"][source]["available"]:
                continue
            with self.post("/api/source", source=source) as response:
                messages = [json.loads(line) for line in response]
            rate, mono = source_index.decode_source(source)
            self.assertEqual(messages[0], {"type": "format", "channels": 2, "rate": rate})
            pcm = b"".join(base64.b64decode(m["data"], validate=True)
                           for m in messages if m["type"] == "pcm")
            self.assertEqual(pcm, b"".join(mono[i:i+2]*2 for i in range(0,len(mono),2)))
            self.assertEqual(messages[-1]["sources"], [source])
            self.assertEqual(messages[-1]["frames"], len(mono)//2)
        for source in ("../../etc/passwd", "wave-8", ["wave-2"]):
            with self.assertRaises(HTTPError) as err:
                self.post("/api/source", source=source)
            self.assertEqual(err.exception.code, 400)

    def test_requests(self):
        for args in ({"spec": 18}, {"echo": 128}, {"id": 0}, {"mix": "other"}, {"seed": -1}, {"seed": 4294967296}, {"preset": "child-walk"}, {"preset": "bad"}):
            with self.assertRaises(HTTPError) as err:
                self.post(**args)
            self.assertEqual(err.exception.code, 400)
        with self.assertRaises(HTTPError) as err:
            urlopen(Request(self.url + "/api/catalog", headers={"Origin": "https://example.com"}))
        self.assertEqual(err.exception.code, 403)

    def test_pcm(self):
        cases = ((0x6880, 4, 96, "full"), (0x6880, 16, 0, "dry"),
                 (0x6880, 11, 48, "wet"), (0x4809, 0, 0, "dry"),
                 (0x3900, 0, 96, "full"), (0x2857, 0, 0, "dry"))
        for ident, spec, echo, mix in cases:
            with self.subTest(id=hex(ident), spec=spec, mix=mix):
                args = dict(spec=spec, echo=echo, mix=mix)
                expected = decode.little_endian(sfx_scan.playback(self.reference, ident, **args)[0])
                t = time.perf_counter()
                with self.post(id=ident, **args) as response:
                    fmt = json.loads(response.readline())
                    self.assertEqual(fmt, {"type": "format", "channels": 2, "rate": 22050 if spec == 16 else 32000})
                    pcm = bytearray()
                    done = None
                    first = None
                    for line in response:
                        msg = json.loads(line)
                        if msg["type"] == "pcm":
                            if first is None:
                                first = time.perf_counter() - t
                            pcm.extend(base64.b64decode(msg["data"], validate=True))
                        else:
                            done = msg
                self.assertEqual(pcm, expected)
                self.assertEqual(done["type"], "done")
                self.assertEqual(done["frames"] * 4, len(pcm))
                self.assertTrue(done["sources"])
                print(f"[PASS] {ident:#06x} spec {spec} {mix}: byte identical, first PCM {first*1000:.0f} ms")

    def test_compatibility(self):
        for ident in sorted(sfx_scan.FORMERLY_BLOCKED_IDS | sfx_scan.EMPTY_CHANNEL_IDS | {0x687C}):
            silent = ident not in sfx_scan.FORMERLY_BLOCKED_IDS
            for spec, echo, mix in ((0, 0, "dry"), (4, 96, "full")):
                with self.subTest(id=hex(ident), spec=spec):
                    settings = dict(spec=spec, echo=echo, mix=mix)
                    expected = decode.little_endian(sfx_scan.playback(self.reference, ident, **settings)[0])
                    with self.post(id=ident, **settings) as response:
                        messages = [json.loads(line) for line in response]
                    self.assertEqual(messages[0]["type"], "format")
                    end = messages[-1]
                    self.assertEqual(end["type"], "done")
                    self.assertEqual(end["silent"], silent)
                    pcm = b"".join(base64.b64decode(m["data"], validate=True)
                                   for m in messages if m["type"] == "pcm")
                    self.assertEqual(pcm, expected)
                    self.assertEqual(len(pcm), end["frames"]*4)
                    self.assertEqual(bool(any(pcm)), not silent)
                    self.assertEqual(end["sources"], [] if silent else ["SampleBank_0_SAMPLE_0_326_Off"])
        print("[PASS] Eight compatibility routes in dry and Fever Dream through HTTP")

    def test_seeded_playback(self):
        takes = []
        for seed in (1, 5, 1):
            settings = dict(id=0x6800, seed=seed, live=True, mix="dry")
            with self.post(**settings) as response:
                messages = [json.loads(line) for line in response]
            self.assertEqual(messages[-1]["type"], "done")
            pcm = b"".join(base64.b64decode(m["data"], validate=True)
                           for m in messages if m["type"] == "pcm")
            self.assertEqual(pcm, decode.little_endian(sfx_scan.playback(
                self.reference, 0x6800, seed=seed, mix="dry")[0]))
            takes.append(pcm)
        self.assertEqual(takes[0], takes[2])
        self.assertTrue(takes[0] != takes[1], "Different known variants produced identical PCM")

    def test_live_release(self):
        rid = "live-release-test"
        pcm = bytearray()
        released = False
        with self.post(request=rid, id=0x2857, live=True, mix="dry") as response:
            fmt = json.loads(response.readline())
            self.assertEqual(fmt["rate"], 32000)
            begin = time.monotonic()
            for line in response:
                msg = json.loads(line)
                if msg["type"] == "pcm":
                    pcm.extend(base64.b64decode(msg["data"], validate=True))
                    if not released and len(pcm) >= 5 * 32000 * 4:
                        with self.post("/api/release", request=rid) as result:
                            self.assertTrue(json.load(result)["released"])
                        released = True
                else:
                    end = msg
            self.assertGreater(time.monotonic() - begin, 4)
        self.assertTrue(released)
        self.assertEqual(end["type"], "done")
        self.assertGreater(end["stop"], 4.8)
        self.assertEqual(end["frames"]*4, len(pcm))
        when = end["stop"] + 184 / 32000
        expected = decode.little_endian(sfx_scan.playback(self.reference, 0x2857, stop=when)[0])
        self.assertEqual(pcm, expected)
        print("[PASS] HTTP live release after five seconds, authentic tail and byte parity")

    def test_live_timed_and_silent(self):
        for ident, stop in ((0x2857, 1.5), (0x687C, None), (0x6880, None)):
            with self.subTest(id=hex(ident)):
                with self.post(id=ident, live=True, spec=0, mix="dry", stop=stop) as response:
                    messages = [json.loads(line) for line in response]
                pcm = b"".join(base64.b64decode(m["data"], validate=True)
                               for m in messages if m["type"] == "pcm")
                expected = decode.little_endian(sfx_scan.playback(self.reference, ident, stop=stop)[0])
                self.assertEqual(pcm, expected)
                self.assertEqual(messages[-1]["type"], "done")
                self.assertEqual(messages[-1]["silent"], ident == 0x687C)
        with self.assertRaises(HTTPError) as err:
            self.post(live=True, stop=61)
        self.assertEqual(err.exception.code, 400)

    def test_gameplay_presets(self):
        for ident, preset, stop in ((0x0800, "adult-run", 1.5),
                                    (0x3858, "dodongo-breath", None)):
            settings = dict(preset=preset, stop=stop, mix="dry")
            with self.post(id=ident, live=True, **settings) as response:
                messages = [json.loads(line) for line in response]
            self.assertEqual(messages[-1]["type"], "done")
            self.assertIsNotNone(messages[-1]["stop"])
            pcm = b"".join(base64.b64decode(m["data"], validate=True)
                           for m in messages if m["type"] == "pcm")
            self.assertEqual(pcm, decode.little_endian(sfx_scan.playback(
                self.reference, ident, **settings)[0]))

    def test_cancel(self):
        rid = "cancel-test"
        with self.post(request=rid, id=0x2857, spec=4, echo=96, live=True) as response:
            self.assertEqual(json.loads(response.readline())["type"], "format")
            with self.post("/api/cancel", request=rid) as result:
                self.assertTrue(json.load(result)["cancelled"])
            self.assertEqual(json.loads(list(response)[-1])["type"], "cancelled")


if __name__ == "__main__":
    unittest.main()
