"""glTF 2.0 writer for MS Saga's modular armor and shared HAnim skeleton."""
import json
import struct

import numpy as np
from scipy.spatial.transform import Rotation

import suit_renderware as rw


def unit(vectors):
    length = np.linalg.norm(vectors, axis=-1, keepdims=True)
    return vectors / np.maximum(length, 1e-20)


class SuitGLB:
    def __init__(self, name, frames):
        self.binary = bytearray()
        self.doc = dict(asset=dict(version="2.0", generator="MS Saga suit extractor"),
                        scene=0, scenes=[dict(name=name, nodes=[])], nodes=[], skins=[],
                        meshes=[], materials=[], textures=[], images=[], bufferViews=[],
                        accessors=[], buffers=[])
        self.images = {}
        self.materials = {}
        self.world = []
        self.tag_frame = {}
        self.joint_index = {}
        self.triangles = 0
        self.repaired_uvs = 0
        for f in frames:
            i, tag, parent = f["frame"], f["tag"], f["parent"]
            local = np.array(f["local_matrix"]).reshape(4, 4).T
            self.world.append(self.world[parent] @ local if parent >= 0 else local)
            node = dict(name="frame_root" if tag is None else f"tag_{tag:02}",
                        extras=dict(rwFrame=i, hanimTag=tag),
                        translation=local[:3, 3].tolist(),
                        rotation=Rotation.from_matrix(local[:3, :3]).as_quat().tolist())
            self.doc["nodes"].append(node)
            if parent < 0:
                self.doc["scenes"][0]["nodes"].append(i)
            else:
                self.doc["nodes"][parent].setdefault("children", []).append(i)
            if tag is not None:
                self.tag_frame[tag] = i
        hierarchy, = [f["hierarchy"] for f in frames if "hierarchy" in f]
        ordered = sorted(hierarchy, key=lambda h: h["index"])
        self.joints = [self.tag_frame[h["tag"]] for h in ordered]
        self.joint_index = {h["tag"]: j for j, h in enumerate(ordered)}
        matrices = [np.linalg.inv(self.world[i]).T.flatten() for i in self.joints]
        inv = self.accessor(matrices, "MAT4", "<f4", 5126)
        self.doc["skins"].append(dict(name="MS Saga modular rig", joints=self.joints,
                                     skeleton=self.joints[0], inverseBindMatrices=inv))

    def view(self, data, target=None):
        self.binary.extend(b"\0" * (-len(self.binary) % 4))
        record = dict(buffer=0, byteOffset=len(self.binary), byteLength=len(data))
        if target:
            record["target"] = target
        self.doc["bufferViews"].append(record)
        self.binary.extend(data)
        return len(self.doc["bufferViews"]) - 1

    def accessor(self, values, shape, dtype, component, target=None, bounds=False):
        data = np.asarray(values, dtype=dtype)
        if not np.isfinite(data).all():
            raise ValueError("Non-finite glTF attribute")
        a = dict(bufferView=self.view(data.tobytes(), target), componentType=component,
                 count=len(data), type=shape)
        if bounds:
            a.update(min=np.atleast_1d(data.min(axis=0)).tolist(),
                     max=np.atleast_1d(data.max(axis=0)).tolist())
        self.doc["accessors"].append(a)
        return len(self.doc["accessors"]) - 1

    def material(self, name, rgba, images):
        texture = None
        if name:
            png = images[name]
            if png not in self.images:
                index = len(self.doc["images"])
                self.doc["images"].append(dict(name=name, mimeType="image/png",
                                               bufferView=self.view(png)))
                self.doc["textures"].append(dict(source=index))
                self.images[png] = index
            texture = self.images[png]
        key = (name, texture, rgba)
        if key not in self.materials:
            pbr = dict(baseColorFactor=[c / 255 for c in rgba], metallicFactor=0,
                       roughnessFactor=1)
            if texture is not None:
                pbr["baseColorTexture"] = dict(index=texture)
            self.materials[key] = len(self.doc["materials"])
            self.doc["materials"].append(dict(name=name or "untextured", pbrMetallicRoughness=pbr,
                                              alphaMode="MASK", alphaCutoff=0.5))
        return self.materials[key]

    def add_part(self, row, clump, images, enabled):
        frames = rw.frames(clump)
        geometries = rw.children(rw.child(clump, 26), 15)
        output = []
        used_tags = []
        for frame, geometry in rw.atomics(clump):
            tag = frames[frame]["tag"]
            if tag not in enabled:
                continue
            used_tags.append(tag)
            world = self.world[self.tag_frame[tag]]
            mesh = geometries[geometry]
            for name, rgba, strips in rw.primitives(mesh):
                arrays = []
                indices = []
                start = 0
                for batch, tri in strips:
                    uv = batch[1].copy()
                    bad_uv = ~np.isfinite(uv)
                    self.repaired_uvs += int(bad_uv.sum())
                    uv[bad_uv] = 0
                    arrays.append(np.column_stack((batch[0], uv, batch[3])))
                    indices.append(tri + start)
                    start += len(batch[0])
                attrs, inverse = np.unique(np.concatenate(arrays), axis=0, return_inverse=True)
                idx = inverse.reshape(-1)[np.concatenate(indices)].reshape(-1)
                pos = attrs[:, :3] @ world[:3, :3].T + world[:3, 3]
                norms = unit(attrs[:, 5:] @ np.linalg.inv(world[:3, :3]))
                # Some native normals are zero. Derive those from adjacent faces.
                missing = np.linalg.norm(norms, axis=1) < 0.5
                if missing.any():
                    tri = idx.reshape(-1, 3)
                    a, b, c = pos[tri].transpose(1, 0, 2)
                    face = np.cross(b - a, c - a)
                    fallback = np.zeros_like(norms)
                    for v in tri.T:
                        np.add.at(fallback, v, face)
                    norms[missing] = unit(fallback[missing])
                    norms[np.linalg.norm(norms, axis=1) < 0.5] = [0, 1, 0]
                joints = np.zeros((len(pos), 4), np.uint8)
                joints[:, 0] = self.joint_index[tag]
                weights = np.zeros((len(pos), 4), np.float32)
                weights[:, 0] = 1
                attr = dict(POSITION=self.accessor(pos, "VEC3", "<f4", 5126, 34962, True),
                            NORMAL=self.accessor(norms, "VEC3", "<f4", 5126, 34962),
                            TEXCOORD_0=self.accessor(attrs[:, 3:5], "VEC2", "<f4", 5126, 34962),
                            JOINTS_0=self.accessor(joints, "VEC4", "u1", 5121, 34962),
                            WEIGHTS_0=self.accessor(weights, "VEC4", "<f4", 5126, 34962))
                output.append(dict(attributes=attr, material=self.material(name, rgba, images),
                                   indices=self.accessor(idx, "SCALAR", "<u2", 5123, 34963),
                                   extras=dict(hanimTag=tag, sourceGeometry=geometry)))
                self.triangles += len(idx) // 3
        if set(used_tags) != set(enabled):
            raise ValueError(f"{row['name']} has inconsistent loader and atomic tags: "
                             f"{set(used_tags) ^ set(enabled)}")
        if output:
            self.doc["scenes"][0]["nodes"].append(len(self.doc["nodes"]))
            self.doc["nodes"].append(dict(name=row["name"], mesh=len(self.doc["meshes"]), skin=0,
                                          extras=dict(itemId=row["item_id"], afsId=row["model_afs"])))
            self.doc["meshes"].append(dict(name=row["name"], primitives=output))

    def add_animation(self, name, tracks):
        animation = dict(name=name, channels=[], samplers=[])
        for node, track in zip(self.joints, tracks, strict=True):
            time = self.accessor([k[0] for k in track], "SCALAR", "<f4", 5126, bounds=True)
            rotations = unit(np.array([k[1] for k in track]))
            for i in range(1, len(rotations)):
                if np.dot(rotations[i - 1], rotations[i]) < 0:
                    rotations[i] *= -1
            for path, shape, value in [("rotation", "VEC4", rotations),
                                       ("translation", "VEC3", [k[2] for k in track])]:
                out = self.accessor(value, shape, "<f4", 5126)
                index = len(animation["samplers"])
                animation["samplers"].append(dict(input=time, output=out))
                animation["channels"].append(dict(sampler=index, target=dict(node=node, path=path)))
        self.doc.setdefault("animations", []).append(animation)

    def save(self, path):
        self.binary.extend(b"\0" * (-len(self.binary) % 4))
        self.doc["buffers"] = [dict(byteLength=len(self.binary))]
        data = json.dumps(self.doc, separators=(",", ":"), allow_nan=False).encode()
        data += b" " * (-len(data) % 4)
        with path.open("wb") as f:
            f.write(struct.pack("<4sIIII", b"glTF", 2, 28 + len(data) + len(self.binary),
                                len(data), 0x4E4F534A))
            f.write(data)
            f.write(struct.pack("<I4s", len(self.binary), b"BIN\0"))
            f.write(self.binary)
