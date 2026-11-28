"""Which program the tools work on: the main executable (default) or one overlay module.

Select an overlay with `--module NAME` on any tool's command line or with the environment variable
MSSAGA_MODULE (title, staff, emov, sub, sento, bmap, fmap, tmap). Paths are relative to decomp/.

                     main executable                 overlay NAME
  original image     ../disc_extracted/SLUS_212.70   ../extracted/overlays/NAME@<base>.bin (relocated at <base>)
  source unit        src/game.c                      ovl/NAME/src/NAME.c
  shared header      include/game_decls.h            ovl/NAME/include/NAME_decls.h (includes game_decls.h)
  splat asm          asm/nonmatchings/game           ovl/NAME/asm/nonmatchings/NAME
  symbols            config/                         ovl/NAME/config/ first, then config/
  staging files      work/                           ovl/NAME/work/
"""
import glob
import os
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

if '--module' in sys.argv:
    _i = sys.argv.index('--module')
    os.environ['MSSAGA_MODULE'] = sys.argv[_i + 1]
    del sys.argv[_i:_i + 2]

NAME = os.environ.get('MSSAGA_MODULE') or None
if NAME in ('main', 'game'):
    NAME = None
TRY = os.environ.get('MSSAGA_TRY')          # see tools/trymerge.py

if NAME is None:
    DIR = '.'
    UNIT_NAME = 'game'
    IMAGE = os.path.join(ROOT, '..', 'disc_extracted', 'SLUS_212.70')
    IMAGE_BASE = 0x00100000 - 0x1000        # address of file offset 0
    TEXT = (0x00100000, 0x0012EEB8)
    DECLS_NAME = 'game_decls.h'
    SRC = 'src/game.c'
    DECLS = 'include/game_decls.h'
    ASM = 'asm/nonmatchings/game'
    CONFIG = ['config']
    WORK = 'work'
    INCLUDES = ['include']
else:
    DIR = f'ovl/{NAME}'
    UNIT_NAME = NAME
    _bins = sorted(glob.glob(os.path.join(ROOT, '..', 'extracted', 'overlays', NAME + '@*.bin')))
    if not _bins:
        raise SystemExit(f'unknown module {NAME}: no ../extracted/overlays/{NAME}@*.bin')
    IMAGE = _bins[0]
    IMAGE_BASE = int(os.path.basename(IMAGE).split('@')[1][:8], 16)
    _t = os.path.join(ROOT, DIR, 'config', 'text_range.txt')     # "0xSTART 0xEND" of the module's code
    TEXT = tuple(int(x, 16) for x in open(_t).read().split()) if os.path.exists(_t) else (0, 0)
    DECLS_NAME = f'{NAME}_decls.h'
    SRC = f'{DIR}/src/{NAME}.c'
    DECLS = f'{DIR}/include/{DECLS_NAME}'
    ASM = f'{DIR}/asm/nonmatchings/{NAME}'
    CONFIG = [f'{DIR}/config', 'config']
    WORK = f'{DIR}/work'
    INCLUDES = [f'{DIR}/include', 'include']

if TRY:
    SRC = TRY.replace(os.sep, '/') + '/' + os.path.basename(SRC)
    DECLS = TRY.replace(os.sep, '/') + '/' + DECLS_NAME

INCLUDE_ASM_FMT = 'INCLUDE_ASM("' + ASM + '", %s);'
MAIN_DECLS = 'include/game_decls.h'         # read-only for overlays: its names cannot be redeclared there


def read_image(va, n):
    global _data
    try:
        _data
    except NameError:
        _data = open(IMAGE, 'rb').read()
    off = va - IMAGE_BASE
    if off < 0:
        return b''
    return _data[off:off + n]
