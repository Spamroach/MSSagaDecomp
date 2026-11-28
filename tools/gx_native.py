"""Write the rigid PS2 RenderWare geometry and indexed textures used by the GX project."""
import struct

import numpy as np

import suit_renderware as rw


VERSION = 0x1803FFFF


def pack(fmt, *values):
    return struct.pack("<" + fmt, *values)


def chunk(tag, payload):
    return pack("3I", tag, len(payload), VERSION) + payload


def children(data):
    p = 0
    while p < len(data):
        tag, size, _ = rw.unpack("3I", data, p)
        if p + 12 + size > len(data):
            raise ValueError("Chunk out of bounds")
        yield tag, data[p + 12:p + 12 + size]
        p += size + 12


def replace(data, tag, payload):
    if sum(k == tag for k, _ in children(data)) != 1:
        raise ValueError(f"Expected one chunk {tag}")
    return b"".join(chunk(k, payload if k == tag else v) for k, v in children(data))


def rename_first_string(data, name):
    value = name.encode("ascii") + b"\0"
    value += b"\0" * (-len(value) % 4)
    result = bytearray()
    for k, v in children(data):
        if k == 2 and value is not None:
            v, value = value, None
        result.extend(chunk(k, v))
    return bytes(result)


def material(template, name):
    return replace(template, 6, rename_first_string(rw.child(template, 6), name))


def raster_name(texture):
    return rw.children(texture, 2)[0].split(b"\0")[0].decode("ascii")


def palette_location(texture):
    header, pixels = list(children(rw.children(texture, 1)[1]))
    width, height, depth = rw.unpack("III", header[1])
    if depth != 4:
        raise ValueError("GX materials expect a four-bit indexed raster")
    start = rw.unpack("I", header[1], 48)[0] + 80
    return width, height, pixels[1], start


def palette(texture):
    _, _, pixels, start = palette_location(texture)
    return pixels[start:start + 64]


def replace_palette(texture, rgba):
    _, _, pixels, start = palette_location(texture)
    result = []
    for tag, value in children(texture):
        if tag == 1 and len(value) > 8:
            header, raster = children(value)
            value = chunk(*header) + chunk(raster[0], pixels[:start] + rgba + pixels[start + 64:])
        result.append(chunk(tag, value))
    return b"".join(result)


def tinted(pal, rgb):
    colors = np.frombuffer(pal, np.uint8).reshape(16, 4).copy()
    ramp = colors[:, :3].astype(float) @ [0.2126, 0.7152, 0.0722]
    ramp /= max(1, ramp.max())
    colors[:, :3] = np.rint(ramp[:, None] * np.array(rgb)).astype(np.uint8)
    return colors.tobytes()


def armor_raster(texture, role):
    """Write a shaded 4-bit armor tile into the GS index plane before CLUT lookup."""
    w,h,pixels,_ = palette_location(texture)
    tw, th = rw.unpack("II",pixels,32)
    pitch = tw * 2
    if (w,h) != (pitch,th*2):
        raise ValueError("Unexpected padding in GX donor raster")
    y,x = np.indices((h,w))
    u,v = (x+.5)/w,(y+.5)/h
    edge = np.minimum.reduce((u,1-u,v,1-v))
    index = 11.6 + 1.8*(1-v) + .75*(1-u) + .30*np.sin(x*.73+y*.31)
    index -= np.maximum(0.,.18-edge)*22
    if role == "green":
        index = 10 + 4*(1-v) + .8*(1-u)
    if role == "dark":
        index.fill(5)
    tile = np.clip(np.rint(index),0,15).astype("u1")
    sw = x ^ ((((y>>1)^(y>>2))&1)<<2)
    offset = ((y & ~3)*pitch+(y&1)*2*pitch+((sw&7)|((sw>>1)&~7))*4
              + ((sw>>3)&1)*2+((y>>1)&1))
    nibbles = np.zeros(w*h,dtype="u1")
    nibbles[offset] = tile
    packed = (nibbles[::2] | (nibbles[1::2] << 4)).tobytes()
    result = []
    for tag,value in children(texture):
        if tag == 1 and len(value)>8:
            header, raster = children(value)
            value = chunk(*header)+chunk(raster[0],pixels[:80]+packed+pixels[80+len(packed):])
        result.append(chunk(tag,value))
    return b"".join(result)


