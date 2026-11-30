#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntResultMember {
    u8 unk0;
    u8 level;
    u8 levelUp;
    u8 pad3;
    s32 state;
    s32 expNext;
} SntResultMember;

typedef struct SntResultMark {
    u8 levelUp;
    u8 pad1[2];
} SntResultMark;

typedef struct SntResultWork {
    u8 step;
    s8 unk1;
    s8 unk2;
    u8 pad3;
    s32 exp;
    s32 unk8;
    s32 unkC;
    u16 items[3];
    u8 pad16[2];
    s32 money;
    u8 pad1C[8];
    SntResultMember member[6];
    s32 totalMoney;
    s8 itemKind[3];
    SntResultMark mark[6];
    u8 pad85[3];
    s32 camera;
    s32 expFrames;
    s32 expRem;
    s32 expQuot;
    s32 expAcc;
    s32 expCount;
    s32 moneyFrames;
    s32 moneyRem;
    s32 moneyQuot;
    s32 moneyAcc;
    s32 moneyCount;
    s32 skillMsgCount;
    s32 skillCount;
    s32 skillMember;
    s32 skillMsgNo;
    s32 expRecalc;
} SntResultWork;
extern u8 D_005C8A20[];
extern u8 D_005C8380[];
extern u8 D_005C83E0[];
extern u8 D_005C84B8[];
extern u8 D_005C8770[];
/* code */
/* Creates the battle result window and sets up the party member panels. */
void func_00583C38(void)
{
    WinDrawParam param;
    WinDrawInitParam init;
    SntResultWork *work;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 j;
    u8 chara;

    work = (SntResultWork *)D_00602868->state;
    init.unk0 = work->camera;
    init.unk4 = 0x3AD;
    init.unk8 = 0x200;
    init.unkC = 0x1C0;
    init.unk10 = 0x4E;
    init.unk14 = D_005C8A20;
    init.unk18 = (s32)D_005C8380;
    init.unk1C = D_005C83E0;
    init.unk20 = (s32)D_005C84B8;
    init.unk24 = (s32)D_005C8770;
    init.unk28 = 0;
    WIN_DrawInit(&init);
    param.unk0 = 0x3AD;
    param.unk4 = 0x4E;
    param.unk8 = 0;
    param.unkC = 0;
    param.unk10 = 0x200;
    param.unk14 = 0x1C0;
    param.unk18 = 0xFF;
    param.unk1C = 0xFF;
    param.unk20 = 0x80;
    param.unk24 = D_005C83E0;
    param.unk28 = (s32)D_005C84B8;
    param.unk2C = (s32)D_005C8770;
    param.unk30 = 0;
    param.unk34 = (s32)D_005C8380;
    param.unk38 = D_005C8A20;
    WIN_Draw(&param);
    for (i = 0; i < 6; i++) {
        if (work->member[i].state == 1) {
            prim = B3D_Get2DDrawPrim(i * 9 + 0x3C8);
            prim->unk8 &= 0xFFFE;
            prim = B3D_Get2DDrawPrim(i * 9 + 0x3C5);
            chara = GLB_DATA->unkB89[i];
            if (chara != 0xFF) {
                prim->unk28 = win_texHList[chara + 6];
            } else {
                prim->unk28 = -1;
            }
        } else {
            B3D_Get2DDrawPrim(i * 9 + 0x3C5)->unk28 = win_texHList[GLB_DATA->unkB89[i]];
        }
        for (j = 0; j < 5; j++) {
            prim = B3D_Get2DDrawPrim(i * 9 + (j + 0x3C9));
            prim->unk8 &= 0xFFFE;
        }
        for (j = 0; j < 2; j++) {
            prim = B3D_Get2DDrawPrim(i * 9 + (j + 0x3C6));
            prim->unk8 &= 0xFFFE;
        }
    }
    for (i = work->unk1 + work->unk2; i < 6; i++) {
        prim = B3D_Get2DDrawPrim(i * 9 + 0x3C5);
        prim->unk8 &= 0xFFFE;
        prim = B3D_Get2DDrawPrim(i * 9 + 0x3C8);
        prim->unk8 &= 0xFFFE;
    }
}
