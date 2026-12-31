"""Asset-free backend and optional local Three.js browser integration."""
import json
import os
from pathlib import Path
import struct
import tempfile
import threading
import time
import unittest
import urllib.error
import urllib.request

from launch import Server
from viewer_backend import BuildCache
from preview_dependencies import DEPS, THREE, install_three


def synthetic_glb(path):
    # Original simple tetrahedron; no project assets required.
    vertices = [-1,0,-1, 1,0,-1, 0,0,1, 0,2,0]
    indices = [0,2,1, 0,1,3, 1,2,3, 2,0,3]
    binary = struct.pack("<12f12H", *vertices, *indices)
    d = {"asset":{"version":"2.0"},"scene":0,"scenes":[{"nodes":[0]}],
         "nodes":[{"name":"Synthetic","mesh":0}],"meshes":[{"primitives":[{"attributes":{"POSITION":0},"indices":1}]}],
         "buffers":[{"byteLength":len(binary)}],
         "bufferViews":[{"buffer":0,"byteOffset":0,"byteLength":48,"target":34962},
                        {"buffer":0,"byteOffset":48,"byteLength":24,"target":34963}],
         "accessors":[{"bufferView":0,"componentType":5126,"count":4,"type":"VEC3","min":[-1,0,-1],"max":[1,2,1]},
                      {"bufferView":1,"componentType":5123,"count":12,"type":"SCALAR","min":[0],"max":[3]}]}
    data = json.dumps(d).encode();data += b" " * (-len(data)%4)
    path.write_bytes(struct.pack("<4sII",b"glTF",2,12+8+len(data)+8+len(binary))+
                     struct.pack("<I4s",len(data),b"JSON")+data+struct.pack("<I4s",len(binary),b"BIN\0")+binary)


def builder(folder):
    synthetic_glb(folder / "asset.glb")
    return {"source_metrics":{"triangles":4,"vertices":4,"bones":0,"materials":[]},
            "glb_metrics":{"vertices":4,"skins":0,"joints_per_skin":[],"bytes":(folder/"asset.glb").stat().st_size},
            "timings":{"profile_import":.01,"asset_glb":.01},"export_mode":"geometry-only"}


