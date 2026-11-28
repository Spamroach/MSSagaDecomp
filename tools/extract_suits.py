"""Extract the USA disc's mobile suit reference workspace. Run with py -3 tools/extract_suits.py."""
import argparse
import csv
import hashlib
import json
from pathlib import Path
import re

from afs_extract import read_toc
from ps2dec import decompress
import suit_renderware as rw
from suit_gltf import SuitGLB


ROOT = Path(__file__).resolve().parents[1]
ELF_SHA1 = "b23d39e5520047ca2a14c43d8f8ce36f1394764b"
# SLUS_212.70 LOAD segment starts at file offset 0x1000, VA 0x100000.
VA_DELTA = 0xFF000
SLOTS = [
    (0, 39, "body", 0x286FB0, 9, 0x286FD8),
    (39, 78, "legs", 0x286FC0, 8, 0x287138),
    (78, 127, "right_arm", 0x286FC8, 5, 0x2872D0),
    (127, 174, "left_arm", 0x286FD0, 5, 0x2873C8),
    (174, 221, "right_shoulder", None, 1, 0x287270),
    (221, 268, "left_shoulder", None, 1, 0x2872A0),
]


def write_json(path, value):
    path.write_text(json.dumps(value, indent=2, allow_nan=False) + "\n", encoding="utf-8")


def write_csv(path, rows):
    with path.open("w", encoding="utf-8", newline="") as out:
        writer = csv.DictWriter(out, fieldnames=rows[0].keys())
        writer.writeheader()
        writer.writerows(rows)


def string(data):
    return data.split(b"\0")[0].decode("ascii")


class Archive:
    def __init__(self, stream):
        self.f = stream
        self.toc = read_toc(stream)

    def get(self, index):
        _, _, offset, size = self.toc[index]
        self.f.seek(offset)
        return decompress(self.f.read(size))[0]

    def name(self, index):
        return self.toc[index][1]


def enabled_tags(elf, item):
    for start, stop, slot, tags_va, width, mask_va in SLOTS:
        if start <= item < stop:
            tags = (elf[tags_va - VA_DELTA:tags_va - VA_DELTA + width] if tags_va
                    else [19 if slot == "right_shoulder" else 20])
            off = mask_va - VA_DELTA + (item - start) * width
            return slot, [tag for tag, flag in zip(tags, elf[off:off + width]) if flag == 1]
    return "enemy_body", []


def extract_sources(out, archive, elf, items):
    rows = []
    entries = []
    variants = {}
    for index, filename, _, _ in archive.toc:
        match = re.fullmatch(r"(c\d{3}(?:bd|lg|ar|al|sr|sl))(\d\d)\.cmp", filename)
        if match:
            variants.setdefault(match[1], []).append(dict(afs=index, name=filename))
    for item in range(351):
        model, texture = rw.unpack("HH", elf, 0x286080 - VA_DELTA + item * 4)
        nm = string(items[item * 40:item * 40 + 31])
        src = archive.name(model)
        stem = Path(src).stem
        raw = archive.get(model)
        streams = rw.members(raw)
        source_files = []
        for i, stream in enumerate(streams):
            kind, = rw.unpack("I", stream)
            suffix = {16: "dff", 22: "txd"}[kind]
            filename = f"{stem}{'_' + str(i) if i else ''}.{suffix}"
            (out / "source" / filename).write_bytes(stream)
            source_files.append(filename)
        texture_name = Path(archive.name(texture)).stem + ".txd"
        (out / "source" / texture_name).write_bytes(archive.get(texture))
        clump = rw.child(streams[0], 16)
        frames = rw.frames(clump)
        atomics = rw.atomics(clump)
        geometries = rw.children(rw.child(clump, 26), 15)
        slot, tags = enabled_tags(elf, item)
        enemy_flag = None if item < 268 else elf[0x2874D8 - VA_DELTA + item - 268]
        frame_file = f"rigs/{stem}.json"
        write_json(out / frame_file, dict(source=src, matrix_order="column-major",
                   frames=frames, atomics=[dict(frame=i, tag=frames[i]["tag"], geometry=g)
                                           for i, g in atomics]))
        row = dict(item_id=item, name=nm, slot=slot, model_afs=model, texture_afs=texture,
                   model=src, base_texture=archive.name(texture), rig=frame_file,
                   frame_count=len(frames), enabled_tags=tags, enemy_rig_flag=enemy_flag,
                   skin_plugin_geometries=[i for i, g in enumerate(geometries)
                                           if rw.children(rw.child(g, 3), 0x116)],
                   model_streams=source_files, texture_stream=texture_name,
                   texture_variants=variants.get(stem[:-2], []))
        rows.append(row)
        entries.append(dict(item_id=item, name=nm, slot=slot, model_afs=model, model=src,
                            texture_afs=texture, base_texture=archive.name(texture),
                            frame_count=len(frames), rig=frame_file))
    write_csv(out / "parts.csv", entries)
    write_json(out / "parts.json", rows)
    return rows


