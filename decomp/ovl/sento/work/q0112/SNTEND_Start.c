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
extern void func_00583F10(Task *task);
extern s32 func_00585220(s32 value);
/* code */
/* Starts the battle result task: snapshots party levels/exp and the result data. */
void SNTEND_Start(u16 *data)
{
    Task *task;
    SntResultWork *work;
    s32 i;
    s32 digits;

    task = SYS_RgstTask(func_00583F10, 0xC8, 0xFE);
    work = (SntResultWork *)task->state;
    D_00602868 = task;
    work->step = 0;
    work->unk1 = WINCMN_GetZeneiNum();
    work->unk2 = WINCMN_GetKoeiNum();
    for (i = 0; i < 6; i++) {
        work->mark[i].levelUp = 0;
        work->member[i].unk0 = 0xFF;
        work->member[i].level = 0xFF;
        work->member[i].state = 0;
        work->member[i].expNext = 0;
        work->member[i].levelUp = 0;
    }
    for (i = 0; i < work->unk1 + work->unk2; i++) {
        work->member[i].unk0 = work->member[i].level =
            GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE;
        if (work->member[i].unk0 != 50) {
            work->member[i].expNext =
                glb_nextLvlExp[GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unkE + 1] -
                GLB_DATA->unk1880[GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0].unk10;
        } else {
            work->member[i].expNext = 0;
        }
        if (Naibu_MsJyotaiChk(i, 6) != 0) {
            work->member[i].state = 1;
        }
    }
    work->totalMoney = GLB_DATA->unk0;
    work->unkC = data[6];
    work->money = data[6];
    work->unk8 = data[7];
    work->exp = data[7];
    work->items[0] = data[0];
    work->items[1] = data[2];
    work->items[2] = data[4];
    work->itemKind[0] = data[1];
    work->itemKind[1] = data[3];
    work->itemKind[2] = data[5];
    work->camera = 3;
    digits = func_00585220(work->money);
    work->moneyCount = digits;
    work->moneyFrames = digits;
    work->moneyRem = (u32)work->money % digits;
    work->moneyQuot = (u32)work->money / digits;
    work->moneyAcc = 0;
    work->expRecalc = 1;
}
