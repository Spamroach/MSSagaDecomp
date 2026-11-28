"""Fit the Tripo GX trial to the stock c005 skeleton and retain the untouched source GLB."""
import argparse
import io
import json
from pathlib import Path
import struct

import numpy as np
from PIL import Image
from scipy.spatial import cKDTree
from scipy.spatial.transform import Rotation
from scipy.sparse import coo_matrix
from scipy.sparse.csgraph import connected_components

from extract_suits import ROOT, write_json
from suit_gltf import SuitGLB, unit
from suit_renderware import animation


class Model:
    def __init__(self, path):
        raw = path.read_bytes()
        size, = struct.unpack_from("<I", raw, 12)
        self.doc = json.loads(raw[20:20 + size])
        self.blob = memoryview(raw)[28 + size:]

    def view(self, index):
        v = self.doc["bufferViews"][index]
        start = v.get("byteOffset", 0)
        return self.blob[start:start + v["byteLength"]]

    def array(self, index):
        a = self.doc["accessors"][index]
        dims = {"SCALAR": 1, "VEC2": 2, "VEC3": 3, "VEC4": 4, "MAT4": 16}[a["type"]]
        dtype = np.dtype({5121:"u1", 5123:"<u2", 5125:"<u4", 5126:"<f4"}[a["componentType"]])
        stride = self.doc["bufferViews"][a["bufferView"]].get("byteStride", dims * dtype.itemsize)
        return np.ndarray((a["count"], dims), dtype=dtype, buffer=self.view(a["bufferView"]),
                          offset=a.get("byteOffset", 0), strides=(stride, dtype.itemsize))

    def primitives(self):
        def walk(index, parent):
            node = self.doc["nodes"][index]
            if "matrix" in node:
                local = np.array(node["matrix"]).reshape(4, 4).T
            else:
                local = np.eye(4)
                rot = Rotation.from_quat(node.get("rotation", [0, 0, 0, 1])).as_matrix()
                local[:3, :3] = rot @ np.diag(node.get("scale", [1, 1, 1]))
                local[:3, 3] = node.get("translation", [0, 0, 0])
            m = parent @ local
            if "mesh" in node:
                for p in self.doc["meshes"][node["mesh"]]["primitives"]:
                    yield p, m
            for child in node.get("children", []):
                yield from walk(child, m)
        for root in self.doc["scenes"][self.doc.get("scene", 0)]["nodes"]:
            yield from walk(root, np.eye(4))

    def points(self, prim, transform):
        return self.array(prim["attributes"]["POSITION"]) @ transform[:3, :3].T + transform[:3, 3]


def donor_samples(model):
    groups = {}
    for p, m in model.primitives():
        tag = p["extras"]["hanimTag"]
        tri = model.points(p, m)[model.array(p["indices"]).reshape(-1, 3)]
        # Include surface interiors so a tiny bevel does not dominate the transfer.
        groups.setdefault(tag, []).extend([tri.reshape(-1, 3), tri.mean(axis=1),
                                           ((tri + tri[:, [1, 2, 0]]) * .5).reshape(-1, 3)])
    return {tag: np.unique(np.vstack(values), axis=0) for tag, values in groups.items()}


def material(out, source, primitive):
    mat = source.doc["materials"][primitive["material"]]
    pbr = mat.get("pbrMetallicRoughness", {})
    rgba = tuple(round(255 * c) for c in pbr.get("baseColorFactor", [1, 1, 1, 1]))
    tex = pbr.get("baseColorTexture")
    if tex is None:
        return out.material(None, rgba, {})
    image_id = source.doc["textures"][tex["index"]]["source"]
    image = source.doc["images"][image_id]
    encoded = io.BytesIO()
    with Image.open(io.BytesIO(source.view(image["bufferView"]))) as im:
        im.save(encoded, "PNG")
    name = f"Tripo_base_color_{image_id}"
    return out.material(name, rgba, {name: encoded.getvalue()})


def geometry(source, yaw):
    turn = Rotation.from_euler("y", yaw, degrees=True).as_matrix()
    result = []
    for prim, transform in source.primitives():
        attr = prim["attributes"]
        pos = source.points(prim, transform) @ turn.T
        ids = source.array(prim["indices"]).reshape(-1, 3)
        if "NORMAL" in attr:
            norms = unit(source.array(attr["NORMAL"]) @ np.linalg.inv(transform[:3, :3]) @ turn.T)
        else:
            norms = np.zeros_like(pos)
            a, b, c = pos[ids].transpose(1, 0, 2)
            for col in ids.T:
                np.add.at(norms, col, np.cross(b-a, c-a))
            norms = unit(norms)
        result.append((prim, pos, norms, source.array(attr["TEXCOORD_0"]), ids))
    return result


def sole_midpoints(points, band):
    sole = points[points[:, 1] < points[:, 1].min() + band]
    return (sole.min(0) + sole.max(0)) * .5


