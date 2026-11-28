#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct MSInfoWinWork { u8 state; u8 fade; u8 unk2; u8 mode; s16 val[7]; u8 pad12[2]; s32 chara; s32 x; s32 y; s32 prim; s32 camera; s32 unk28; } MSInfoWinWork;
extern Task *D_006C43E8;
/* code */
/* Sets the seven values the mobile suit info window displays. */
void SUBGAMEN_MSInfoWinSetDispVal(s32 val0, s32 val1, s32 val2, s32 val3, s32 val4, s32 val5, s32 val6)
{
    MSInfoWinWork *work;

    work = (MSInfoWinWork *)D_006C43E8->state;
    work->val[0] = val0;
    work->val[1] = val1;
    work->val[2] = val2;
    work->val[3] = val3;
    work->val[4] = val4;
    work->val[5] = val5;
    work->val[6] = val6;
}