def texture_dictionary(base, extras):
    inside = rw.child(base, 22)
    n, platform = rw.unpack("HH", rw.child(inside, 1))
    parts = [chunk(1, pack("HH", n + len(extras), platform))]
    parts.extend(chunk(21, v) for v in rw.children(inside, 21) + extras)
    parts.append(chunk(3, rw.child(inside, 3)))
    return chunk(22, b"".join(parts))


def vertex_streams(geometry):
    ext = rw.child(geometry, 3)
    native = bytearray(rw.child(ext, 0x510))
    splits = rw.unpack("I", rw.child(ext, 0x50E), 4)[0]
    cursor = 16
    batches = []
    for _ in range(splits):
        size = rw.unpack("I", native, cursor)[0]
        payload = memoryview(native)[cursor+8:cursor+8+size]
        batches.extend(rw.vif_strips(payload))
        cursor += 8+size
    return native, batches


def match_envelope(geometry, reference, matrix):
    """Match each rigid piece's world-space bind bounds without moving its pivot."""
    data,batches = vertex_streams(geometry)
    _,original = vertex_streams(reference)
    basis,origin = matrix[:3,:3],matrix[:3,3]
    def bounds(strips):
        p=np.vstack([b[0] for b in strips]) @ basis.T + origin
        return p.min(axis=0),p.max(axis=0)
    low,high=bounds(batches)
    target_low,target_high=bounds(original)
    scale=(target_high-target_low)/(high-low)
    inv=np.linalg.inv(basis)
    for attr in batches:
        world=attr[0] @ basis.T + origin
        attr[0][:]=((world-low)*scale + target_low-origin) @ inv.T
        normal=attr[3] @ inv / scale @ basis
        norm=np.maximum(1e-12,np.linalg.norm(normal,axis=1,keepdims=True))
        attr[3][:]=np.rint(127*normal/norm).astype('i1')
    v=np.vstack([b[0] for b in batches])
    center=(v.min(axis=0)+v.max(axis=0))*.5
    radius=np.linalg.norm(v-center,axis=1).max()
    meta=bytearray(rw.child(geometry,1))
    struct.pack_into('<4f',meta,16,*center,radius)
    ext=replace(rw.child(geometry,3),0x510,data)
    return replace(replace(geometry,3,ext),1,meta)


