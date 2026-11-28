"""Build a GX-9900 donor-slot prototype and all six independent MS Saga paint banks."""
import argparse
import hashlib
import json
from pathlib import Path

import numpy as np

from extract_suits import Archive, ROOT, write_csv, write_json
from gx_armor import gx_elements, keep_source
import gx_native as native
import suit_renderware as rw
from suit_gltf import SuitGLB


DONORS = [4, 43, 82, 131, 178, 225]
# Each GX role inherits the selected native material's response to the paint menu.
# Default GX paint uses that material's indexed shading ramp in the specified color.
ROLES = {
    "white": ("c005bd07", None),
    "teal": ("c005bd02", (22, 108, 132)),
    "red": ("c005bd09", (166, 49, 55)),
    "gold": ("c005gr02", None),
    "green": ("c005gr02", (63, 202, 132)),
    "metal": ("c005gr04", None),
    "dark": ("c005bd00", None),
}


def project_part(data, row, template):
    streams = rw.members(data)
    clump = rw.child(streams[0], 16)
    frames = rw.frames(clump)
    geo_list = rw.child(clump, 26)
    geos = rw.children(geo_list, 15)
    roles = set()
    slot = row["model"][4:6]
    for frame, gid in rw.atomics(clump):
        tag = frames[frame]["tag"]
        pieces = gx_elements(tag)
        if not pieces and tag != 8:
            continue
        transform = template.world[template.tag_frame[tag]]
        added = {}
        for role, faces in pieces.items():
            roles.add(role)
            a = np.array(faces)
            a[:, :, :3] = (a[:, :, :3] - transform[:3, 3]) @ np.linalg.inv(transform[:3, :3]).T
            a[:, :, 5:8] = a[:, :, 5:8] @ transform[:3, :3]
            added[f"gx99{slot}_{role}"] = a
        reference = geos[gid]
        geom = native.merge_geometry(reference, lambda name: keep_source(tag, name), added)
        geos[gid] = geom if tag == 4 else native.match_envelope(geom,reference,transform)
    geo_list = native.chunk(1, rw.child(geo_list, 1)) + b"".join(native.chunk(15,g) for g in geos)
    modified = native.replace(clump, 26, geo_list)
    streams[0] = native.chunk(16, modified)
    return streams, sorted(roles)


def texture_map(txd):
    return {native.raster_name(t): t for t in rw.children(rw.child(txd,22),21)}


def banks(source, row, body, roles, output):
    slot = row["model"][4:6]
    base = texture_map(source.get(row["texture_afs"]))
    defaults = texture_map(source.get(body["texture_afs"]))
    variants = sorted(row["texture_variants"], key=lambda v: v["afs"])
    if [v["afs"] - row["texture_afs"] for v in variants] != list(range(38)):
        raise ValueError("Unexpected color-offset order")
    bank = []
    for offset, variant in enumerate(variants):
        raw = source.get(variant["afs"])
        current = texture_map(raw)
        donor = texture_map(source.get(body["texture_afs"] + offset))
        extras = []
        for role in roles:
            nm, rgb = ROLES[role]
            raster = native.armor_raster(donor[nm], role)
            # Keep every non-default recolor supplied for this material, including
            # the special offset that also changes normally fixed detail materials.
            if rgb and native.palette(raster) == native.palette(defaults[nm]):
                raster = native.replace_palette(raster, native.tinted(native.palette(raster), rgb))
            extras.append(native.rename_first_string(raster, f"gx99{slot}_{role}"))
        # The reference's toes and soles are teal. Retain the donor's separate
        # trim material and special color behavior, changing only its standard CLUT.
        if slot == "lg" and native.palette(current["c005gr19"]) == native.palette(base["c005gr19"]):
            textures = []
            for nm,t in current.items():
                if nm == "c005gr19":
                    t = native.replace_palette(t,native.tinted(native.palette(t),(22,108,132)))
                textures.append(t)
            inner = rw.child(raw,22)
            raw = native.chunk(22,native.chunk(1,rw.child(inner,1))+
                               b"".join(native.chunk(21,t) for t in textures)+native.chunk(3,rw.child(inner,3)))
        target = native.texture_dictionary(raw,extras)
        filename = Path(variant["name"]).stem + ".txd"
        (output / filename).write_bytes(target)
        bank.append(dict(offset=offset, afs=variant["afs"], replaces=variant["name"],
                         payload=filename, sha256=hashlib.sha256(target).hexdigest()))
    return bank


