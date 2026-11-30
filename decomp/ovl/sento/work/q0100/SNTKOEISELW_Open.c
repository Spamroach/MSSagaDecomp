#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiSelWinWork { u8 state; u8 unk1; s8 unk2; s8 slide; s8 fade; s8 blink; u8 members[6]; s32 suspend; s32 unk10; s32 camera; u32 lastVsync; } KoeiSelWinWork;
extern void func_0057D5C0(Task *task);
extern u8 D_005C76B8[];
extern u8 D_005C74D0[];
extern u8 D_005C74E8[];
extern u8 D_005C7678[];
extern u8 D_005C7698[];
/* code */
/* Opens the escort (koei) select window: creates its task and frame and lists the escort units' records; reopens it if it already exists. */
void SNTKOEISELW_Open(void)
{
    KoeiSelWinWork *work;
    WinDrawInitParam param;
    s32 i;
    u8 no;

    if (D_00601B64 != NULL) {
        work = (KoeiSelWinWork *)D_00601B64->state;
        work->state = 1;
        work->unk10 = -1;
        return;
    }
    D_00601B64 = SYS_RgstTask(func_0057D5C0, sizeof(KoeiSelWinWork), 0xFD);
    work = (KoeiSelWinWork *)D_00601B64->state;
    work->state = 0;
    work->unk1 = WINCMN_GetKoeiNum();
    work->unk10 = -1;
    work->unk2 = 0;
    work->slide = 4;
    work->suspend = 0;
    work->fade = 0;
    work->blink = 0;
    work->camera = 3;
    param.unk0 = 3;
    param.unk4 = 0x2D1;
    param.unk8 = 0x1F0;
    param.unkC = work->unk1 * 42 + 18;
    param.unk10 = 0x19;
    param.unk14 = D_005C76B8;
    param.unk18 = (s32)D_005C74D0;
    param.unk1C = D_005C74E8;
    param.unk20 = (s32)D_005C7678;
    param.unk24 = (s32)D_005C7698;
    param.unk28 = 0;
    WIN_DrawInit(&param);
    for (i = 0; i < work->unk1; i++) {
        no = GLB_DATA->unkB89[i + 3];
        if (no == 0xFF) {
            break;
        }
        work->members[i] = GLB_DATA->unkB90[no].unk0;
    }
}
