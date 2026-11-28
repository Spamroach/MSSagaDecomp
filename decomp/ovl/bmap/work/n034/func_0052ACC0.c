#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Steps over one command of a map event stream (0x14, 0xC, 4 or 8 bytes); returns the next command. */
u16 *func_0052ACC0(u16 *cmd)
{
    switch (*cmd) {
    case 0x40:
    case 0x50:
    case 0x53:
    case 0x56:
    case 0x60:
        cmd += 10;
        break;
    case 0x10:
    case 0x64:
        cmd += 6;
        break;
    case 0x0:
    case 0x20:
    case 0x30:
    case 0x70:
    case 0xE0:
    case 0xE1:
    case 0xE2:
    case 0xE3:
    case 0xE6:
    case 0xF0:
    case 0xF1:
    case 0xF2:
    case 0xF3:
    case 0xF4:
    case 0xF5:
        cmd += 2;
        break;
    case 0x41:
    case 0x42:
    case 0x51:
    case 0x52:
    case 0x54:
    case 0x55:
    case 0x57:
    case 0x58:
    case 0x61:
    case 0xE4:
    case 0xE5:
        cmd += 4;
        break;
    }
    return cmd;
}
