"""Check the GX prototype against the donor rig, paint banks, motions and staged AFS."""
import hashlib
import json
import struct
from pathlib import Path

import numpy as np

from build_gundam_x import texture_map
from extract_suits import Archive, ROOT, write_json
from gx_native import palette, palette_location


class Glb:
    def __init__(self, file):
        raw = file.read_bytes()
        size, = struct.unpack_from("<I", raw, 12)
        self.doc = json.loads(raw[20:20 + size])
        self.binary = memoryview(raw)[28 + size:]

    def view(self, index):
        view = self.doc["bufferViews"][index]
        start = view.get("byteOffset", 0)
        return self.binary[start:start + view["byteLength"]]

    def accessor(self, index):
        a = self.doc["accessors"][index]
        return self.view(a["bufferView"])

    def pieces(self):
        result = {}
        skin = self.doc["skins"][0]
        tags = [self.doc["nodes"][n]["extras"]["hanimTag"] for n in skin["joints"]]
        for mesh in self.doc["meshes"]:
            for prim in mesh["primitives"]:
                tag = prim["extras"]["hanimTag"]
                a = prim["attributes"]
                ids = np.frombuffer(self.accessor(a["JOINTS_0"]), "u1").reshape(-1, 4)
                weights = np.frombuffer(self.accessor(a["WEIGHTS_0"]), "<f4").reshape(-1, 4)
                assert np.all(ids[:, 0] == tags.index(tag)) and np.all(weights == [1, 0, 0, 0])
                positions = np.frombuffer(self.accessor(a["POSITION"]), "<f4").reshape(-1, 3)
                result.setdefault(tag, []).append(positions)
        return {tag: np.stack([np.vstack(values).min(axis=0), np.vstack(values).max(axis=0)])
                for tag, values in result.items()}

    def clip(self, animation):
        result = {}
        for c in animation["channels"]:
            sampler = animation["samplers"][c["sampler"]]
            key = (c["target"]["node"], c["target"]["path"])
            result[key] = (self.accessor(sampler["input"]), self.accessor(sampler["output"]))
        return result

    def image_for(self, material):
        pbr = self.doc["materials"][material]["pbrMetallicRoughness"]
        texture = self.doc["textures"][pbr["baseColorTexture"]["index"]]
        return self.view(self.doc["images"][texture["source"]]["bufferView"])


def check_rig(gx, donor):
    skin = donor.doc["skins"][0]
    assert gx.doc["skins"][0] == skin
    assert gx.doc["nodes"][:44] == donor.doc["nodes"][:44]
    assert gx.accessor(skin["inverseBindMatrices"]) == donor.accessor(skin["inverseBindMatrices"])
    original, fitted = donor.pieces(), gx.pieces()
    assert original.keys() == fitted.keys()
    errors = {tag: float(np.abs(fitted[tag] - original[tag]).max()) for tag in fitted}
    assert len(errors) == 24 and {k for k, v in errors.items() if v > 1e-6} == {4}
    body = [v for tag, v in fitted.items() if tag != 4]
    return dict(joints=len(skin["joints"]), inverse_bind_bytes_identical=True,
                transforms_and_parents_identical=True, rigid_joint_weights_verified=True,
                max_body_error=max(v for k, v in errors.items() if k != 4),
                body_height=float(max(float(v[1, 1]) for v in body) - min(float(v[0, 1]) for v in body)),
                max_axis_error_by_tag=errors, custom_backpack_tag=4)


def check_motion(motion, library):
    reference = {a["name"]: library.clip(a) for a in library.doc["animations"]}
    result = {}
    for animation in motion.doc["animations"]:
        name = animation["name"]
        channels = motion.clip(animation)
        assert len(channels) == 86 and channels == reference[name]
        moved = {node for (node, _), (times, data) in channels.items()
                 if np.ptp(np.frombuffer(data, "<f4").reshape(len(times) // 4, -1), axis=0).max() > 1e-4}
        result[name] = dict(matching_channels=len(channels), joints_changing_during_clip=len(moved))
    assert len(result) == 3 and sum(bool(r["joints_changing_during_clip"]) for r in result.values()) >= 2
    return result


def check_paint(base, paint, native, entries):
    result = {}
    for original, repainted, record in zip(base.doc["meshes"], paint.doc["meshes"], entries, strict=True):
        changed = 0
        for a, b in zip(original["primitives"], repainted["primitives"], strict=True):
            assert a["extras"] == b["extras"] and base.accessor(a["indices"]) == paint.accessor(b["indices"])
            assert all(base.accessor(index) == paint.accessor(b["attributes"][name])
                       for name, index in a["attributes"].items())
            changed += base.image_for(a["material"]) != paint.image_for(b["material"])
        assert bool(changed) == (record["slot"] == "body")
        baseline = {}
        palettes = set()
        assert len(record["colors"]) == 38
        for offset, row in enumerate(record["colors"]):
            assert row["afs"] == record["paint_base_afs"] + offset == record["paint_base_afs"] + row["offset"]
            textures = texture_map((native / row["payload"]).read_bytes())
            planes = {}
            for name, texture in textures.items():
                w, h, pixels, _ = palette_location(texture)
                planes[name] = (w, h, pixels[80:80 + w * h // 2])
                assert len(palette(texture)) == 64
            if offset == 0:
                baseline = planes
            assert planes == baseline
            palettes.add(tuple(palette(textures[name]) for name in sorted(textures)))
        result[record["slot"]] = dict(native_choices=38, indexed_textures=len(baseline),
                                      distinct_combined_palettes=len(palettes),
                                      primitives_changed_in_body_paint_example=changed)
    return result


def check_archive(stock, staged, entries):
    records = {r["afs"]: r for entry in entries
               for r in [dict(entry, afs=entry["model_afs"]), *entry["colors"]]}
    with stock.open("rb") as first, staged.open("rb") as second:
        src, mod = Archive(first), Archive(second)
        for original, built in zip(src.toc, mod.toc, strict=True):
            i, name, offset, size = original
            assert (i, name) == built[:2]
            if i in records:
                assert records[i]["replaces"] == name
                assert hashlib.sha256(mod.get(i)).hexdigest() == records[i]["sha256"]
            else:
                assert size == built[3]
                first.seek(offset)
                second.seek(built[2])
                for start in range(0, size, 1 << 20):
                    count = min(size - start, 1 << 20)
                    assert first.read(count) == second.read(count)
    return dict(replacements=len(records), unchanged_payloads=len(src.toc) - len(records),
                archive_bytes=staged.stat().st_size)


def main():
    workspace = ROOT / "extracted/suit_workspace"
    target = workspace / "targets/GX-9900"
    native = target / "native"
    entries = json.loads((native / "manifest.json").read_text())["entries"]
    gx = Glb(target / "GX-9900.glb")
    fit = check_rig(gx, Glb(workspace / "suits/c005_Gundam.glb"))
    motion = check_motion(Glb(target / "GX-9900_motion_test.glb"), Glb(workspace / "motions/GM_motion_library.glb"))
    paint = check_paint(gx, Glb(target / "GX-9900_paint_8-0-0-0-0-0.glb"), native, entries)
    archive = check_archive(ROOT / "disc_extracted/AFSLIST0.AFS", target / "recomp_mod/AFSLIST0.AFS", entries)
    output = target / "validation/fit.json"
    output.parent.mkdir(exist_ok=True)
    write_json(output, dict(fit=fit, motion=motion, paint=paint, archive=archive))
    print(output)


if __name__ == "__main__":
    main()
