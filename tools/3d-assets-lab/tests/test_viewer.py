"""Asset-free backend and optional local Three.js browser integration."""
import base64
import copy
import json
import os
from pathlib import Path
import struct
import tempfile
import threading
import time
import unittest
from unittest.mock import patch
import urllib.error
import urllib.request

from types import SimpleNamespace
from adapters.preview_materials import tile_axis
from launch import Server
from viewer_backend import BuildCache, REQUIRED_STAGES, completed_build
from preview_dependencies import DEPS, THREE, install_three


def synthetic_glb(path, textured=False, rigged=False):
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
    if textured:
        uv = struct.pack("<8f",0,0,1,0,0,1,1,1)
        png = base64.b64decode("iVBORw0KGgoAAAANSUhEUgAAAAIAAAACCAYAAABytg0kAAAAFElEQVR4nGO85Kb7n4GBgYGJAQoAIx0CSFGpOzcAAAAASUVORK5CYII=")
        d["bufferViews"].extend([
            {"buffer":0,"byteOffset":len(binary),"byteLength":len(uv),"target":34962},
            {"buffer":0,"byteOffset":len(binary)+len(uv),"byteLength":len(png)},
        ])
        binary += uv + png
        binary += b"\0" * (-len(binary)%4)
        d["buffers"][0]["byteLength"] = len(binary)
        d["accessors"].append({"bufferView":2,"componentType":5126,"count":4,"type":"VEC2"})
        primitive = d["meshes"][0]["primitives"][0]
        primitive["attributes"]["TEXCOORD_0"] = 2
        primitive["material"] = 0
        d["images"] = [{"bufferView":3,"mimeType":"image/png"}]
        d["textures"] = [{"source":0}]
        d["materials"] = [{"name":"Sample", "doubleSided":True,"pbrMetallicRoughness":{
            "baseColorTexture":{"index":0},"metallicFactor":0,
        }}]
    if rigged:
        d["nodes"][0]["skin"] = 0
        d["scenes"][0]["nodes"].append(1)
        d["nodes"].extend([
            {"name":"Root","children":[2,3]},
            {"name":"Upper joint","translation":[0,0.6,0]},
            {"name":"Side joint","translation":[1,0,0]},
        ])
        d["skins"] = [{"joints":[1,2,3]}]
        attributes = d["meshes"][0]["primitives"][0]["attributes"]
        for name, component, payload in [
            ("JOINTS_0",5121,bytes(16)),
            ("WEIGHTS_0",5126,struct.pack("<16f", *([1,0,0,0]*4))),
        ]:
            attributes[name]=len(d["accessors"])
            d["accessors"].append({"bufferView":len(d["bufferViews"]),"componentType":component,
                                   "count":4,"type":"VEC4"})
            d["bufferViews"].append({"buffer":0,"byteOffset":len(binary),"byteLength":len(payload)})
            binary += payload
        times = [i/30 for i in range(31)]
        positions = [v for time in times for v in (0, 1.4+time, 0)]
        start = len(d["accessors"])
        for kind, values in [("SCALAR",times),("VEC3",positions)]:
            payload = struct.pack(f"<{len(values)}f", *values)
            d["accessors"].append({"bufferView":len(d["bufferViews"]),"componentType":5126,
                                   "count":31,"type":kind})
            d["bufferViews"].append({"buffer":0,"byteOffset":len(binary),"byteLength":len(payload)})
            binary += payload
        d["accessors"][start].update(min=[0], max=[1])
        d["animations"] = [{"name":"Idle","samplers":[{"input":start,"output":start+1}],
                            "channels":[{"sampler":0,"target":{"node":2,"path":"translation"}}]}]
        d["buffers"][0]["byteLength"]=len(binary)
    data = json.dumps(d).encode();data += b" " * (-len(data)%4)
    path.write_bytes(struct.pack("<4sII",b"glTF",2,12+8+len(data)+8+len(binary))+
                     struct.pack("<I4s",len(data),b"JSON")+data+struct.pack("<I4s",len(binary),b"BIN\0")+binary)


