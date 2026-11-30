#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; s8 unk5; s8 unk6; s8 unk7; s8 unk8; s8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; u32 unk40; } SntCmdWork;
/* code */
/* Advances the battle command menu animation counters (slide, blink, page scroll, open/close). */
void func_00582D40(SntCmdWork *work)
{
    if (work->suspend == 0) {
        if (work->unk7 < 4) {
            work->unk7++;
        }
        work->unk8 = (work->unk8 + 1) % 64;
    } else {
        if (work->unk7 > 0) {
            work->unk7--;
        }
        work->unk8 = 0x20;
    }
    if (work->unk9 > 0) {
        work->unk5 = (work->unk5 + 1) % 14;
    } else if (work->unk9 < 0) {
        work->unk5 = (work->unk5 + 13) % 14;
    }
    if (work->unk5 == 0 || work->unk5 == 7) {
        work->unk9 = 0;
    }
    if (work->state < 3) {
        if (work->unk6 < 8) {
            work->unk6++;
        }
    } else if (work->state == 3) {
        if (--work->unk6 == 0) {
            work->state = 4;
        }
    }
}
