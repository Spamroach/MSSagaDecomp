#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
void func_00691F48(void)
{
    WinDrawInitParam param;

    param.unk0 = ((MSWinWork *)D_006C43F0->state)->scene;
    param.unk4 = 0x5A4;
    param.unk8 = 0x200;
    param.unkC = 0x1C0;
    param.unk10 = 5;
    param.unk14 = D_006A8000;
    param.unk18 = 0;
    param.unk1C = D_006A7FA0;
    param.unk20 = 0;
    param.unk24 = 0;
    param.unk28 = 0;
    WIN_DrawInit(&param);
}
