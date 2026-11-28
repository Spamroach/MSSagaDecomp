#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SelectCharaWinWork { u8 state; u8 unk1; u8 unk2; u8 unk3; u8 unk4; s8 zeneiNum; s8 koeiNum; s8 cursor; u8 mode; u8 charaNo; u8 target; s8 disabled[6]; u8 pad11[7]; s32 unk18; s32 unk1C; u16 itemNo; u8 pad22[2]; s32 result; s32 camera; } SelectCharaWinWork;
extern Task *D_006C5120;
typedef struct WinDrawInitParam { s32 unk0; s32 unk4; s32 unk8; s32 unkC; s32 unk10; u8 *unk14; s32 unk18; u8 *unk1C; s32 unk20; s32 unk24; s32 unk28; } WinDrawInitParam;
extern void WIN_DrawInit(WinDrawInitParam *param);
typedef struct WinNoUvwh { s16 tex; u16 u; u16 v; u16 w; u16 h; } WinNoUvwh;
extern void WINCMN_SetUVWH_NO(WinNoUvwh *table, s32 prim, s32 value, s32 digits);
extern WinNoUvwh D_006A8748[];
extern u8 D_006A8888[];
extern u8 D_006A8798[];
extern u8 D_006A8808[];
extern u8 D_006A8868[];
/* code */
/* Creates the draw prims of the character select window's numbered rows. */
void func_00694E00(s32 rows)
{
    WinDrawInitParam init;
    s32 prim;
    s32 i;

    init.unk0 = ((SelectCharaWinWork *)D_006C5120->state)->camera;
    init.unk8 = 0x150;
    init.unkC = 0x28;
    init.unk10 = 0xB;
    init.unk14 = D_006A8888;
    init.unk18 = (s32)D_006A8748;
    init.unk1C = D_006A8798;
    init.unk20 = (s32)D_006A8808;
    init.unk24 = (s32)D_006A8868;
    init.unk28 = 0;
    prim = 0x540;
    for (i = 0; i < rows; i++) {
        init.unk4 = prim;
        WIN_DrawInit(&init);
        WINCMN_SetUVWH_NO(D_006A8748, prim + 7, i + 1, 1);
        prim += 0xB;
    }
}
