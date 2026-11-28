"""Measure frame-to-frame image shift in a burst of PNG frames (from MSSAGA_FRAMES_BURST).

For each consecutive pair, finds the (dx, dy) in [-R, R] that minimises the mean absolute difference
of the grayscale images, and reports it with the residual. A static scene should give (0, 0);
interlace half-line jitter shows up as dy alternating between 0 and +/-1.

Usage: py -P -E tools/frame_shift.py <dir> [radius=3]
"""
import os
import re
import struct
import sys
import zlib


def read_png_gray(path):
    d = open(path, 'rb').read()
    assert d[:8] == b'\x89PNG\r\n\x1a\n'
    i, idat, w, h, ctype, depth = 8, b'', 0, 0, 0, 0
    while i < len(d):
        ln = struct.unpack('>I', d[i:i + 4])[0]
        t = d[i + 4:i + 8]
        c = d[i + 8:i + 8 + ln]
        if t == b'IHDR':
            w, h, depth, ctype = struct.unpack('>IIBB', c[:10])
        elif t == b'IDAT':
            idat += c
        i += 12 + ln
    bpp = {6: 4, 2: 3, 0: 1, 4: 2}[ctype]
    raw = zlib.decompress(idat)
    stride = w * bpp
    out = bytearray(h * stride)
    prev = bytearray(stride)
    p = 0
    for y in range(h):
        f = raw[p]
        line = bytearray(raw[p + 1:p + 1 + stride])
        p += 1 + stride
        for x in range(stride):
            a = line[x - bpp] if x >= bpp else 0
            b = prev[x]
            cc = prev[x - bpp] if x >= bpp else 0
            if f == 1:
                line[x] = (line[x] + a) & 0xFF
            elif f == 2:
                line[x] = (line[x] + b) & 0xFF
            elif f == 3:
                line[x] = (line[x] + ((a + b) >> 1)) & 0xFF
            elif f == 4:
                pa, pb, pc = abs(b - cc), abs(a - cc), abs(a + b - 2 * cc)
                pr = a if pa <= pb and pa <= pc else (b if pb <= pc else cc)
                line[x] = (line[x] + pr) & 0xFF
        out[y * stride:(y + 1) * stride] = line
        prev = line
    gray = [[(out[y * stride + x * bpp] + out[y * stride + x * bpp + 1] + out[y * stride + x * bpp + 2]) // 3
             for x in range(0, w)] for y in range(h)]
    return gray, w, h


def best_shift(a, b, w, h, r):
    best = None
    # smallest shifts first so ties (e.g. identical frames) resolve to (0, 0)
    for dx, dy in sorted(((dx, dy) for dy in range(-r, r + 1) for dx in range(-r, r + 1)),
                         key=lambda t: (abs(t[0]) + abs(t[1]), t)):
        if True:
            s = n = 0
            for y in range(r + 8, h - r - 8, 4):
                ra, rb = a[y], b[y + dy]
                for x in range(r + 8, w - r - 8, 4):
                    s += abs(ra[x] - rb[x + dx])
                    n += 1
            m = s / n
            if best is None or m < best[0] - 1e-9:
                best = (m, dx, dy)
    return best


def main(d, r=3):
    files = sorted((f for f in os.listdir(d) if f.startswith('burst_')),
                   key=lambda f: int(re.match(r'burst_(\d+)', f).group(1)))
    frames = [(f, *read_png_gray(os.path.join(d, f))) for f in files]
    for (fa, a, w, h), (fb, b, _, _) in zip(frames, frames[1:]):
        m, dx, dy = best_shift(a, b, w, h, r)
        print(f'{fa:>20} -> {fb:<20} best shift dx={dx:+d} dy={dy:+d} residual={m:.2f}')


if __name__ == '__main__':
    main(sys.argv[1], int(sys.argv[2]) if len(sys.argv) > 2 else 3)
