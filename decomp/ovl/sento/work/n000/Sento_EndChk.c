#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoMainWork { u8 state; u8 unk1; u8 unk2; u8 result; u8 unk4; u8 pad5[7]; u16 unkC[3]; u16 unk12[3]; s32 unk18; s32 unk1C; u8 pad20[4]; s16 unk24[5]; s16 unk2E[5]; s16 turn; u8 pad3A[4]; u8 unk3E; u8 pad3F; u8 unk40; u8 pad41[0x1F]; } SentoMainWork;
extern Task *D_005DD800;
/* code */
/* Returns the battle result once the main battle task has finished (1 win, 2 lose, 3 escape) and deletes the task; -1 while it runs. */
s8 Sento_EndChk(void)
{
    SentoMainWork *work = (SentoMainWork *)D_005DD800->state;
    s32 result;

    if (work->state == 0xFE) {
        if (work->result == 4) {
            result = 1;
        } else if (work->result == 5) {
            result = 2;
        } else if (work->result == 6) {
            result = 3;
        }
        SYS_DelTask(D_005DD800);
        D_005DD800 = NULL;
        return result;
    }
    return -1;
}
