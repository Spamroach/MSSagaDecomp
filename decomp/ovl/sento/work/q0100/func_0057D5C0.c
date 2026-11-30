#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct KoeiSelWinWork { u8 state; u8 unk1; s8 unk2; s8 slide; s8 fade; s8 blink; u8 members[6]; s32 suspend; s32 unk10; s32 camera; u32 lastVsync; } KoeiSelWinWork;
extern u16 D_003C98A0;
extern u16 D_003C98C0;
extern s32 func_0057E170(KoeiSelWinWork *work);
extern void func_0057D910(KoeiSelWinWork *work);
/* code */
/* Escort (koei) select window task: moves the cursor, takes decide/cancel, runs the fade and suspend slide, then draws or deletes the window. */
void func_0057D5C0(Task *task)
{
    KoeiSelWinWork *work = (KoeiSelWinWork *)D_00601B64->state;
    s32 i;
    s32 prim;
    s32 frames;
    u32 rest;

    switch (work->state) {
    case 0:
        work->lastVsync = SYS_GetVsyncCnt();
        work->state = 1;
        break;
    case 1:
        if (D_003C98A0 & 0x1000) {
            if ((work->unk2 != 0 || (D_003C98C0 & 0x1000)) && work->unk1 >= 2) {
                work->unk2 = (work->unk2 + work->unk1 - 1) % work->unk1;
                SNDDRV_StartSound(0xFC);
            }
        } else if (D_003C98A0 & 0x4000) {
            if ((work->unk2 != work->unk1 - 1 || (D_003C98C0 & 0x4000)) && work->unk1 >= 2) {
                work->unk2 = (work->unk2 + 1) % work->unk1;
                SNDDRV_StartSound(0xFC);
            }
        }
        if (D_003C98C0 & 0x20) {
            work->unk10 = 2;
            work->state = 2;
            SNDDRV_StartSound(0xFE);
        } else if (D_003C98C0 & 0x40) {
            if (Naibu_MsJyotaiChk(work->unk2 + 3, 6) != 1) {
                work->unk10 = 1;
                work->state = 2;
                SNDDRV_StartSound(0xFD);
            } else {
                SNDDRV_StartSound(0xFF);
            }
        }
        break;
    case 2:
        /* waiting for the caller to read the result */
        break;
    }
    frames = func_0057E170(work);
    for (i = 0; i < frames; i++) {
        if (work->suspend == 1) {
            if (work->slide > 0) {
                work->slide--;
            }
            work->blink = 0x20;
        } else {
            if (work->slide < 4) {
                work->slide++;
            }
            work->blink = (work->blink + 1) % 64;
        }
        if (work->state < 3) {
            if (work->fade < 8) {
                work->fade++;
            }
        } else if (work->state == 3) {
            if (work->fade > 0) {
                work->fade--;
            }
            if (work->fade == 0) {
                work->state = 4;
            }
        }
        if (work->state == 4) {
            break;
        }
    }
    /* Both arms are the same in the original (a wrap-around macro); the compare survives as dead code. */
    rest = SYS_GetVsyncCnt() < work->lastVsync
        ? (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal()
        : (SYS_GetVsyncCnt() - work->lastVsync) % SYS_GetVsyncVal();
    if (rest == 0) {
        work->lastVsync = SYS_GetVsyncCnt();
    } else {
        work->lastVsync = SYS_GetVsyncCnt() - rest;
    }
    if (work->state == 4) {
        for (prim = 0x2D1; prim < 0x2EA; prim++) {
            B3D_UnLink2DDrawPrim(prim);
        }
        SYS_DelTask(task);
        D_00601B64 = NULL;
    } else {
        func_0057D910(work);
    }
}
