"""MS Saga (SLUS-212.70) file decompressors, ported from the game's own routines.

All three formats share a 12-byte header:  magic[4]  u32 compressed_size  u32 decompressed_size
followed by the stream at +0x0C. The game picks the decoder by magic in FUN_0010bae8 (0x10BAE8):
  'CMP0' -> PS_DecZero   (0x10CE68)  zero-run / literal-run pairs
  'RLN0' -> PS_DecRunlen (0x10D078)  signed run-length
  'SD0\\0' -> PS_DecSlide  (0x10D1D0)  LZ with flag bytes
  other  -> raw copy

Usage as a script:  py -I ps2dec.py <in.cmp> <out.bin>
"""
import struct
import sys

MAGIC_CMP0 = b'CMP0'
MAGIC_RLN0 = b'RLN0'
MAGIC_SD0 = b'SD0\0'


def header(data):
    magic, csize, dsize = struct.unpack_from('<4sII', data, 0)
    return magic, csize, dsize


def dec_slide(data):
    """PS_DecSlide. Flag byte, LSB first: 0 = literal byte, 1 = token (low nibble of first byte selects kind).
    Once the remaining flag bits are all zero the decoder bulk-copies them as literals (same result)."""
    _, _, dsize = header(data)
    src = 12
    out = bytearray()
    remaining = dsize
    while True:
        flags = data[src]
        src += 1
        bits = 8
        while bits > 0 and flags != 0:
            if flags & 1 == 0:
                out.append(data[src])
                src += 1
                remaining -= 1
            else:
                b1, b2 = data[src], data[src + 1]
                kind = b1 & 0xF
                hi = b1 >> 4
                if kind == 2:                       # raw block of n+18 bytes
                    n = b2 * 16 + hi + 18
                    out += data[src + 2:src + 2 + n]
                    src += 2 + n
                    remaining -= n
                elif kind == 1:                     # fill: (hi+3) copies of b2
                    n = hi + 3
                    out += bytes([b2]) * n
                    src += 2
                    remaining -= n
                else:
                    dist = b2 * 16 + hi
                    if kind == 0:                   # long back-reference, length b3+16
                        n = data[src + 2] + 16
                        src += 3
                    else:                           # short back-reference, length 3..15
                        n = kind
                        src += 2
                    remaining -= n
                    pos = len(out) - dist
                    if dist >= n:
                        out += out[pos:pos + n]
                    else:                           # overlapping copy, byte by byte
                        for i in range(n):
                            out.append(out[pos + i])
            flags >>= 1
            bits -= 1
        # remaining flag bits are literals
        if remaining <= bits:
            out += data[src:src + remaining]
            return bytes(out)
        remaining -= bits
        out += data[src:src + bits]
        src += bits


def dec_runlen(data):
    """PS_DecRunlen. Signed control byte c: c < 0 -> repeat next byte (2 - c) times; else copy c + 1 literals."""
    _, _, dsize = header(data)
    src = 12
    out = bytearray()
    while len(out) < dsize:
        c = data[src]
        if c >= 0x80:
            n = (2 - (c - 256)) & 0xFF
            out += bytes([data[src + 1]]) * n
            src += 2
        else:
            n = c + 1
            out += data[src + 1:src + 1 + n]
            src += 1 + n
    return bytes(out)


def dec_zero(data):
    """PS_DecZero. Repeated pairs [zero_count][literal_count] followed by literal_count bytes."""
    _, _, dsize = header(data)
    src = 12
    out = bytearray()
    remaining = dsize
    while True:
        z, lit = data[src], data[src + 1]
        if z:
            out += bytes(z)
            remaining -= z
            if remaining < 1:
                return bytes(out)
        src += 2
        if lit:
            out += data[src:src + lit]
            src += lit
            remaining -= lit
            if remaining < 1:
                return bytes(out)


DECODERS = {MAGIC_CMP0: dec_zero, MAGIC_RLN0: dec_runlen, MAGIC_SD0: dec_slide}


def decompress(data):
    """Returns (decoded_bytes, magic or None). Unknown magic -> data returned unchanged."""
    magic = data[:4]
    fn = DECODERS.get(magic)
    if fn is None:
        return data, None
    out = fn(data)
    _, _, dsize = header(data)
    if len(out) != dsize:
        raise ValueError(f"{magic!r}: decoded {len(out)} bytes, header says {dsize}")
    return out, magic


if __name__ == '__main__':
    raw = open(sys.argv[1], 'rb').read()
    dec, m = decompress(raw)
    open(sys.argv[2], 'wb').write(dec)
    print(f"{m}: {len(raw)} -> {len(dec)} bytes")