def dma_strip(faces):
    # Join triangle lists with repeated vertices. An even number of new strip
    # entries per triangle keeps the original winding through every connector.
    strip = [faces[0, 0], faces[0, 1], faces[0, 2]]
    for i, (a, b, c) in enumerate(faces[1:]):
        if i == 0:
            strip.append(strip[-1])
        strip.extend((strip[-1], a, a, b, c, c))
    strip = np.asarray(strip)
    payload = bytearray()
    start = 0
    while start < len(strip):
        end = min(start + 68, len(strip))
        batch = strip[start:end]
        n = len(batch)
        for opcode, addr, array in [
                (0x68, 0x8000, batch[:, :3].astype("<f4")),
                (0x64, 0x8001, batch[:, 3:5].astype("<f4")),
                (0x6E, 0xC002, batch[:, 8:12].astype("u1")),
                (0x6A, 0x8003, np.rint(np.clip(batch[:, 5:8], -1, 1) * 127).astype("i1"))]:
            payload.extend(b"\0" * (-len(payload) % 16))
            payload.extend(pack("3I", 0, 0x05000000, 0x01000104))
            payload.extend(pack("HBB", addr, n, opcode))
            payload.extend(array.tobytes())
        payload.extend(b"\0" * (-len(payload) % 4))
        # Initial MSCALF selects this material's microprogram. MSCNT resumes it.
        payload.extend(pack("2I", 0x04000000 | n, 0x15000000 if start == 0 else 0x17000000))
        if end == len(strip):
            break
        start = end - 2
    payload.extend(pack("2I", 0x11000000, 0x11000000))
    payload.extend(b"\0" * (-len(payload) % 16))
    dma = pack("4I", 0x60000000 | (len(payload) // 16), 0, 0x11000000, 0x11000000) + payload
    return len(strip), dma


def geometry(groups, template):
    mats = []
    splits = []
    native = bytearray(pack("I", 4))
    verts = []
    total = 0
    for name, faces in groups.items():
        if not len(faces):
            continue
        count, data = dma_strip(faces)
        verts.append(faces[:, :, :3].reshape(-1, 3))
        total += len(faces)
        splits.append(pack("2I", count, len(mats)))
        native.extend(pack("II", len(data), 1) + data)
        mats.append(chunk(7, material(template, name)))
    v = np.concatenate(verts)
    center = (v.max(axis=0) + v.min(axis=0)) / 2
    radius = np.linalg.norm(v - center, axis=1).max()
    meta = pack("4I4f2I", 0x01010077, total, len(v), 1, *center, radius, 0, 0)
    binmesh = pack("3I", 1, len(splits), sum(rw.unpack("I", b)[0] for b in splits)) + b"".join(splits)
    matlist = chunk(1, pack("I", len(mats)) + pack(f"{len(mats)}i", *([-1] * len(mats))))
    return chunk(1, meta) + chunk(8, matlist + b"".join(mats)) + chunk(
        3, chunk(0x50E, binmesh) + chunk(0x510, chunk(1, native)))


def merge_geometry(source, keep, additions):
    """Keep original rigid strips byte-for-byte and append authored native strips."""
    existing = rw.children(rw.child(source, 8), 7)
    new = geometry(additions, existing[0]) if additions else None
    mats, packets, counts, vertices = [], [], [], []
    triangles_count = 0
    for geom, original in [(source, True), (new, False)]:
        if geom is None:
            continue
        geom_mats = rw.children(rw.child(geom, 8), 7)
        ext = rw.child(geom, 3)
        bm = rw.child(ext, 0x50E)
        stream = rw.child(ext, 0x510)
        cursor = 16
        for i in range(rw.unpack("I", bm, 4)[0]):
            count, mid = rw.unpack("II", bm, 12 + 8*i)
            size = rw.unpack("I", stream, cursor)[0]
            packet = stream[cursor:cursor+8+size]
            cursor += 8 + size
            mat = geom_mats[mid]
            name = raster_name(rw.child(mat, 6))
            if original and not keep(name):
                continue
            counts.append(count)
            packets.append(packet)
            mats.append(chunk(7, mat))
            for batch in rw.vif_strips(packet[8:]):
                pos = batch[0]
                vertices.append(pos)
                area = np.cross(pos[1:-1] - pos[:-2], pos[2:] - pos[:-2])
                triangles_count += np.count_nonzero(np.any(area != 0, axis=1))
    v = np.concatenate(vertices)
    center = (v.max(axis=0) + v.min(axis=0)) * .5
    radius = np.linalg.norm(v - center, axis=1).max()
    meta = pack("4I4f2I",0x01010077,triangles_count,len(np.unique(v,axis=0)),1,*center,radius,0,0)
    matlist = chunk(1, pack("I",len(mats)) + b"\xff"*4*len(mats)) + b"".join(mats)
    binmesh = pack("3I",1,len(mats),sum(counts)) + b"".join(pack("II",c,i) for i,c in enumerate(counts))
    native = pack("I",4) + b"".join(packets)
    return chunk(1,meta) + chunk(8,matlist) + chunk(3,chunk(0x50E,binmesh)+chunk(0x510,chunk(1,native)))


def mrg(streams):
    if len(streams) == 1:
        return streams[0]
    data = bytearray(12 + 4 * len(streams))
    offsets = []
    for stream in streams:
        data.extend(b"\0" * (-(len(data) + 4) % 16))
        data.extend(pack("I", len(stream)))
        offsets.append(len(data))
        data.extend(stream)
    data.extend(b"\0" * (-len(data) % 16))
    struct.pack_into("<4sII", data, 0, b"MRG\0", len(data), len(offsets))
    struct.pack_into(f"<{len(offsets)}I", data, 12, *offsets)
    return bytes(data)
