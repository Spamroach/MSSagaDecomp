#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndBankInfo {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} SndBankInfo;
typedef struct SndHdBdSlot {
    s8 hdReadId;
    s8 bdReadId;
    u16 hdFile;
    u16 bdFile;
} SndHdBdSlot;
extern SndBankInfo D_00442D80[];
extern SndHdBdSlot D_00442DC0[];
extern u8 D_00442DC8[];
/* code */
/* Once a bank slot's deletion is done (state 6), clears the slot and frees it; returns 1 when freed. */
s32 SND_DeleteEndChk(u32 slot)
{
    if (slot >= 2) {
        return -1;
    }
    if (D_00442DC8[slot] == 6) {
        D_00442D80[slot].unk0 = 0;
        D_00442DC0[slot].hdReadId = -1;
        D_00442D80[slot].unk4 = 0;
        D_00442DC0[slot].bdReadId = -1;
        D_00442DC0[slot].hdFile = 0xFFFF;
        D_00442D80[slot].unkC = 0;
        D_00442DC0[slot].bdFile = 0xFFFF;
        D_00442DC8[slot] = 0;
        D_00442D80[slot].unk8 = 0;
        return 1;
    }
    return 0;
}