def assign_faces(points, normalized, idx, trees):
    tags = np.array(list(trees))
    centers = points[idx].mean(axis=1)
    distances = np.column_stack([tree.query(centers)[0] for tree in trees.values()])
    # The donor has a small backpack. The Tripo trial has a diagonal cannon and
    # reflector panels that reach far past it. Identify their exposed surfaces
    # with a depth gate and the outline of the front-view reference.
    x, y, z = normalized[idx].mean(axis=1).T
    barrel = (x < -.22) & (x < -.19 + .55*y) & (z < .045)
    fins = (y > .04) & ((abs(x) > .29) | ((y > .24) & (z < -.065)))
    back = (z < -.115) & (y > -.28)
    gear = barrel | (fins & (z < .015)) | back
    distances[gear] = 100
    distances[gear, list(trees).index(4)] = 0
    # Encourage a seam to follow a nearby crease. Use welded edge indices so a
    # seam in the baked UV atlas does not also become a cut in the armor.
    _, inverse = np.unique(np.round(normalized, 5), axis=0, return_inverse=True)
    tri = inverse.reshape(-1)[idx]
    a, b, c = points[idx].transpose(1, 0, 2)
    normals = unit(np.cross(b-a, c-a))
    edges = np.sort(np.stack([tri.ravel(), tri[:, [1, 2, 0]].ravel()], axis=1), axis=1)
    _, edge_ids = np.unique(edges, axis=0, return_inverse=True)
    order = np.argsort(edge_ids.reshape(-1))
    left, right = order[:-1], order[1:]
    paired = (edges[left] == edges[right]).all(axis=1)
    u, v = left[paired] // 3, right[paired] // 3
    smooth = .06 + .30 * np.maximum(0, (normals[u] * normals[v]).sum(axis=1)) ** 2
    graph = coo_matrix((smooth, (u, v)), shape=(len(idx), len(idx))).tocsr()
    graph = graph + graph.T
    labels = distances.argmin(axis=1)
    for _ in range(6):
        support = graph @ (np.arange(len(tags)) == labels[:, None])
        labels = (distances - support).argmin(axis=1)
    return tags[labels]


def fit(trial):
    workspace = ROOT / "extracted/suit_workspace"
    source = Model(trial / "raw/model.glb")
    donor = Model(workspace / "suits/c005_Gundam.glb")
    samples = donor_samples(donor)
    trees = {tag: cKDTree(values) for tag, values in samples.items()}
    master = json.loads((workspace / "rigs/md00_00.json").read_text())["frames"]
    out = SuitGLB("Tripo GX-9900 on the MS Saga rig", master)
    parts = geometry(source, -90)
    raw = np.vstack([p for _, p, *_ in parts])
    # The highest antenna belongs to the head, even though the pack approaches it.
    crest = raw[(raw[:, 2] > .02) & (abs(raw[:, 0]) < .26), 1].max()
    original = np.vstack([v for t, v in samples.items() if t != 4])
    height = np.ptp(original[:, 1])
    scale = height / (crest - raw[:, 1].min())
    offset = sole_midpoints(original, .3) - scale * sole_midpoints(raw, .3 / scale)
    offset[1] = original[:, 1].min() - raw[:, 1].min() * scale
    primitives = []
    targets = []
    triangles, components = 0, 0
    for prim, pos, normal, uv, idx in parts:
        points = pos * scale + offset
        tags = assign_faces(points, pos, idx, trees)
        mat = material(out, source, prim)
        for tag in np.unique(tags):
            targets.append(int(tag))
            verts, indices = np.unique(idx[tags == tag].ravel(), return_inverse=True)
            joints = np.zeros((len(verts), 4), dtype="u1")
            joints[:, 0] = out.joint_index[tag]
            weights = np.zeros((len(verts), 4), dtype="<f4")
            weights[:, 0] = 1
            attrs = dict(POSITION=out.accessor(points[verts], "VEC3", "<f4", 5126, 34962, True),
                         NORMAL=out.accessor(normal[verts], "VEC3", "<f4", 5126, 34962),
                         TEXCOORD_0=out.accessor(uv[verts], "VEC2", "<f4", 5126, 34962),
                         JOINTS_0=out.accessor(joints, "VEC4", "u1", 5121, 34962),
                         WEIGHTS_0=out.accessor(weights, "VEC4", "<f4", 5126, 34962))
            acc = out.accessor(indices.reshape(-1), "SCALAR", "<u2", 5123, 34963)
            primitives.append(dict(attributes=attrs, indices=acc, material=mat, extras=dict(hanimTag=int(tag))))
        triangles += len(idx)
        weld, inverse = np.unique(np.round(pos, 5), axis=0, return_inverse=True)
        corners = inverse.reshape(-1)[idx]
        graph = coo_matrix((np.ones(idx.size), (corners.reshape(-1), corners[:, [1, 2, 0]].reshape(-1))),
                           shape=(len(weld), len(weld)))
        components += connected_components(graph, directed=False, return_labels=False)
    out.doc["meshes"].append(dict(name="Tripo generated surface", primitives=primitives))
    out.doc["scenes"][0]["nodes"].append(len(out.doc["nodes"]))
    out.doc["nodes"].append(dict(name="Tripo GX rig preview", mesh=0, skin=0))
    for name in ("md02_01", "md04_01"):
        _, tracks = animation((workspace / "motions" / (name + ".anm")).read_bytes())
        out.add_animation(name, tracks)
    out.save(trial / "GX-9900_Tripo_rig_preview.glb")
    result = dict(source_task="706608a9-2988-4e09-9b08-85bb3db97bda",
                  requested_triangle_limit=5408, triangles=triangles, donor_triangles=5408,
                  raw_meshes=len(source.doc["meshes"]), raw_materials=len(source.doc["materials"]),
                  raw_skins=len(source.doc.get("skins", [])), welded_components=components,
                  uniform_scale=float(scale), yaw_degrees=-90, translation=offset.tolist(),
                  fitted_joint_count=len(out.joints), rigid_armor_tags=len(set(targets)),
                  fitted_height_game_units=float(height),
                  transferred_weights="rigid per face, donor proximity and adjacency, preview only",
                  clips=[a["name"] for a in out.doc["animations"]])
    write_json(trial / "comparison.json", result)
    print(json.dumps(result, indent=2))


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("trial", type=Path, nargs="?",
                        default=ROOT / "extracted/suit_workspace/targets/GX-9900/tripo/rx78_wiki_trial")
    fit(parser.parse_args().trial)
