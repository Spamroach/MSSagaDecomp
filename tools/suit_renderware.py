"""Readers for the MS Saga USA RenderWare streams used by the suit exporter."""
import io
import struct

import numpy as np
from PIL import Image


def unpack(fmt, data, offset=0):
    return struct.unpack_from("<" + fmt, data, offset)


def children(data, kind):
    offset = 0
    result = []
    while offset < len(data):
        tag, size, _ = unpack("III", data, offset)
        start = offset + 12
        offset = start + size
        if offset > len(data):
            raise ValueError(f"RenderWare chunk {tag:#x} exceeds its container")
        if tag == kind:
            result.append(data[start:offset])
    return result


def child(data, kind):
    value, = children(data, kind)
    return value


def members(data):
    if data[:4] != b"MRG\0":
        return [data]
    size, count = unpack("II", data, 4)
    if size != len(data):
        raise ValueError("Invalid MRG length")
    result = []
    for offset in unpack(f"{count}I", data, 12):
        length, = unpack("I", data, offset - 4)
        if offset < 12 + count * 4 or offset + length > size:
            raise ValueError("Invalid MRG member")
        result.append(data[offset:offset + length])
    return result


def frames(clump):
    frame_list = child(clump, 14)
    records = child(frame_list, 1)
    count, = unpack("I", records)
    extensions = children(frame_list, 3)
    if len(extensions) != count or len(records) != 4 + 56 * count:
        raise ValueError("Invalid frame list")
    result = []
    for i, ext in enumerate(extensions):
        values = unpack("12fiI", records, 4 + i * 56)
        parent, flags = values[-2:]
        if not -1 <= parent < i:
            raise ValueError("Invalid frame parent")
        matrix = np.eye(4)
        matrix[:3, :] = np.array(values[:12]).reshape(4, 3).T
        record = dict(frame=i, parent=parent, flags=flags, tag=None,
                      local_matrix=matrix.T.flatten().tolist())
        for h in children(ext, 0x11E):
            version, tag, nodes = unpack("IiI", h)
            record.update(tag=tag, hanim_version=version)
            if nodes:
                flags, stride = unpack("II", h, 12)
                record.update(hierarchy_flags=flags, keyframe_size=stride,
                              hierarchy=[dict(tag=t, index=j, flags=f) for t, j, f
                                         in struct.iter_unpack("<iiI", h[20:])])
                if len(record["hierarchy"]) != nodes:
                    raise ValueError("Invalid HAnim hierarchy")
        result.append(record)
    return result


def atomics(clump):
    return [unpack("iiII", child(a, 1))[:2] for a in children(clump, 20)]


