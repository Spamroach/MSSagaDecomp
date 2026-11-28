#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct Sub6A2358Work { u8 state; u8 unk1; s16 unk2; s16 fade; u8 pad6[2]; s32 unk8; s32 unkC; s32 unk10; u32 lastVsync; } Sub6A2358Work;
extern Task *D_006C6C34;
extern void func_006A2580(Task *task);
/* code */
/* Opens the enemy data window (or reopens the existing one) for the given enemy. */
void func_006A22B8(s32 enemyNo, s32 arg1)
{
    Sub6A2358Work *work;

    if (D_006C6C34 != NULL) {
        work = (Sub6A2358Work *)D_006C6C34->state;
        work->state = 2;
        work->unk8 = -1;
    } else {
        D_006C6C34 = SYS_RgstTask(func_006A2580, 0x18, 0xFE);
        work = (Sub6A2358Work *)D_006C6C34->state;
        work->unk2 = enemyNo;
        work->unk8 = -1;
        work->unk10 = arg1;
        work->unkC = 3;
        work->state = 0;
        work->fade = 0;
        work->unk1 = 1;
    }
}
