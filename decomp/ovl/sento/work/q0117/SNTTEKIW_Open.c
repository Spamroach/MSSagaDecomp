#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SnttekiwEntry { s16 charge; u16 unk2; s32 unk4; } SnttekiwEntry;
typedef struct SnttekiwWork { u8 state; u8 pad1[3]; s32 suspend; s8 tekiNum; s8 slide; s8 anim; s8 fade; SnttekiwEntry teki[5]; s32 camera; u32 lastVsync; } SnttekiwWork;
extern u8 tekiHenkanIdx[];
extern void func_00586B10(Task *task);
extern u8 D_005C8CA0[];
extern u8 D_005C8B98[];
extern u8 D_005C8BB8[];
extern u8 D_005C8C50[];
/* code */
/* Opens the enemy status window (or reopens it if it is already there) and reads every enemy's charge and stats. */
void SNTTEKIW_Open(void)
{
    SnttekiwWork *work;
    WinDrawInitParam param;
    GlbRec12F60 *data[3];
    SnttekiwEntry *entry;
    s32 i;

    if (D_00602870 != NULL) {
        work = (SnttekiwWork *)D_00602870->state;
        work->state = 0;
        return;
    }
    D_00602870 = SYS_RgstTask(func_00586B10, 0x3C, 0xFE);
    work = (SnttekiwWork *)D_00602870->state;
    work->state = 0;
    work->tekiNum = WINCMN_GetTekiNum();
    work->slide = 4;
    work->camera = 3;
    work->fade = 0;
    work->anim = 0;
    work->suspend = 0;
    for (i = work->tekiNum - 1; i >= 0; i--) {
        entry = &work->teki[i];
        entry->charge = SentoNaibu_GetNowCharge(tekiHenkanIdx[i]);
        RpgNaibu_GetTekiData(tekiHenkanIdx[i], (void **)data);
        entry->unk2 = data[0]->unkA;
        entry->unk4 = data[0]->unkC;
    }
    param.unk0 = work->camera;
    param.unk4 = 0x40D;
    param.unk8 = 0xBF;
    param.unkC = 0x66;
    param.unk10 = 10;
    param.unk14 = D_005C8CA0;
    param.unk18 = (s32)D_005C8B98;
    param.unk1C = NULL;
    param.unk20 = (s32)D_005C8BB8;
    param.unk24 = (s32)D_005C8C50;
    param.unk28 = 0;
    WIN_DrawInit(&param);
    work->lastVsync = SYS_GetVsyncCnt();
}
