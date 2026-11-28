"""Render aligned front, rear and side PNGs of an exported suit for an artist's canvas."""
import argparse
import io
import json
from pathlib import Path
import struct

import moderngl
import numpy as np
from PIL import Image


def render(model, out, size=768, frame_from=None):
    data = model.read_bytes()
    js_size, = struct.unpack_from("<I", data, 12)
    doc = json.loads(data[20:20 + js_size])
    blob = memoryview(data)[28 + js_size:]

    def view(i):
        v = doc["bufferViews"][i]
        off = v.get("byteOffset", 0)
        return blob[off:off + v["byteLength"]]

    ctx = moderngl.create_standalone_context()
    program = ctx.program(vertex_shader="""#version 330
        uniform mat4 camera;
        in vec3 position, normal;
        in vec2 texcoord;
        out vec3 n;
        out vec2 uv;
        void main() { gl_Position = camera * vec4(position, 1); n=normal; uv=texcoord; }
    """, fragment_shader="""#version 330
        uniform sampler2D atlas;
        uniform vec3 light;
        in vec3 n;
        in vec2 uv;
        out vec4 color;
        void main() {
            vec4 base=texture(atlas, uv);
            if(base.a<0.5) discard;
            color=vec4(base.rgb*(0.69+0.31*max(dot(normalize(n),light),0.0)),1.0);
        }
    """)
    maps = []
    for img in doc["images"]:
        im = Image.open(io.BytesIO(view(img["bufferView"]))).convert("RGBA")
        tex = ctx.texture(im.size, 4, im.tobytes())
        tex.filter = (moderngl.LINEAR, moderngl.LINEAR)
        maps.append(tex)
    white = ctx.texture((1, 1), 4, bytes([255] * 4))
    draws = []
    points = []
    for mesh in doc["meshes"]:
        for p in mesh["primitives"]:
            attr = p["attributes"]
            buffers = []
            for name, vertex_name, fmt in [("POSITION", "position", "3f"),
                                           ("NORMAL", "normal", "3f"),
                                           ("TEXCOORD_0", "texcoord", "2f")]:
                source = view(doc["accessors"][attr[name]]["bufferView"])
                buffers.append((ctx.buffer(source), fmt, vertex_name))
                if name == "POSITION":
                    points.append(np.frombuffer(source, "<f4").reshape(-1, 3))
            idx = ctx.buffer(view(doc["accessors"][p["indices"]]["bufferView"]))
            vao = ctx.vertex_array(program, buffers, idx, index_element_size=2)
            mat = doc["materials"][p["material"]]["pbrMetallicRoughness"]
            texture = maps[mat["baseColorTexture"]["index"]] if "baseColorTexture" in mat else white
            draws.append((texture, vao))
    xyz = np.vstack(points)
    if frame_from:
        ref = frame_from.read_bytes()
        length, = struct.unpack_from("<I",ref,12)
        scene = json.loads(ref[20:20+length])
        xyz = np.array([a[k] for m in scene["meshes"] for p in m["primitives"]
                        for a in [scene["accessors"][p["attributes"]["POSITION"]]]
                        for k in ("min","max")])
    origin = (xyz.max(axis=0) + xyz.min(axis=0)) * 0.5
    extent = max(np.ptp(xyz, axis=0)) * 0.56
    fbo = ctx.simple_framebuffer((size * 2, size * 2), components=3)
    fbo.use()
    ctx.enable(moderngl.DEPTH_TEST | moderngl.CULL_FACE)
    out.mkdir(parents=True, exist_ok=True)
    for label, direction in [("front", (0, 0, 1)), ("left", (1, 0, 0)),
                             ("rear", (0, 0, -1)), ("right", (-1, 0, 0)),
                             ("three_quarter", (0.38, 0.09, 1))]:
        forward = np.array(direction, dtype=float)
        forward /= np.linalg.norm(forward)
        right = np.cross([0, 1, 0], forward)
        right /= np.linalg.norm(right)
        up = np.cross(forward, right)
        camera = np.eye(4)
        camera[:3, :3] = np.array([right, up, -forward]) / extent
        camera[2] *= 0.5
        camera[:3, 3] = -camera[:3, :3] @ origin
        program["camera"].write(camera.T.astype("<f4").tobytes())
        light = forward + up * 1.2 - right * 0.5
        program["light"].value = tuple(light / np.linalg.norm(light))
        fbo.clear(0.86, 0.88, 0.90, 1)
        for tex, vao in draws:
            tex.use()
            vao.render()
        image = Image.frombytes("RGB", fbo.size, fbo.read(components=3))
        image = image.transpose(Image.Transpose.FLIP_TOP_BOTTOM)
        image.resize((size, size), Image.Resampling.LANCZOS).save(out / f"{label}.png")
    ctx.release()


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("glb", type=Path)
    parser.add_argument("out", type=Path)
    parser.add_argument("--frame-from",type=Path,help="Use the same bounds as this other exported suit")
    args = parser.parse_args()
    render(args.glb, args.out, frame_from=args.frame_from)
