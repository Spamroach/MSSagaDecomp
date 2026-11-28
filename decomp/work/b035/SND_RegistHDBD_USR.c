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
/* Registers user HD/BD data in the first free user bank slot (state 2 = load requested); returns the slot or -1. */
s32 SND_RegistHDBD_USR(s32 hd, s32 bd)
{
    s32 i;

    for (i = 0; i < 1; i++) {
        if (D_00442DC8[i] == 0) {
            D_00442D80[i].unk0 = hd;
            D_00442D80[i].unk4 = bd;
            D_00442DC8[i] = 2;
            return i;
        }
    }
    return -1;
}
