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
    u8 padB4[0x10];
    s32 expRecalc;
} SntResultWork;

/* code */
/* Counts the battle money down by one step into the party's total, capped at 999999. */
void func_005846D0(SntResultWork *work)
{
    s32 step;

    if (work->money == 0) {
        return;
    }
    if (work->moneyCount > 0) {
        work->moneyAcc += work->moneyRem;
        if (work->moneyAcc >= work->moneyFrames) {
            work->moneyAcc -= work->moneyFrames;
            step = work->moneyQuot + 1;
        } else {
            step = work->moneyQuot;
        }
        work->moneyCount--;
    }
    work->money -= step;
    work->totalMoney += step;
    if (work->totalMoney > 999999) {
        work->totalMoney = 999999;
    }
}
