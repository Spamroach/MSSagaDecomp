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
    u8 step;
    u8 wait;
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
/* Animates the "level up" marks of the battle result window (text flash-in, then the blinking arrows). */
void func_00584CD8(SntResultWork *work)
{
    s16 textPrim[6] = { 0x3C9, 0x3D2, 0x3DB, 0x3E4, 0x3ED, 0x3F6 };
    s16 arrowPrim[6] = { 0x3C6, 0x3CF, 0x3D8, 0x3E1, 0x3EA, 0x3F3 };
    SntResultMark *mark;
    B3d2DDrawPrim *prim;
    s32 i;
    s32 j;
    s32 id;
    s32 alpha;

    for (i = 0; i < work->unk1 + work->unk2; i++) {
        mark = &work->mark[i];
        switch (mark->levelUp) {
        case 0:
            break;
        case 1:
            SNDDRV_StartSound(0x101);
            id = textPrim[i];
            for (j = 0; j < 5; j++) {
                prim = B3D_Get2DDrawPrim(id++);
                (&prim->color)[0].a = 0xFF;
                (&prim->color)[1].a = 0xFF;
                (&prim->color)[2].a = 0xFF;
                (&prim->color)[3].a = 0xFF;
                prim->unk8 &= ~1;
            }
            id = arrowPrim[i];
            for (j = 0; j < 2; j++) {
                prim = B3D_Get2DDrawPrim(id++);
                (&prim->color)[0].a = 0;
                (&prim->color)[1].a = 0;
                (&prim->color)[2].a = 0;
                (&prim->color)[3].a = 0;
                prim->unk8 |= 1;
            }
            mark->step = 0;
            mark->wait = 0;
            mark->levelUp = j;
            break;
        case 2:
            id = textPrim[i];
            for (j = 0; j < mark->step - 1; j++) {
                prim = B3D_Get2DDrawPrim(id + j);
                if (prim->color.a != 0) {
                    alpha = prim->color.a - 0x20;
                    if (alpha < 0) {
                        alpha = 0;
                    }
                    prim->color.a = alpha;
                }
                (&prim->color)[3].a = prim->color.a;
                (&prim->color)[2].a = prim->color.a;
                (&prim->color)[1].a = prim->color.a;
            }
            id = arrowPrim[i];
            prim = B3D_Get2DDrawPrim(id);
            if ((s8)(&prim->color)[1].a >= 0) {
                alpha = (&prim->color)[1].a + 0x20;
                if (alpha > 0x80) {
                    alpha = 0x80;
                }
                (&prim->color)[1].a = alpha;
                (&prim->color)[2].a = alpha;
            }
            prim = B3D_Get2DDrawPrim(id + 1);
            if ((s8)prim->color.a >= 0) {
                alpha = prim->color.a + 0x20;
                if (alpha > 0x80) {
                    alpha = 0x80;
                }
                prim->color.a = alpha;
                (&prim->color)[3].a = alpha;
            }
            if (mark->step < 5) {
                if (mark->wait == 0 || --mark->wait == 0) {
                    prim = B3D_Get2DDrawPrim(textPrim[i] + mark->step);
                    prim->unk8 |= 1;
                    mark->wait = 4;
                    mark->step++;
                }
            }
            break;
        }
    }
}
