"""Translate the subset of Fast64 materials used by the preview into simple glTF nodes."""
from importlib import import_module


def tile_axis(axis, size, scale):
    """Fast64 converts UVs to image units with a half-texel offset."""
    return {
        "size": int(size),
        "scale": float(scale) * 2.0 ** -axis.shift,
        "origin": float(axis.low),
        "extent": max(0.0, float(axis.high - axis.low)),
        "period": 2 ** int(axis.mask) if axis.mask else 0,
        "mirror": bool(axis.mirror),
        "clamp": bool(axis.clamp or not axis.mask),
    }


def material_settings(f3d, slot, fmt):
    """Preserve generated coordinates and the single-intensity RGB combiners we can reproduce."""
    rdp = f3d.rdp_settings
    info = {}
    if rdp.g_lighting and rdp.g_tex_gen:
        info["mapping"] = "linear" if rdp.g_tex_gen_linear else "sphere"
    if slot or fmt not in ("I4", "I8") or not f3d.set_prim or not f3d.set_env:
        return info
    first, second = ([getattr(c, k) for k in "ABCD"] for c in (f3d.combiner1, f3d.combiner2))
    ramp = ["PRIMITIVE", "ENVIRONMENT", "TEXEL0", "ENVIRONMENT"]
    gloss = ["TEXEL0", "PRIMITIVE", "PRIM_LOD_FRAC", "TEXEL0"]
    # Get Item lists can inherit the two-cycle setup from the caller.
    if first == ramp and second == ["COMBINED", "0", "SHADE", "0"]:
        info["combine"] = "ramp"
    elif first == gloss and second == ["PRIMITIVE", "ENVIRONMENT", "COMBINED", "ENVIRONMENT"]:
        info["combine"] = "gloss"
    else:
        return info
    info.update(primitive=list(f3d.prim_color[:3]), environment=list(f3d.env_color[:3]),
                lod=float(f3d.prim_lod_frac), cycles=[first, second])
    return info


def uses_texture_alpha(f3d, slot):
    """Trace active (A - B) * C + D alpha inputs, including cycle 2's texel swap."""
    def inputs(combiner):
        a, b, c, d = (getattr(combiner, k + "_alpha") for k in "ABCD")
        return {d} if a == b or c == "0" else {a, b, c, d}

    if f3d.rdp_settings.g_mdsft_cycletype == "G_CYC_2CYCLE":
        second = inputs(f3d.combiner2)
        if f"TEXEL{1 - slot}" in second:
            return True
        if "COMBINED" not in second:
            return False
    return f"TEXEL{slot}" in inputs(f3d.combiner1)


def alpha_profile(image):
    """Read each decoded image once per conversion, independently of its RGB."""
    if image.channels != 4:
        return "no-alpha"
    from array import array
    pixels = array("f", [0]) * len(image.pixels)
    image.pixels.foreach_get(pixels)
    alpha = pixels[3::4]
    transparent, opaque = alpha.count(0), alpha.count(1)
    if transparent + opaque != len(alpha):
        return "graded"
    if transparent and opaque:
        return "binary"
    return "opaque" if opaque else "empty"


def alpha_settings(f3d, slot, tile, profiles):
    rdp = f3d.rdp_settings
    key = tile.tex.as_pointer()
    if key not in profiles:
        profiles[key] = alpha_profile(tile.tex)
    profile = profiles[key]
    uses_alpha = uses_texture_alpha(f3d, slot)
    edge = rdp.cvg_x_alpha and rdp.alpha_cvg_sel
    mode = "opaque"
    if rdp.g_mdsft_alpha_compare == "G_AC_THRESHOLD":
        mode = "threshold"
    elif uses_alpha and profile == "binary":
        if edge:
            mode = "texture-edge"
        elif not rdp.set_rendermode and tile.tex_format == "RGBA16" and not rdp.force_bl:
            # The caller can set the render mode outside the imported list.
            mode = "inherited-cutout"
    return dict(texture=tile.tex.name, format=tile.tex_format, profile=profile,
                uses_alpha=uses_alpha, compare=rdp.g_mdsft_alpha_compare,
                render_mode_set=rdp.set_rendermode, cvg_x_alpha=rdp.cvg_x_alpha,
                alpha_cvg_sel=rdp.alpha_cvg_sel, mode=mode)