def loadouts(block, size, part_offset, name_size, elf, enemy):
    rows = []
    for offset in range(0, len(block), size):
        record = block[offset:offset + size]
        parts = rw.unpack("6H", record, part_offset)
        body = parts[0]
        shared = (not enemy or all(p != 0xFFFF for p in parts[3:]) or
                  (268 <= body <= 350 and elf[0x2874D8 - VA_DELTA + body - 268] != 255))
        rows.append(dict(record=offset // size, name=string(record[:name_size]),
                         body=body, right_shoulder=parts[1], left_shoulder=parts[2],
                         right_arm=parts[3], left_arm=parts[4], legs=parts[5],
                         rig="md00_00" if shared else "body clump",
                         weapon_ids=list(rw.unpack("4H", record, part_offset + 12)),
                         part_color_offsets=list(record[part_offset + 20:part_offset + 26])))
    return rows


def extract_animations(out, archive, gm):
    clips = []
    for i, name, _, _ in archive.toc:
        if not re.fullmatch(r"md\d\d_\d\d\.cmp", name) or i == 983:
            continue
        raw = archive.get(i)
        path = Path(name).stem
        (out / "motions" / (path + ".anm")).write_bytes(raw)
        duration, tracks = rw.animation(raw)
        shared = len(tracks) == len(gm.joints)
        if shared:
            gm.add_animation(path, tracks)
        else:
            write_json(out / "motions" / (path + ".json"),
                       dict(track_order="stream order, target hierarchy unresolved",
                            key_layout=["time", "quaternion_xyzw", "translation_xyz"], tracks=tracks))
        clips.append(dict(afs_id=i, file=name, seconds=duration, tracks=len(tracks),
                          exported_to_master=shared))
    gm.save(out / "motions" / "GM_motion_library.glb")
    write_csv(out / "motions" / "clips.csv", clips)


def extract(out, archive, elf):
    for directory in ("source", "rigs", "suits", "motions"):
        (out / directory).mkdir(parents=True, exist_ok=True)
    if archive.name(983) != "md00_00.cmp" or archive.name(14) != "glbdata.cmp":
        raise ValueError("Unexpected AFS revision")
    raw = archive.get(983)
    (out / "source" / "md00_00.dff").write_bytes(raw)
    master = rw.frames(rw.child(raw, 16))
    write_json(out / "rigs" / "md00_00.json", dict(source="md00_00.cmp", afs=983,
               matrix_order="column-major", frames=master))
    global_data = rw.members(archive.get(14))
    parts = extract_sources(out, archive, elf, global_data[2])
    enemies = loadouts(global_data[10], 100, 0x3A, 16, elf, True)
    starters = loadouts(global_data[1], 124, 0x52, 16, elf, False)
    write_json(out / "loadouts.json", dict(slot_empty=65535, starting_units=starters, enemies=enemies))
    by_model = {part["model"]: part for part in parts}
    suits = []
    for body in parts[:39]:
        family = body["model"][:4]
        template = SuitGLB(body["name"], master)
        ids = []
        for slot in ("bd", "lg", "ar", "al", "sr", "sl"):
            src = f"{family}{slot}df.cmp"
            # The Zaku I loadout in glbdata uses left shoulder item 227 (c040sl).
            if src == "c007sldf.cmp":
                zaku = next(e for e in enemies if e["name"] == "Zaku I")
                part = parts[zaku["left_shoulder"]]
            else:
                part = by_model[src]
            ids.append(part["item_id"])
            clump = rw.child((out / "source" / part["model_streams"][0]).read_bytes(), 16)
            images = rw.textures((out / "source" / part["texture_stream"]).read_bytes())
            template.add_part(part, clump, images, part["enabled_tags"])
        slug = re.sub(r"[^a-zA-Z0-9]+", "_", body["name"]).strip("_")
        filename = f"{family}_{slug}.glb"
        template.save(out / "suits" / filename)
        suits.append(dict(family=family, name=body["name"], file=f"suits/{filename}",
                          triangles=template.triangles, repaired_uv_components=template.repaired_uvs,
                          parts=ids))
        if family == "c001":
            extract_animations(out, archive, template)
    write_csv(out / "suits.csv", suits)
    print(f"Exported {len(suits)} modular suits, {len(parts)} part/body records "
          f"and {len(enemies)} enemy loadouts to {out}")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--disc", type=Path, default=ROOT / "disc_extracted")
    parser.add_argument("--out", type=Path, default=ROOT / "extracted" / "suit_workspace")
    args = parser.parse_args()
    executable = (args.disc / "SLUS_212.70").read_bytes()
    if hashlib.sha1(executable).hexdigest() != ELF_SHA1:
        parser.error("Part table addresses require the USA executable SLUS_212.70")
    with (args.disc / "AFSLIST0.AFS").open("rb") as stream:
        extract(args.out, Archive(stream), executable)
