#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern u16 glb_sobiJoken[][52];
/* code */
s32 SBMF_GlbQueryEqu_SobiJokenSPC(s32 flags, u16 partNo, u16 slotType, u16 itemNo, s32 mode)
{
#ifdef __mips__
    register s32 mask __asm__("t6") = flags;
#else
    s32 mask = flags;
#endif
    s32 result = -1;
    s32 i, row;
    u32 j;
    if (GLB_DATA->unk22FC[partNo].unk1F == 1) {
        switch (((GlbRecBFA8 *)0x01FE8FA8)[GLB_DATA->unk22FC[partNo].unk20].unkE) {
        case 0: result = 8; break;
        case 1: result = 10; break;
        case 2: result = 18; break;
        case 5: break;
        case 4: result = 16; break;
        case 3:
            if (slotType == 3 && mode == 0) result = 12;
            else if (slotType == 4 && mode == 1) result = 14;
            break;
        }
    } else if (GLB_DATA->unk22FC[partNo].unk1F == 2) {
        switch (((GlbRecF6A8 *)0x01FEC6A8)[GLB_DATA->unk22FC[partNo].unk20].unk0) {
        case 0: result = 22; break;
        case 1: break;
        case 2: if (mode == 0) result = 21; break;
        case 3: if (mode == 1) result = 21; break;
        case 4: if (mode == 0) result = 20; break;
        case 5: if (mode == 1) result = 20; break;
        default: result = 19; break;
        }
    }
    for (i = 0; i < 20; i++) {
        s32 bit = mask & (1 << i);
        row = -1;
        if (bit & 0x2) row = 0;
        else if (bit & 0x8) row = 1;
        else if (bit & 0x200) row = 4;
        else if (bit & 0x20) row = 2;
        else if (bit & 0x80) row = 3;
        else if (bit & 0x400) row = 5;
        else if (bit & 0x800) row = 6;
        else if (bit & 0x1000) row = 7;
        else if (bit & 0x2000) row = 8;
        else if (bit & 0x4000) row = 9;
        else if (bit & 0x8000) row = 10;
        else if (bit & 0x10000) row = 11;
        else if (bit & 0x20000) row = 12;
        if (row >= 0) {
            for (j = 0; j < 52; j++) {
                if (glb_sobiJoken[row][j] != 0xFFFF && glb_sobiJoken[row][j] == itemNo)
                    return result;
            }
        }
    }
    return -1;
}