def translate(bpy, objects, addon_name, variants, character=None):
    fast64_material = import_module(f"{addon_name}.fast64_internal.f3d.f3d_material")
    replacements = {}
    profiles, alpha, dyes = {}, {}, {}
    tiles = {}
    settings = {}
    missing = set()
    formats = set()
    for obj in objects:
        if obj.type != "MESH":
            continue
        for index, source in enumerate(obj.data.materials):
            if source is None:
                continue
            has_colors = "Col" in obj.data.color_attributes
            key = (source.as_pointer(), has_colors)
            if key not in replacements:
                replacements[key] = make_material(bpy, source, fast64_material, missing, formats, tiles, settings, variants,
                                                  profiles, alpha, has_colors=has_colors)
                if character and source.is_f3d and fast64_material.combiner_uses(
                        source.f3d_mat, ["ENVIRONMENT"], checkAlpha=False):
                    layer = source.ootMaterial.opaque
                    for segment in (8, 9, 10):
                        if getattr(layer, f"segment{segment:X}", False):
                            dyes[replacements[key].name] = segment
            # Changing an existing slot preserves the face material indices.
            obj.data.materials[index] = replacements[key]
    return {"dyes": dyes, "alpha": alpha, "tiles": tiles, "settings": settings, "materials": len(replacements), "texture_formats": sorted(formats),
            "flipbook_count": len(variants.channels), "flipbook_warnings": variants.diagnostics(),
            "missing_textures": sorted(missing)}


def multiply_color(nodes, links, left, right):
    blend = nodes.new("ShaderNodeMix")
    blend.data_type = "RGBA"
    blend.blend_type = "MULTIPLY"
    blend.inputs["Factor"].default_value = 1
    a, b = (next(socket for socket in blend.inputs if socket.identifier == key)
            for key in ("A_Color", "B_Color"))
    links.new(left, a)
    if isinstance(right, tuple):
        b.default_value = right
    else:
        links.new(right, b)
    return next(socket for socket in blend.outputs if socket.identifier == "Result_Color")


def make_material(bpy, source, fast64_material, missing, formats, tiles, settings, variants,
                  profiles, alpha, *, has_colors=False):
    preview = bpy.data.materials.new(f"Preview {source.name}")
    preview.use_nodes = True
    nodes = preview.node_tree.nodes
    links = preview.node_tree.links
    surface = nodes.get("Principled BSDF")
    surface.inputs["Metallic"].default_value = 0
    surface.inputs["Roughness"].default_value = 1
    surface.inputs["Specular IOR Level"].default_value = 0
    if not source.is_f3d:
        surface.inputs["Base Color"].default_value = source.diffuse_color
        return preview

    f3d = source.f3d_mat
    uses = fast64_material.all_combiner_uses(f3d)
    tint = (1, 1, 1, 1)
    if f3d.set_prim and fast64_material.combiner_uses(f3d, ["PRIMITIVE"], checkAlpha=False):
        tint = (*f3d.prim_color[:3], 1)
    elif f3d.set_env and fast64_material.combiner_uses(f3d, ["ENVIRONMENT"], checkAlpha=False):
        tint = (*f3d.env_color[:3], 1)
    color = surface.inputs["Base Color"]
    color.default_value = tint
    preview.use_backface_culling = f3d.rdp_settings.g_cull_back

    image_color = None
    for slot, tile in enumerate((f3d.tex0, f3d.tex1)):
        if not (tile.tex_set and uses[f"Texture {slot}"]):
            continue
        if not tile.tex or not all(tile.tex.size):
            missing.add(tile.tex_reference if tile.use_tex_reference else source.name)
            continue
        if variants.names:
            variants.collect(source, slot, preview.name)
        formats.add(tile.tex_format)
        info = material_settings(f3d, slot, tile.tex_format)
        if info:
            settings[preview.name] = info
        if "combine" in info:
            # Keep intensity untouched in the GLB. The monitor applies both
            # colors after sampling, and supplies SHADE from the studio lights.
            color.default_value = tint = (1, 1, 1, 1)
            has_colors = False
        # Match the unique Blender material name preserved by glTF. The same
        # image can be referenced with different tile settings on each face.
        tiles[preview.name] = [
            tile_axis(axis, tile.tex.size[i], f3d.tex_scale[i])
            for i, axis in enumerate((tile.S, tile.T))
        ]
        image = nodes.new("ShaderNodeTexImage")
        image.image = tile.tex
        image.interpolation = "Closest" if f3d.rdp_settings.g_mdsft_text_filt == "G_TF_POINT" else "Linear"
        if tile.S.clamp and tile.T.clamp:
            image.extension = "EXTEND"
        image_color = image.outputs["Color"]
        alpha[preview.name] = alpha_settings(f3d, slot, tile, profiles)
        if alpha[preview.name]["mode"] != "opaque":
            cutoff = nodes.new("ShaderNodeMath")
            cutoff.operation = "ROUND"
            links.new(image.outputs["Alpha"], cutoff.inputs[0])
            links.new(cutoff.outputs[0], surface.inputs["Alpha"])
        break
    if has_colors and uses["Shade"]:
        shade = nodes.new("ShaderNodeVertexColor")
        shade.layer_name = "Col"
        image_color = (multiply_color(nodes, links, image_color, shade.outputs["Color"])
                       if image_color else shade.outputs["Color"])
    if image_color:
        if tint != (1, 1, 1, 1):
            image_color = multiply_color(nodes, links, image_color, tint)
        links.new(image_color, color)
    return preview
