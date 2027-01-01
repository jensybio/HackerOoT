"""Preserve Fast64 flipbooks in the disposable preview, never in game assets."""
import base64
from contextlib import contextmanager
import importlib
import json
from pathlib import Path
import re
import struct
import tempfile
from unittest.mock import patch
import xml.etree.ElementTree as ET


def child_arrays(base):
    # En_Zl1 passes struct fields instead of arrays to gSPSegment. Include
    # compatible alternatives from the same package and palette.
    xml = Path(base) / "assets/xml/objects/object_zl1.xml"
    if not xml.is_file():
        return {}
    result = {}
    for item in ET.parse(xml).iter("Texture"):
        name = item.get("Name", "")
        if not re.fullmatch(r"gChildZelda1(Eye|Mouth)\w+Tex", name):
            continue
        eye = name.startswith("gChildZelda1Eye")
        if (item.get("Format"), item.get("Width"), item.get("Height")) != ("ci8", "32", "32"):
            continue
        if int(item.get("TlutOffset", "0"), 0) != (0x6CD8 if eye else 0x6ED0):
            continue
        for segment in ((8, 9) if eye else (10,)):
            result.setdefault(segment, []).append(name)
    return result


@contextmanager
def observe(addon):
    """Keep the original C symbols. Blender can rename images when loading PNGs."""
    importer = importlib.import_module(f"{addon}.fast64_internal.z64.skeleton.importer.functions")
    arrays = importlib.import_module(f"{addon}.fast64_internal.z64.texture_array")
    read = importer.ootReadTextureArrays
    names = {}

    def capture(base, overlay, skeleton, context, link, index):
        read(base, overlay, skeleton, context, link, index)
        if overlay == "ovl_En_Zl1" and skeleton == "gChildZelda1Skel":
            for segment, symbols in child_arrays(base).items():
                key = (segment, "Opaque")
                context.flipbooks[key] = arrays.TextureFlipbook(f"labZl1_{segment}", "Array", symbols)
        for key, book in context.flipbooks.items():
            names[key] = list(book.textureNames)

    with patch.object(importer, "ootReadTextureArrays", capture):
        yield names


def label(symbol):
    name = re.sub(r"^.*?(?:Eye|Mouth)|^.*_eye_", "", symbol)
    name = re.sub(r"(Tex|_ci8_ci8)$", "", name)
    return re.sub(r"(?<=[a-z])(?=[A-Z])", " ", name.replace("_", " ")).title() or symbol


def png(image):
    # save_copy preserves packed images and the source path. Fast64 has
    # already applied any required palette. Match glTF's sRGB orientation.
    with tempfile.TemporaryDirectory() as folder:
        path = Path(folder) / "frame.png"
        image.save(filepath=str(path), save_copy=True)
        data = path.read_bytes()
        if not data.startswith(b"\x89PNG\r\n\x1a\n"):
            raise ValueError("Expected PNG")
        return base64.b64encode(data).decode("ascii")


class Library:
    def __init__(self, names):
        self.names = names
        self.channels = {}
        self.images = {}
        self.warnings = set()

    def collect(self, source, slot, material):
        book = getattr(source.flipbookGroup, f"flipbook{slot}")
        if not book.enable or len(book.textures) < 2:
            return
        f3d = source.f3d_mat
        tile = getattr(f3d, f"tex{slot}")
        match = re.search(r"0x(0[0-9a-f])000000", tile.tex_reference, re.I)
        if not match:
            return
        segment = int(match[1], 16)
        layer = f3d.draw_layer.oot
        key = f"{layer}/{segment:02X}"
        symbols = self.names.get((segment, layer), [])
        if len(symbols) != len(book.textures):
            self.warnings.add(f"Unmatched flipbook {key}")
            return
        if key in self.channels:
            self.channels[key]["materials"].append(material)
            return
        frames = []
        for symbol, entry in zip(symbols, book.textures):
            if any(frame["symbol"] == symbol for frame in frames):
                continue
            image = entry.image
            if image is None or tuple(image.size) != tuple(tile.tex.size):
                self.warnings.add(f"Invalid frame {symbol}")
                continue
            if frames and symbol not in self.images:
                try:
                    self.images[symbol] = png(image)
                except (RuntimeError, ValueError, OSError, TypeError) as exc:
                    self.warnings.add(f"{symbol}: {exc}")
                    continue
            frames.append({"symbol": symbol, "label": label(symbol)})
        if len(frames) < 2:
            return
        kind = "eye" if all(re.search(r"Eye|_eye_", s) for s in symbols) else (
            "mouth" if all("Mouth" in s for s in symbols) else "texture")
        self.channels[key] = dict(segment=segment, layer=layer, kind=kind, frames=frames, materials=[material])

    def diagnostics(self):
        warnings = set(self.warnings)
        for (segment, layer), symbols in self.names.items():
            key = f"{layer}/{segment:02X}"
            if len(set(symbols)) > 1 and key not in self.channels and layer == "Opaque":
                warnings.add(f"No material bound to {key}")
        return sorted(warnings)

    def embed(self, path):
        """Add small PNG alternatives once, outside the regularly polled status JSON."""
        if not self.channels:
            return
        data = path.read_bytes()
        size, kind = struct.unpack_from("<I4s", data, 12)
        if kind != b"JSON":
            raise ValueError("Missing GLB JSON")
        doc = json.loads(data[20:20 + size])
        doc.setdefault("extras", {})["labFlipbooks"] = {
            "channels": list(self.channels.values()), "images": self.images}
        chunk = json.dumps(doc, separators=(",", ":")).encode()
        chunk += b" " * (-len(chunk) % 4)
        header = data[:8] + struct.pack("<II4s", len(data) + len(chunk) - size, len(chunk), kind)
        path.write_bytes(header + chunk + data[20 + size:])
