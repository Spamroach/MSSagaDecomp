#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct GameoverLetter { u8 unk0; u8 pad1; s16 unk2; u8 pad4[6]; } GameoverLetter;
typedef struct GameoverWork { u8 step; u8 unk1; s16 unk2; GameoverLetter letter[8]; s32 camera; s32 readId; s32 texture; } GameoverWork;
extern void func_0057AFE8(Task *task);
/* code */
/* Registers the game-over task and initialises its work (camera, letter offsets). */
void GAMEOVER_Start(void)
{
    GameoverWork *work;
    Task *task;
    s32 i;

    task = SYS_RgstTask(func_0057AFE8, 0x60, 0xFE);
    work = (GameoverWork *)task->state;
    win_pTask = task;
    work->camera = 3;
    work->step = 0;
    work->unk2 = 0;
    work->readId = -1;
    work->texture = -1;
    for (i = 0; i < 8; i++) {
        work->letter[i].unk0 = 0;
        work->letter[i].unk2 = i * 8;
    }
}
