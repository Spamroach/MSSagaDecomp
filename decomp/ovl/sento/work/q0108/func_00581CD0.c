#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3; s32 unk4; s32 unk8; s8 unkC; s8 unkD; s8 unkE; u8 padF; s32 count; s32 total; s32 unk18; s32 top; s32 unk20; s32 cursor; s16 unk28; s16 unk2A; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern s32 func_00581E48(SellistWork *work);
/* code */
/* Advances the selection list's fade, cursor pulse and open/close animation by the frames that passed. */
void func_00581CD0(SellistWork *work)
{
    s32 frames = func_00581E48(work);
    s32 i;
    u32 rest;

    for (i = 0; i < frames; i++) {
        if (work->unk4 == 1) {
            if (work->unkE > 0) {
                work->unkE--;
            }
            work->unkC = 32;
        } else {
            if (work->unkE < 4) {
                work->unkE++;
            }
            work->unkC = (work->unkC + 1) % 64;
        }
        if (work->state < 3) {
            if (work->unkD < 8) {
                work->unkD++;
            }
        } else if (work->state == 3) {
            if (work->unkD > 0) {
                work->unkD--;
            }
            if (work->unkD == 0) {
                work->state = 4;
            }
        }
        if (work->state == 4) {
            break;
        }
    }
    if ((u32)SYS_GetVsyncCnt() < (u32)work->startVsync) {
        rest = (u32)(SYS_GetVsyncCnt() - work->startVsync) % SYS_GetVsyncVal();
    } else {
        rest = (u32)(SYS_GetVsyncCnt() - work->startVsync) % SYS_GetVsyncVal();
    }
    if (rest == 0) {
        work->startVsync = SYS_GetVsyncCnt();
    } else {
        work->startVsync = SYS_GetVsyncCnt() - rest;
    }
}