def textures(dictionary):
    """Decode the top mip of the game's PS2 paletted GIF transfers into PNGs."""
    result = {}
    for tex in children(child(dictionary, 22), 21):
        name = children(tex, 2)[0].split(b"\0")[0].decode("ascii")
        header, data = children(children(tex, 1)[1], 1)
        width, height, depth, _ = unpack("4I", header)
        palette_offset, = unpack("I", header, 48)
        tw, th = unpack("II", data, 32)
        pitch = tw * 2
        if depth not in (4, 8) or width > pitch or height > th * 2:
            raise ValueError(f"Unsupported raster {name} ({width}, {height}, {depth})")
        # The PS2 transfer reorders each group of four raster lines.
        y, x = np.indices((height, width))
        sx = x ^ ((((y >> 1) ^ (y >> 2)) & 1) << 2)
        xbits = (sx & 7) | ((sx >> 1) & ~7)
        address = ((y & ~3) * pitch + (y & 1) * 2 * pitch
                   + xbits * 4 + ((sx >> 3) & 1) * 2 + ((y >> 1) & 1))
        packed = np.frombuffer(data[80:palette_offset], np.uint8)
        if depth == 4:
            index = (packed[address // 2] >> ((address % 2) * 4)) & 15
        else:
            index = packed[address]
            index = (index & 0xE7) | ((index & 8) << 1) | ((index & 16) >> 1)
        palette = np.frombuffer(data, np.uint8, (1 << depth) * 4, palette_offset + 80)
        rgba = palette.reshape(-1, 4)[index]
        rgba[:, :, 3] = np.minimum(255, rgba[:, :, 3].astype(int) * 2)
        out = io.BytesIO()
        Image.fromarray(rgba).save(out, format="PNG")
        result[name] = out.getvalue()
    return result


def vif_strips(block):
    """One inline RET DMA chain. Each kick starts a new triangle-strip batch."""
    tag, = unpack("I", block)
    end = 16 + (tag & 0xFFFF) * 16
    if tag >> 28 != 6 or end > len(block):
        raise ValueError("Expected an inline rigid-geometry DMA chain")
    offset = 8  # The upper half of the tag also contains VIF commands.
    attributes = {}
    formats = {0x68: (0, "<f4", 3), 0x64: (1, "<f4", 2),
               0x6E: (2, "u1", 4), 0x6A: (3, "i1", 3)}
    while offset < end:
        addr, count, opcode = unpack("HBB", block, offset)
        offset += 4
        if opcode in formats:
            slot, dtype, components = formats[opcode]
            if addr & 1023 != slot or slot in attributes:
                raise ValueError("Unexpected VIF destination")
            values = np.frombuffer(block, dtype, (count or 256) * components, offset)
            attributes[slot] = values.reshape(-1, components)
            offset += (values.nbytes + 3) & ~3
        elif opcode in (0x14, 0x15, 0x17):
            if set(attributes) != set(range(4)) or len({len(v) for v in attributes.values()}) != 1:
                raise ValueError("Incomplete VIF vertex batch")
            yield attributes
            attributes = {}
        elif opcode not in (0, 1, 4, 5, 0x11):
            raise ValueError(f"Unexpected VIF opcode {opcode:#x}")
    if offset != end or attributes:
        raise ValueError("Unterminated VIF vertex batch")


def primitives(geometry):
    ext = child(geometry, 3)
    bin_mesh = child(ext, 0x50E)
    mode, count, total = unpack("III", bin_mesh)
    native = child(ext, 0x510)
    # The inner STRUCT advertises the original allocation, before unused PS2
    # alignment space was removed. The outer chunk and per-split sizes are exact.
    if mode != 1 or unpack("I", native)[0] != 1 or unpack("I", native, 12)[0] != 4:
        raise ValueError("Expected a PS2 native triangle strip")
    materials = children(child(geometry, 8), 7)
    cursor = 16
    consumed = 0
    for i in range(count):
        strip_size, mat_id = unpack("II", bin_mesh, 12 + 8 * i)
        size, inline = unpack("II", native, cursor)
        if inline != 1 or cursor + 8 + size > len(native):
            raise ValueError("Invalid rigid split")
        block = native[cursor + 8:cursor + 8 + size]
        cursor += 8 + size
        mat = materials[mat_id]
        texture = children(mat, 6)
        name = children(texture[0], 2)[0].split(b"\0")[0].decode("ascii") if texture else None
        rgba = tuple(child(mat, 1)[4:8])
        parts = []
        seen = 0
        for batch in vif_strips(block):
            pos = batch[0]
            tri = np.lib.stride_tricks.sliding_window_view(np.arange(len(pos)), 3).copy()
            tri[1::2] = tri[1::2, ::-1]
            # Strip connectors repeat positions, including across material seams.
            a, b, c = pos[tri].transpose(1, 0, 2)
            tri = tri[np.any(np.cross(b - a, c - a) != 0, axis=1)]
            if seen:
                seen -= 2  # RenderWare repeats the previous pair after each kick.
            seen += len(pos)
            if len(tri):
                parts.append((batch, tri))
        if seen != strip_size:
            raise ValueError(f"Strip length {seen} differs from BinMesh {strip_size}")
        consumed += seen
        if parts:
            yield name, rgba, parts
    if cursor != len(native) or consumed != total:
        raise ValueError("Native split table disagrees with BinMesh")


def animation(data):
    payload = child(data, 27)
    version, scheme, count, flags, duration = unpack("IIIIf", payload)
    keys = list(struct.iter_unpack("<8fi", payload[20:]))
    if (version, scheme) != (256, 1) or count != len(keys):
        raise ValueError("Unexpected HAnim keys")
    owners = []
    tracks = []
    for time, x, y, z, w, tx, ty, tz, previous in keys:
        if time == 0:
            owner = len(tracks)
            tracks.append([])
        else:
            if previous % 36 or not 0 <= previous // 36 < len(owners):
                raise ValueError("Invalid animation predecessor")
            owner = owners[previous // 36]
            if time <= tracks[owner][-1][0]:
                raise ValueError("Non-increasing animation time")
        owners.append(owner)
        tracks[owner].append((time, (x, y, z, w), (tx, ty, tz)))
    return duration, tracks
