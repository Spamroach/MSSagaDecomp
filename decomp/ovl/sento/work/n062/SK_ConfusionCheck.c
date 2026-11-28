#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoComd { u8 unk0; u8 unk1[0xC]; u8 unkD; u16 unkE; u16 unk10; } SentoComd;
extern SentoComd D_005EC4E0[12];
extern u8 D_005EC4D0[11];
extern void func_005645E0(SentoComd *cmd);
/* code */
/* Saves a copy of the turn's commands, then lets every acting unit's command be rewritten by confusion. */
void SK_ConfusionCheck(SentoComd *cmd)
{
    SentoComd *dst;
    s32 i;
    s32 j;

    dst = D_005EC4E0;
    for (i = 0; i < 12; i++) {
        dst->unk0 = cmd[i].unk0;
        for (j = 0; j < 0xC; j++) {
            dst->unk1[j] = cmd[i].unk1[j];
        }
        dst->unkD = cmd[i].unkD;
        dst->unkE = cmd[i].unkE;
        dst->unk10 = cmd[i].unk10;
        dst++;
    }
    for (i = 0; i < 11; i++) {
        D_005EC4D0[i] = 0;
        if (cmd[i].unk0 != 0xFF) {
            func_005645E0(&cmd[i]);
        }
    }
}