def builder(folder, textured=False):
    synthetic_glb(folder / "asset.glb", textured=textured, rigged=textured)
    return {"source_metrics":{"triangles":4,"vertices":4,"bones":0,"materials":[]},
            "glb_metrics":{"vertices":4,"skins":0,"joints_per_skin":[],"bytes":(folder/"asset.glb").stat().st_size},
            "timings":{"profile_import":.01,"asset_glb":.01},"export_mode":"geometry-only"}


class ViewerTest(unittest.TestCase):
    def test_tile_axes(self):
        clothes = SimpleNamespace(mask=5, clamp=True, mirror=True, low=0, high=63, shift=0)
        self.assertEqual(tile_axis(clothes, 32, 1), dict(size=32, scale=1, origin=0,
                         extent=63, period=32, mirror=True, clamp=True))
        hair = SimpleNamespace(mask=3, clamp=False, mirror=True, low=4, high=399, shift=-2)
        self.assertEqual(tile_axis(hair, 8, .5), dict(size=8, scale=2, origin=4,
                         extent=395, period=8, mirror=True, clamp=False))
        hair.mask = 0
        self.assertTrue(tile_axis(hair, 8, 1)["clamp"])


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

    def test_shutdown_signal_requires_finalized_and_matching_glb(self):
        names = [f"joint{i}" for i in range(23)]
        actual = {"triangles":500,"materials":1,"images":1,"textured_primitives":1,"skins":1,"skinned_primitives":1,
                  "skinned_nodes":1,"joint_names_per_skin":[names],"animations":1,
                  "clips":[{"samples":31,"start":0,"end":1}]}
        stages = {name: {"status":"pass","seconds":.01} for name in REQUIRED_STAGES}
        stages["profile_import"]["result"] = {"triangles":500,"bones":23,
                                               "bone_names_per_armature":{"Rig":names}}
        stages["idle_animation"]["result"] = {"name":"Idle","frames":31,"fps":30}
        stages["preview_materials"]["result"] = {"missing_textures": []}
        stages["asset_glb"]["result"] = {"file":str(self.path/"asset.glb"), **actual}
        report = {"stages":stages,"asset_import":"preview exported; fidelity unverified",
                  "export_mode":"preview-materials"}
        shutdown = {"raw_returncode":-11,"exit_code":139,"timed_out":False}
        with patch("viewer_backend.inspect_glb",return_value=actual) as read:
            info=completed_build(self.path,139,report,shutdown)
            read.assert_called_once_with(self.path/"asset.glb")
            self.assertIn("SIGSEGV",info["backend_warning"])
            self.assertIsNone(info["warning"])
            mixed = copy.deepcopy(report)
            mixed["stages"]["preview_materials"]["result"]["flipbook_warnings"] = ["Invalid eye"]
            both = completed_build(self.path,139,mixed,shutdown)
            self.assertEqual(both["warning"],"Invalid eye")
            self.assertEqual(both["backend_warning"],info["backend_warning"])
            self.assertEqual(info["worker_exit"],shutdown)
            ok={"raw_returncode":0,"exit_code":0,"timed_out":False}
            self.assertIsNone(completed_build(self.path,0,report,ok)["warning"])
            incomplete=copy.deepcopy(report)
            incomplete["asset_import"]="imported; export in progress"
            with self.assertRaisesRegex(RuntimeError,"did not finalize"):
                completed_build(self.path,139,incomplete,shutdown)
            incomplete=copy.deepcopy(report)
            incomplete["stages"]["oot_initialization"]["status"]="fail"
            with self.assertRaisesRegex(RuntimeError,"did not finalize"):
                completed_build(self.path,139,incomplete,shutdown)
            with self.assertRaisesRegex(RuntimeError,"Unexpected worker exit"):
                completed_build(self.path,1,report,{"raw_returncode":1,"exit_code":1,"timed_out":False})
            with self.assertRaisesRegex(RuntimeError,"Unexpected worker exit"):
                completed_build(self.path,139,report,{"raw_returncode":139,"exit_code":139,"timed_out":False})
            with self.assertRaisesRegex(RuntimeError,"metadata"):
                completed_build(self.path,124,report,{"raw_returncode":None,"exit_code":124,"timed_out":True})
        with patch("viewer_backend.inspect_glb",return_value={**actual,"triangles":532}):
            with self.assertRaisesRegex(RuntimeError,"metrics differ"):
                completed_build(self.path,139,report,shutdown)
        with patch("viewer_backend.inspect_glb",side_effect=FileNotFoundError("missing")):
            with self.assertRaisesRegex(RuntimeError,"could not be rechecked"):
                completed_build(self.path,139,report,shutdown)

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
        def warned_builder(folder):
            axis = tile_axis(SimpleNamespace(mask=1, clamp=True, mirror=True,
                                             low=0, high=3, shift=0), 2, 1)
            return {**builder(folder, textured=True), "backend_warning":"Synthetic shutdown warning",
                    "animation":{"name":"Idle","frames":31,"fps":30,"playback_fps":20},
                    "preview_materials":{"tiles":{"Sample":[axis, axis]},
                                         "texture_formats":["RGBA"], "missing_textures":[]}}
        self.cache.builder=warned_builder
        self.ready()
        vendor=install_three()
        server=Server(("127.0.0.1",0),vendor,self.cache)
        from extractor.library import discover
        package = self.path / "assets/objects/object_plaque"
        package.mkdir(parents=True)
        (package/"object_plaque.c").write_text("Gfx Plaque[] = {}; Gfx Helper[] = {};")
        server.models.repo = self.path
        server.models.register(discover(self.path))
        server.models.get("object_plaque/Plaque").builder = builder
        with patch("launch.REPO", self.path):
            self.run_browser(server)

    def run_browser(self, server):
        from playwright.sync_api import sync_playwright, expect
        t=threading.Thread(target=server.serve_forever,daemon=True);t.start()
        origin=f"http://127.0.0.1:{server.server_port}"
        try:
            with sync_playwright() as pw:
                options={"headless":True,"args":["--use-angle=swiftshader","--enable-unsafe-swiftshader","--no-sandbox"]}
                if os.environ.get("CHROMIUM_PATH"):options["executable_path"]=os.environ["CHROMIUM_PATH"]
                browser=pw.chromium.launch(**options)
                page=browser.new_page(viewport={"width":1280,"height":720})
                errors=[];page.on("pageerror",lambda e: errors.append(str(e)))
                texture_errors=[]
                page.on("console",lambda msg: texture_errors.append(msg.text)
                        if "Shader Error" in msg.text or "blob:" in msg.text or "Content Security Policy" in msg.text else None)
                page.goto(origin)
                expect(page.locator("#engineState")).to_have_text("Ready",timeout=20000)
                self.assertEqual(page.locator("#viewport canvas:not(#jointOverlay)").count(),1)
                # Read GPU pixels across two repeats plus a clamped third.
                pixels = page.evaluate("""async () => {
                  const T = await import('three');
                  const {applyTile} = await import('/preview.js');
                  const renderer = new T.WebGLRenderer();
                  const scene = new T.Scene();
                  const camera = new T.OrthographicCamera(-1,1,1,-1,0,2);
                  camera.position.z = 1;
                  const map = new T.DataTexture(new Uint8Array([
                    255,0,0,255, 0,255,0,255, 0,0,255,255, 255,255,255,255
                  ]),2,2);
                  map.needsUpdate = true;
                  const mat = new T.MeshBasicMaterial({map});
                  const axis = {size:2,scale:1,origin:0,extent:3,period:2,mirror:true,clamp:true};
                  applyTile(mat,[axis,{...axis,mirror:false,clamp:false}]);
                  const geo = new T.PlaneGeometry(2,2);
                  const uv = geo.attributes.uv;
                  for(let i=0;i<4;i++) uv.setXY(i,3*uv.getX(i),2*uv.getY(i));
                  scene.add(new T.Mesh(geo,mat));
                  const target = new T.WebGLRenderTarget(6,4);
                  renderer.setRenderTarget(target);
                  renderer.render(scene,camera);
                  const buf = new Uint8Array(96);
                  renderer.readRenderTargetPixels(target,0,0,6,4,buf);
                  target.dispose(); geo.dispose(); mat.map.dispose(); mat.dispose(); renderer.dispose();
                  return Array.from(buf);
                }""")
                red, green = [255,0,0,255], [0,255,0,255]
                blue, white = [0,0,255,255], [255,255,255,255]
                self.assertEqual(pixels, (red + green*2 + red*3 + blue + white*2 + blue*3)*2)
                expect(page.locator("#libraryTab")).to_have_attribute("aria-pressed","true")
                expect(page.locator("#referenceCache")).to_contain_text("●")
                star = page.locator(".model-line").filter(has=page.locator("#asset")).locator(".favorite")
                star.click()
                page.locator("#favoritesOnly").click()
                expect(page.locator("#models .asset-row")).to_have_count(1)
                page.reload()
                expect(page.locator("#engineState")).to_have_text("Ready",timeout=20000)
                expect(star).to_have_attribute("aria-pressed","true")
                page.locator("#favoritesOnly").click()
                star.click()
                expect(page.locator("#models .asset-row")).to_have_count(0)
                page.locator("#favoritesOnly").click()
                page.locator("#asset").press("Space")
                expect(page.locator("#play")).to_have_text("Pause")
                page.locator("#clip").press("Space")
                expect(page.locator("#play")).to_have_text("Play")
                page.locator("#modelSearch").press("Space")
                expect(page.locator("#modelSearch")).to_have_value(" ")
                page.locator("#modelSearch").fill("")
                page.locator("#skeletonMode").select_option("only")
                page.locator("#modelType").select_option("Static preview")
                expect(page.locator("#models .asset-row")).to_have_count(1)
                page.locator("#models .asset-row").dblclick()
                expect(page.locator("#monitorName")).to_have_text("Plaque",timeout=10000)
                expect(page.locator("#metadata")).to_contain_text("Display list")
                expect(page.locator("#noAnimation")).to_contain_text("Static model")
                expect(page.locator("#transport")).to_be_hidden()
                expect(page.locator("#hierarchyTab")).to_be_disabled()
                expect(page.locator("#skeletonMode")).to_have_value("off")
                page.locator("#modelType").select_option("Skeleton")
                page.locator("#asset").dblclick()
                expect(page.locator("#monitorName")).to_have_text("Zoraban Girl",timeout=10000)
                expect(page.locator("#transport")).to_be_visible()
                expect(page.locator("#hierarchyTab")).to_be_enabled()
                page.locator("#modelType").select_option("Display list")
                expect(page.locator("#asset")).to_have_count(0)
                page.locator("#modelType").select_option("Skeleton")
                page.locator("#modelSearch").fill("zoraban")
                expect(page.locator("#asset")).to_be_visible()
                page.locator("#modelSearch").fill("")
                page.locator("#modelType").select_option("All")
                page.locator("#objectsTab").click()
                page.locator("#related").check()
                expect(page.locator("#relation")).to_have_text("Zoraban Girl")
                page.locator("#libraryTab").click()
                expect(page.locator("#metadata")).to_contain_text("Triangles")
                expect(page.locator("#diagnosticTitle")).to_have_text("Backend warning")
                expect(page.locator("#errorText")).to_have_text("Synthetic shutdown warning")
                expect(page.locator("#textured")).to_have_attribute("aria-pressed","true")
                expect(page.locator("#viewInfo")).to_have_text("Approximate materials")
                page.locator("#unlit").click()
                expect(page.locator("#viewInfo")).to_have_text("Unlit · Studio lights off")
                expect(page.locator("#unlit")).to_have_attribute("aria-pressed","true")
                page.locator("#solid").click()
                expect(page.locator("#viewInfo")).to_have_text("Solid")
                page.locator("#textured").click()
                expect(page.locator("#viewInfo")).to_have_text("Approximate materials")

                page.locator("#hierarchyTab").click()
                expect(page.locator(".joint")).to_have_count(3)
                page.get_by_role("button",name="Upper joint",exact=True).click()
                expect(page.locator("#inspectedName")).to_have_text("Upper joint")
                expect(page.locator("#metadata")).to_contain_text("0, 1.4, 0")
                count = page.locator("#frameCount")
                expect(count).to_contain_text("Frame 1 / 31")
                expect(count).to_contain_text("20 fps")
                expect(page.locator("#timecode")).to_have_text("00:00.000 / 00:01.550")
                slider = page.locator("#scrubber")
                slider.click()
                expect(count).to_contain_text("Frame 16 / 31")
                slider.press("Shift+ArrowRight")
                expect(count).to_contain_text("Frame 21 / 31")
                slider.press("End")
                expect(count).to_contain_text("Frame 31 / 31")
                page.locator("#prev").click()
                expect(count).to_contain_text("Frame 30 / 31")
                page.locator("#speed").select_option("0.25")
                expect(count).to_contain_text("5 fps")
                page.locator("#speed").select_option("1")
                slider.press("Home")
                slider.press("Space")
                expect(page.locator("#play")).to_have_text("Pause")
                box = slider.bounding_box()
                page.mouse.move(box["x"]+20, box["y"]+20)
                page.mouse.down()
                page.mouse.move(box["x"]+box["width"]-5, box["y"]+20, steps=4)
                page.mouse.up()
                expect(count).to_contain_text("Frame 31 / 31")
                expect(page.locator("#play")).to_have_text("Play")
                page.locator("#first").click()
                expect(count).to_contain_text("Frame 1 / 31")
                expect(page.locator("#autoplay")).not_to_be_checked()
                expect(page.locator("#loop")).to_be_checked()
                page.locator("#rest").click()
                expect(page.locator("#metadata")).to_contain_text("0, 0.6, 0")
                page.locator("#play").click()
                expect(count).not_to_contain_text("Frame 1 / 31")
                page.locator("#play").click()
                expect(page.locator("#play")).to_have_text("Play")
                paused=count.text_content()
                page.wait_for_timeout(120)
                self.assertEqual(count.text_content(),paused)
                page.locator("#stop").click()
                expect(count).to_contain_text("Frame 1 / 31")
                page.locator("#loop").uncheck()
                page.locator("#play").click()
                expect(count).to_contain_text("Frame 31 / 31")
                expect(page.locator("#play")).to_have_text("Play")
                expect(page.locator("#metadata")).to_contain_text("0, 2.4, 0")
                page.locator("#stop").click()
                expect(page.locator("#metadata")).to_contain_text("0, 1.4, 0")
                page.locator("#autoplay").check()
                page.locator("#loop").check()

                expect(page.locator("#skeletonMode")).to_have_value("overlay")
                page.locator(".branch").first.click()
                page.locator("#libraryTab").click()
                expect(page.locator("#metadata")).to_contain_text("Triangles")
                page.locator("#hierarchyTab").click()
                expect(page.locator(".branch").first).to_have_attribute("aria-expanded","false")
                expect(page.locator("#inspectedName")).to_have_text("Upper joint")
                page.locator("#libraryTab").click()
                page.locator("#skeletonMode").select_option("only")
                expect(page.locator("#viewInfo")).to_have_text("Skeleton only")
                # Click the centre of the rightmost mint marker on the real overlay.
                point=page.evaluate("""() => {
                  const c=document.querySelector('#jointOverlay'), box=c.getBoundingClientRect();
                  const pixels=c.getContext('2d').getImageData(0,0,c.width,c.height).data;
                  let best=null;
                  for(let i=0;i<pixels.length;i+=4){
                    if(pixels[i]!==186 || pixels[i+1]!==255 || pixels[i+2]!==238)continue;
                    const x=(i/4)%c.width, y=Math.floor(i/4/c.width);
                    if(!best || x>best.x)best={x,y};
                  }
                  return best && [box.left+best.x*box.width/c.width,box.top+best.y*box.height/c.height];
                }""")
                self.assertIsNotNone(point)
                page.mouse.click(*point)
                expect(page.locator("#inspectedName")).to_have_text("Side joint")
                expect(page.locator(".branch").first).to_have_attribute("aria-expanded","true")
                expect(page.locator(".joint[aria-pressed=true]")).to_have_text("Side joint")
                page.locator("#clearJoint").click()
                page.locator("#libraryTab").click()
                page.locator("#skeletonMode").select_option("off")
                canvas=page.locator("#viewport canvas:not(#jointOverlay)").bounding_box()
                x,y=canvas["x"]+canvas["width"]/2,canvas["y"]+canvas["height"]/2
                page.mouse.move(x,y);page.mouse.down();page.mouse.move(x+55,y+25,steps=6);page.mouse.up()
                page.mouse.move(x,y);page.mouse.down(button="right");page.mouse.move(x+15,y+10,steps=6);page.mouse.up(button="right")
                page.mouse.wheel(0,-120)
                # Capture the actual controller via its existing update method;
                # no production debug API or test-only viewer state is needed.
                page.evaluate("""async () => {
                  const {OrbitControls}=await import('/vendor/examples/jsm/controls/OrbitControls.js');
                  const update=OrbitControls.prototype.update;
                  await new Promise(resolve=>{
                    OrbitControls.prototype.update=function(...args){
                      OrbitControls.prototype.update=update;
                      window.testControls=this;
                      resolve();
                      return update.apply(this,args);
                    };
                  });
                  window.testControls.enableDamping=false;
                  window.testControls.update();
                }""")
                def snapshot():
                    return page.evaluate("""() => {
                      const c=window.testControls;
                      return {theta:c.getAzimuthalAngle(), phi:c.getPolarAngle(),
                        distance:c.getDistance(), target:c.target.toArray(), zoom:c.object.zoom};
                    }""")
                def wheel(**params):
                    return page.evaluate("""params => !document.querySelector('#viewport canvas:not(#jointOverlay)')
                      .dispatchEvent(new WheelEvent('wheel',{bubbles:true,cancelable:true,...params}))""",params)
                page.locator("#resetCam").click()
                before=snapshot()
                self.assertTrue(wheel(deltaX=25,deltaY=17))
                after=snapshot()
                self.assertGreater(after["theta"],before["theta"])
                self.assertGreater(after["phi"],before["phi"])
                self.assertAlmostEqual(before["distance"],after["distance"])
                self.assertEqual(before["target"],after["target"])
                self.assertTrue(wheel(deltaY=-120))
                zoomed=snapshot()
                self.assertLess(zoomed["distance"],after["distance"])
                self.assertAlmostEqual(zoomed["theta"],after["theta"])
                page.locator("#navMode").select_option("trackpad")
                self.assertTrue(wheel(deltaY=120))
                rotated=snapshot()
                self.assertAlmostEqual(rotated["distance"],zoomed["distance"])
                self.assertNotAlmostEqual(rotated["phi"],zoomed["phi"])
                self.assertTrue(wheel(deltaY=-15,ctrlKey=True))
                pinched=snapshot()
                self.assertLess(pinched["distance"],rotated["distance"])
                self.assertAlmostEqual(pinched["phi"],rotated["phi"])
                page.locator("#navMode").select_option("mouse")
                self.assertTrue(wheel(deltaY=17))
                scrolled=snapshot()
                self.assertGreater(scrolled["distance"],pinched["distance"])
                self.assertAlmostEqual(scrolled["phi"],pinched["phi"])
                # Safari's scale-based gesture path, including suppression of
                # any overlapping wheel event while the gesture is active.
                page.evaluate("""() => {
                  const canvas=document.querySelector('#viewport canvas:not(#jointOverlay)');
                  for(const [type,scale] of [['gesturestart',1],['gesturechange',1.25]]){
                    const e=new Event(type,{bubbles:true,cancelable:true});
                    Object.defineProperty(e,'scale',{value:scale});
                    canvas.dispatchEvent(e);
                    if(!e.defaultPrevented)throw Error('gesture default not prevented');
                  }
                }""")
                gesture=snapshot()
                self.assertLess(gesture["distance"],scrolled["distance"])
                wheel(deltaY=-60,ctrlKey=True)
                self.assertAlmostEqual(snapshot()["distance"],gesture["distance"])
                page.evaluate("""() => document.querySelector('#viewport canvas:not(#jointOverlay)')
                  .dispatchEvent(new Event('gestureend',{bubbles:true,cancelable:true}))""")
                def drag_handle(id,dx,dy):
                    bounds=page.locator(id).bounding_box()
                    x,y=bounds["x"]+bounds["width"]/2,bounds["y"]+bounds["height"]/2
                    page.mouse.move(x,y);page.mouse.down()
                    page.mouse.move(x+dx,y+dy,steps=4);page.mouse.up()
                    self.assertNotIn("dragging",page.locator(id).get_attribute("class"))
                drag_handle("#panHandle",-40,25)
                panned=snapshot()
                self.assertNotEqual(panned["target"],gesture["target"])
                self.assertAlmostEqual(panned["distance"],gesture["distance"])
                self.assertAlmostEqual(panned["theta"],gesture["theta"])
                page.mouse.move(x,y);page.mouse.down()
                page.mouse.move(x+18,y+12,steps=4);page.mouse.up()
                mouse_orbit=snapshot()
                self.assertNotAlmostEqual(mouse_orbit["theta"],panned["theta"])
                self.assertEqual(mouse_orbit["target"],panned["target"])
                page.mouse.move(x,y);page.mouse.down(button="right")
                page.mouse.move(x+20,y+12,steps=4);page.mouse.up(button="right")
                mouse_pan=snapshot()
                self.assertNotEqual(mouse_pan["target"],mouse_orbit["target"])
                self.assertAlmostEqual(mouse_pan["theta"],mouse_orbit["theta"])

                drag_handle("#zoomHandle",-30,-30)
                self.assertLess(snapshot()["distance"],panned["distance"])
                page.locator("#ortho").click()
                before=snapshot()
                wheel(deltaY=-15,ctrlKey=True)
                self.assertGreater(snapshot()["zoom"],before["zoom"])
                page.locator("#panHandle").focus()
                page.keyboard.press("ArrowRight")
                self.assertNotEqual(snapshot()["target"],before["target"])
                page.locator("#navMode").select_option("auto")
                page.evaluate("window.testControls.enableDamping=true")
                page.locator("#resetCam").click()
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
                expect(page.locator("#play")).to_have_text("Pause")
                page.reload()
                expect(page.locator("#play")).to_have_text("Pause")
                expect(page.locator("#loop")).to_be_checked()
                page.locator("#stop").click()
                page.locator("#solid").click();page.locator("#grid").click();page.locator("#axes").click()
                page.locator("#resetCam").click()
                self.assertEqual(page.evaluate("document.documentElement.scrollHeight"),720)
                if os.environ.get("HOB_SCREENSHOT"):page.screenshot(path=os.environ["HOB_SCREENSHOT"])
                self.assertEqual(errors,[])
                self.assertEqual(texture_errors,[])
                browser.close()
        finally:
            server.shutdown();server.server_close();t.join()


if __name__=="__main__":unittest.main()
