#include "common.h"
#include "game_decls.h"
/* decls */
extern void SWEF_BlurRemove(void);
extern void func_00102688(void *data);
extern void func_00102D78(void *data);
extern void func_00103B30(GridPuzzleWork *work, s32 index);
extern u8 D_00285B7C[];
/* code */
/* Matching note, case 5: the original stores color.b, color.a, color.r, color.g in that order. With four
 * plain stores sched1 issues `li 0xFF` in the same cycle as the `lbu` of gray, so the alpha store is ready
 * one cycle before the gray stores (load latency 2) and goes first (a,b,r,g) whatever the statement order.
 * The b and a stores are therefore written through a volatile-qualified lvalue: two volatile references
 * always conflict in this gcc's alias analysis, which keeps a after b; b still goes first because it ends
 * gray's life, and a precedes r and g because it ends the constant's. The generated instructions are the
 * same `sb`s. This is a scheduling aid, not something the original source is known to contain. */
/* Per-frame state machine of the grid puzzle: setup, slide animation, completion and exit. */
s32 func_00101BF0(GridPuzzleWork *work)
{
    B3d2DDrawPrim *prim;
    B3dRGBA color;
    s32 i;
    s32 idx;
    u8 gray;
    s16 fromX, toX, fromY, toY;
    s16 newX, newY;
    s16 fill;
    f32 t;

    work->moveY[0] = 0;
    work->moveX[0] = 0;
    switch (work->state) {
    case 0:
    case 6:
        work->active = 1;
        func_00103A20((GridPuzzleTrailWork *)work);
        func_00102688(work->unk38);
        func_00102D78(work->unk38);
        D_00285878 = 0;
        D_00285880 = 0;
        for (i = 0; i < D_003C9CA4; i++) {
            D_003CA6F8[i] = -1;
        }
        D_00285888 = 0;
        for (i = 1; i >= 0; i--) {
            work->unk6C[i] = 0;
        }
        for (i = 47; i >= 0; i--) {
            work->unk70[i] = 0;
        }
        for (i = 0; i < 2; i++) {
            work->posX[i] = D_003C9CA8[0][i * 2];
            work->posY[i] = D_003C9CA8[1][i * 2 + 1];
        }
        work->step = 0;
        work->blend = 1.0f;
        work->state++;
        break;
    case 1:
    case 7:
        func_001035E8();
        work->blend = work->blend - 1.0f;
        if (work->blend < 1e-5f) {
            work->blend = 0.0f;
        }
        for (i = 0; i < 2; i++) {
            t = work->blend;
            idx = work->step * 4 + i * 2;
            fromX = D_003C9CA8[0][idx];
            toX = D_003C9CA8[0][idx + 1];
            fromY = D_003C9CA8[1][idx];
            toY = D_003C9CA8[1][idx + 1];
            newX = fromX * t + toX * (1.0f - t);
            newY = fromY * t + toY * (1.0f - t);
            work->moveX[i] = newX - work->posX[i];
            work->moveY[i] = newY - work->posY[i];
            if ((work->moveX[i] < 0 ? -work->moveX[i] : work->moveX[i]) < 4) {
                work->moveX[i] = 0;
            }
            if ((work->moveY[i] < 0 ? -work->moveY[i] : work->moveY[i]) < 4) {
                work->moveY[i] = 0;
            }
            work->posX[i] += work->moveX[i];
            work->posY[i] += work->moveY[i];
        }
        for (i = 0; i < D_003C9CA4 && D_003CA6F8[i] >= 0; i++) {
            D_00285878 |= 1UL << D_003CA6F8[i];
        }
        if (work->step < D_003C9CA4) {
            B3D_Get2DDrawPrim(0x6C0)->unk2C = (work->step + 1) * 2;
        }
        if (work->blend == 0.0f) {
            work->blend = 1.0f;
            work->step++;
            if (work->step >= D_003C9CA4) {
                fill = -1;
                for (i = 1; i >= 0; i--) {
                    work->unk6C[i] = fill;
                }
                work->state++;
            }
        }
        break;
    case 2:
    case 8:
        func_001035E8();
        if (D_00285888 >= D_003C9CA4) {
            work->state++;
        }
        break;
    case 3:
    case 9:
        if (D_00285880 == (1UL << D_003C9CA4) - 1) {
            if (work->unk1F6 == 0) {
                prim = B3D_Get2DDrawPrim(0x6C9);
                gray = prim->color.r;
                color.r = gray;
                color.g = gray;
                color.b = gray;
                color.a = 0xFF;
                SWEF_SetupColWnd(0x6B4, 0x17, 0x200, 0x1C0, color, 0, 0, 2);
                func_0(work, 1);
                work->unk34 = 0;
                work->unk40 = 3;
            }
            ((void (*)(GridPuzzleWork *))func_00103B08)(work);
            for (i = 0; i < 2; i++) {
                func_00103FE0(work, i);
            }
            for (i = 0; i < D_003C9CA4; i++) {
                func_00104538(work, i);
                func_00104B50((MenuPanel *)work, i);
            }
            work->active = 0;
            work->state++;
        }
        break;
    case 4:
    case 10:
        if (work->unk1F6 == 0) {
            SWEF_BlurRemove();
            work->unk40 = 4;
        }
        work->state++;
        /* fall through */
    case 5:
    case 11:
        if (work->unk1F2 != 0) {
            if (work->unk1F6 == 0) {
                prim = B3D_Get2DDrawPrim(0x6B4);
                gray = prim->color.r;
                work->color.r = gray;
                work->color.g = gray;
                ((volatile B3dRGBA *)&work->color)->b = gray;
                ((volatile B3dRGBA *)&work->color)->a = 0xFF;
                SWEF_RemoveColWnd(0x6B4);
                work->unk38 = D_00285B7C;
                work->unk1F6 = 1;
                work->state = 6;
            } else {
                work->state = 0;
                work->unk3C = 1;
            }
        }
        break;
    }
    if (work->active != 0) {
        for (i = 0; i < 2; i++) {
            func_00103B30(work, i);
        }
        for (i = 0; i < D_003C9CA4; i++) {
            func_00104060(work, i);
            func_00104560(work, i);
        }
    }
    if (work->soundStarted == 0) {
        i = SNDDRV_GetStat(0x105);
        if (i == 1 || i == 2) {
            return 1;
        }
        if (work->sound >= 0) {
            SNDDRV_StartSound(work->sound);
        }
        work->soundStarted = 1;
    }
    return 1;
}