class ViewerTest(unittest.TestCase):
    def setUp(self):
        self.temp=tempfile.TemporaryDirectory()
        self.path=Path(self.temp.name)
        self.key="source-a"
        self.cache=BuildCache(self.path/"cache",key=lambda:self.key,builder=builder)
    def tearDown(self):
        if self.cache.thread:self.cache.thread.join(3)
        self.temp.cleanup()
    def ready(self):
        self.cache.request()
        self.cache.thread.join(3)
        self.assertIsNotNone(self.cache.current)
        self.assertFalse(self.cache.busy)

    def test_cache_rebuild_and_failure(self):
        self.ready()
        first=self.cache.current["generation"]
        self.assertFalse(self.cache.request())
        reopened=BuildCache(self.path/"cache",key=lambda:self.key,builder=builder)
        self.assertEqual(reopened.current["generation"],first)
        self.key="source-b"
        self.assertTrue(self.cache.status()["stale"])
        self.assertTrue(self.cache.request())
        self.cache.thread.join(3)
        second=self.cache.current["generation"]
        self.assertNotEqual(first,second)
        self.assertFalse(self.cache.status()["stale"])
        def fail(_):raise RuntimeError("test failure")
        self.cache.builder=fail
        self.assertTrue(self.cache.request(force=True));self.cache.thread.join(3)
        self.assertEqual(self.cache.current["generation"],second)
        self.assertIn("test failure",self.cache.status()["error"])

    def test_http_and_origin(self):
        self.ready()
        server=Server(("127.0.0.1",0),self.path,self.cache)
        t=threading.Thread(target=server.serve_forever,daemon=True);t.start()
        origin=f"http://127.0.0.1:{server.server_port}"
        try:
            self.assertIn(b"3D Assets Lab",urllib.request.urlopen(origin).read())
            status=json.load(urllib.request.urlopen(origin+"/api/status"))
            g=status["current"]["generation"]
            self.assertEqual(urllib.request.urlopen(origin+"/api/model.glb?generation="+g).read(4),b"glTF")
            with self.assertRaises(urllib.error.HTTPError) as err:
                urllib.request.urlopen(urllib.request.Request(origin+"/api/rebuild",method="POST"))
            self.assertEqual(err.exception.code,403)
            with self.assertRaises(urllib.error.HTTPError) as err:
                urllib.request.urlopen(origin+"/vendor/../../lab.py")
            self.assertEqual(err.exception.code,404)
            req=urllib.request.Request(origin+"/api/rebuild",method="POST",headers={"Origin":origin})
            self.assertEqual(urllib.request.urlopen(req).status,202)
        finally:
            server.shutdown();server.server_close();t.join()

    @unittest.skipUnless(os.environ.get("HOB_TEST_BROWSER")=="1","opt-in local browser integration")
    def test_browser(self):
        from playwright.sync_api import sync_playwright, expect
        self.ready()
        vendor=install_three()
        server=Server(("127.0.0.1",0),vendor,self.cache)
        t=threading.Thread(target=server.serve_forever,daemon=True);t.start()
        origin=f"http://127.0.0.1:{server.server_port}"
        try:
            with sync_playwright() as pw:
                options={"headless":True,"args":["--use-angle=swiftshader","--enable-unsafe-swiftshader","--no-sandbox"]}
                if os.environ.get("CHROMIUM_PATH"):options["executable_path"]=os.environ["CHROMIUM_PATH"]
                browser=pw.chromium.launch(**options)
                page=browser.new_page(viewport={"width":1280,"height":720})
                errors=[];page.on("pageerror",lambda e: errors.append(str(e)))
                page.goto(origin)
                expect(page.locator("#engineState")).to_have_text("Ready",timeout=20000)
                self.assertEqual(page.locator("#viewport canvas").count(),1)
                expect(page.locator("#metadata")).to_contain_text("Triangles")
                canvas=page.locator("#viewport canvas").bounding_box()
                x,y=canvas["x"]+canvas["width"]/2,canvas["y"]+canvas["height"]/2
                page.mouse.move(x,y);page.mouse.down();page.mouse.move(x+55,y+25,steps=6);page.mouse.up()
                page.mouse.move(x,y);page.mouse.down(button="right");page.mouse.move(x+15,y+10,steps=6);page.mouse.up(button="right")
                page.mouse.wheel(0,-120)
                page.locator("#frame").click()
                page.locator("#wire").click();self.assertEqual(page.locator("#wire").get_attribute("aria-pressed"),"true")
                page.locator("#ortho").click();page.locator("#view").select_option("top");page.locator("#frame").click()
                page.locator("#grid").click();page.locator("#axes").click()
                page.locator("#resetCam").click();self.assertEqual(page.locator("#persp").get_attribute("aria-pressed"),"true")
                page.locator('[data-panel="monitor"]').click();self.assertEqual(page.locator("#workspace").get_attribute("data-maximized"),"monitor")
                page.keyboard.press("Escape");self.assertIsNone(page.locator("#workspace").get_attribute("data-maximized"))
                page.locator("#resetWorkspace").click()
                split=page.locator("#columnSplitter").bounding_box()
                page.mouse.move(split["x"]+4,split["y"]+35);page.mouse.down()
                page.mouse.move(split["x"]+65,split["y"]+35,steps=5);page.mouse.up()
                self.assertGreater(page.locator(".library").bounding_box()["width"],400)
                page.locator("#resetWorkspace").click()
                generation=self.cache.current["generation"]
                page.locator("#rebuild").click();expect(page.locator("#engineState")).to_have_text("Ready",timeout=15000)
                self.cache.thread.join(3)
                next_generation=self.cache.current["generation"]
                self.assertNotEqual(next_generation,generation)
                expect(page.locator("#viewport")).to_have_attribute("data-generation",next_generation,timeout=15000)
                expect(page.locator("#engineState")).to_have_text("Ready")
                page.locator("#solid").click();page.locator("#grid").click();page.locator("#axes").click()
                page.locator("#resetCam").click()
                self.assertEqual(page.evaluate("document.documentElement.scrollHeight"),720)
                if os.environ.get("HOB_SCREENSHOT"):page.screenshot(path=os.environ["HOB_SCREENSHOT"])
                self.assertEqual(errors,[])
                browser.close()
        finally:
            server.shutdown();server.server_close();t.join()


if __name__=="__main__":unittest.main()
