"""Build a separate AFSLIST0.AFS for the recomp's PS2X_MODS directory."""
import argparse
import hashlib
import json
import os
from pathlib import Path
import struct
import tempfile

from afs_extract import read_toc
from ps2dec import decompress


def compress_slide(data):
    """Encode the game's SD0 literal, short-match and long-match tokens."""
    encoded = bytearray(12)
    pos = 0
    while pos < len(data):
        flag = len(encoded)
        encoded.append(0)
        for bit in range(8):
            if pos >= len(data):
                break
            hit = data.rfind(data[pos:pos+3], max(0,pos-4095),pos) if pos+3<=len(data) else -1
            if hit < 0:
                encoded.append(data[pos])
                pos += 1
                continue
            length = 3
            limit = min(271, len(data)-pos)
            while length < limit and data[hit+length] == data[pos+length]:
                length += 1
            distance = pos-hit
            encoded[flag] |= 1 << bit
            encoded.extend(((distance & 15)*16 + (length if length<16 else 0),distance>>4))
            if length>=16:
                encoded.append(length-16)
            pos += length
    encoded.extend(bytes(-len(encoded)%4))
    struct.pack_into("<4sII",encoded,0,b"SD0\0",len(encoded),len(data))
    return bytes(encoded)


def align(stream):
    stream.write(bytes(-stream.tell()%2048))


def stage(source, manifest, dest):
    dest.parent.mkdir(parents=True,exist_ok=True)
    if dest.exists():
        raise FileExistsError(f"Choose a new staging path. {dest} already exists")
    mapping = {}
    for part in json.loads(manifest.read_text())["entries"]:
        for record in [dict(part,afs=part["model_afs"]),*part["colors"]]:
            key=record["afs"]
            if key in mapping:
                raise ValueError(f"Duplicate AFS entry {key}")
            mapping[key]=record
    with tempfile.NamedTemporaryFile(
            dir=dest.parent,prefix=".stage-",suffix=".afs",delete=False) as tmp:
        temporary=Path(tmp.name)
    try:
        with source.open("rb") as src, temporary.open("w+b") as out:
            toc=read_toc(src)
            src.seek(0)
            header=bytearray(src.read(toc[0][2]))
            n=len(toc)
            name_offset,name_size=struct.unpack_from("<II",header,8+8*n)
            src.seek(name_offset)
            names=bytearray(src.read(name_size))
            # This release stores a copy of header words in the filename records.
            if any(names[i*48+44:i*48+48]!=header[4+i*4:8+i*4] for i in range(n)):
                raise ValueError("Unexpected AFS filename table layout")
            out.write(header)
            for i,name,old_offset,old_size in toc:
                align(out)
                pos=out.tell()
                if i in mapping:
                    rec=mapping[i]
                    raw=(manifest.parent/rec["payload"]).read_bytes()
                    if name != rec["replaces"] or hashlib.sha256(raw).hexdigest()!=rec["sha256"]:
                        raise ValueError(f"Input mismatch at {i}: {name}")
                    payload=compress_slide(raw)
                    if decompress(payload)[0]!=raw:
                        raise ValueError(f"Compression failed for {name}")
                    out.write(payload)
                else:
                    src.seek(old_offset)
                    left=old_size
                    while left:
                        data=src.read(min(left,1<<20))
                        if not data:
                            raise EOFError(name)
                        out.write(data)
                        left-=len(data)
                struct.pack_into("<II",header,8+8*i,pos,out.tell()-pos)
            align(out)
            struct.pack_into("<II",header,8+8*n,out.tell(),len(names))
            for i in range(n):
                names[i*48+44:i*48+48]=header[4+i*4:8+i*4]
            out.write(names)
            align(out)
            out.seek(0)
            out.write(header)
            out.seek(0)
            rebuilt=read_toc(out)
            if [r[1] for r in toc]!=[r[1] for r in rebuilt]:
                raise ValueError("AFS entry names changed")
            for i,rec in mapping.items():
                _,_,pos,size=rebuilt[i]
                out.seek(pos)
                if hashlib.sha256(decompress(out.read(size))[0]).hexdigest()!=rec["sha256"]:
                    raise ValueError(f"Readback mismatch at AFS {i}")
        # Windows rename also prevents overwriting an existing archive on a racing build.
        if dest.exists():
            raise FileExistsError(dest)
        os.rename(temporary,dest)
    finally:
        temporary.unlink(missing_ok=True)
    print(f"{dest}: verified {len(mapping)} replacement entries out of {len(toc)}")


if __name__ == "__main__":
    p=argparse.ArgumentParser(description=__doc__)
    p.add_argument("archive",type=Path)
    p.add_argument("manifest",type=Path)
    p.add_argument("destination",type=Path)
    a=p.parse_args()
    stage(a.archive,a.manifest,a.destination)
