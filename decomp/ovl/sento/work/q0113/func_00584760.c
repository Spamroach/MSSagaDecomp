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
/* Adds all remaining battle money to the party's total at once, capped at 999999. */
void func_00584760(SntResultWork *work)
{
    if (work->money != 0) {
        work->totalMoney += work->money;
        if (work->totalMoney > 999999) {
            work->totalMoney = 999999;
        }
        work->money = 0;
    }
}
