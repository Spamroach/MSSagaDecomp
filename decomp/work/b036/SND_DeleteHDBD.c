#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SndBankInfo {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
} SndBankInfo;
extern SndBankInfo D_00442D80[];
extern u8 D_00442DC8[];
/* code */
/* Requests deletion of a loaded sound bank slot (state 5). */
s32 SND_DeleteHDBD(u32 slot)
{
    if (slot >= 2) {
        return -2;
    }
    if (D_00442D80[slot].unk0 == 0) {
        return -1;
    }
    D_00442DC8[slot] = 5;
    return 0;
}
