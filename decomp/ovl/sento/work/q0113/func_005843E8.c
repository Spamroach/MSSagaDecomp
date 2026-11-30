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

extern s32 func_00585220(s32 value);
/* code */
/* Counts the battle experience down by one step and hands it to the living party members, levelling them up. */
void func_005843E8(SntResultWork *work)
{
    SntResultMember *m;
    s32 i;
    s32 least;
    s32 frames;
    s32 step;
    s32 left;

    if (work->exp == 0) {
        return;
    }
    if (work->expRecalc != 0) {
        least = work->exp;
        for (i = 0; i < 6; i++) {
            m = &work->member[i];
            if (m->level != 50 && m->level != 0xFF && m->state != 1) {
                if (m->expNext < least) {
                    least = m->expNext;
                }
            }
        }
        frames = func_00585220(least);
        work->expFrames = work->expCount = frames;
        work->expRem = least % frames;
        work->expQuot = least / frames;
        work->expAcc = 0;
        work->expRecalc = 0;
    }
    if (work->expCount > 0) {
        work->expAcc += work->expRem;
        if (work->expAcc >= work->expFrames) {
            work->expAcc -= work->expFrames;
            step = work->expQuot + 1;
        } else {
            step = work->expQuot;
        }
        work->expCount--;
    }
    work->exp -= step;
    for (i = 0; i < 6; i++) {
        m = &work->member[i];
        if (m->level != 50 && m->level != 0xFF && m->state != 1) {
            left = m->expNext -= step;
            if (left <= 0) {
                m->level++;
                m->levelUp++;
                if (m->level == 50) {
                    m->expNext = 0;
                } else {
                    m->expNext = glb_nextLvlExp[m->level + 1] - glb_nextLvlExp[m->level] + left;
                }
                work->expRecalc = 1;
            }
        }
    }
}