def build(args):
    w = args.workspace
    path = w / "targets" / "GX-9900"
    out = path / "native"
    out.mkdir(parents=True, exist_ok=True)
    master = json.loads((w / "rigs/md00_00.json").read_text())["frames"]
    parts = json.loads((w / "parts.json").read_text())
    offsets = [int(x) for x in args.paint.split(",")]
    if len(offsets) != 6 or any(not 0 <= x < 38 for x in offsets):
        raise ValueError("Use six offsets 0 to 37 in body, legs, right arm, left arm, right shoulder, left shoulder order")
    suit = SuitGLB("GX-9900 Gundam X", master)
    changes = []
    materials = []
    with (args.disc / "AFSLIST0.AFS").open("rb") as stream:
        archive = Archive(stream)
        for item, color in zip(DONORS, offsets):
            row = parts[item]
            if archive.name(row["model_afs"]) != row["model"]:
                raise ValueError("Mismatch between source archive and workspace")
            streams, roles = project_part(archive.get(row["model_afs"]),row,suit)
            payload = native.mrg(streams)
            filename = Path(row["model"]).stem + (".mrg" if len(streams)>1 else ".dff")
            (out / filename).write_bytes(payload)
            colors = banks(archive,row,parts[DONORS[0]],roles,out)
            changes.append(dict(slot=row["slot"], donor_item=item, model_afs=row["model_afs"],
                                replaces=row["model"], payload=filename, sha256=hashlib.sha256(payload).hexdigest(),
                                paint_base_afs=row["texture_afs"], colors=colors))
            txd = (out / colors[color]["payload"]).read_bytes()
            fit = dict(row, name="GX-9900 " + row["slot"].replace("_"," "))
            suit.add_part(fit,rw.child(rw.members(payload)[0],16),rw.textures(txd),row["enabled_tags"])
            for nm,t in texture_map(txd).items():
                width,height,_,_=native.palette_location(t)
                materials.append(dict(slot=row["slot"],material=nm,width=width,height=height,
                                      bits_per_pixel=4,palette_entries=16,
                                      donor_response=next((ROLES[r][0] for r in roles if nm.endswith("_"+r)),nm)))
        name = "GX-9900" if not any(offsets) else "GX-9900_paint_" + "-".join(map(str,offsets))
        suit.save(path / (name + ".glb"))
        if not any(offsets):
            for motion in ("md01_01.cmp", "md02_01.cmp", "md04_01.cmp"):
                index = next(i for i,n,*_ in archive.toc if n == motion)
                _, tracks = rw.animation(archive.get(index))
                suit.add_animation(Path(motion).stem,tracks)
            suit.save(path / "GX-9900_motion_test.glb")
            write_csv(path/"materials.csv",materials)
            write_json(out/"manifest.json",dict(target="GX-9900", donors=DONORS, entries=changes))
    print(f"{name}: {suit.triangles} triangles, {len(suit.joints)} original joints, {len(materials)} native textures")


if __name__ == "__main__":
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument("--disc",type=Path,default=ROOT/"disc_extracted")
    p.add_argument("--workspace",type=Path,default=ROOT/"extracted"/"suit_workspace")
    p.add_argument("--paint",default="0,0,0,0,0,0",help="Independent archive offsets for the six slots")
    build(p.parse_args())
