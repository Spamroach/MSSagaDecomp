#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 D_0063245C;
typedef struct SlSaveWork { s32 unk0; s32 nextState; s32 retryState; s32 stat; s32 padOn; s32 unk14; s32 unk18; s32 unk1C; s16 unk20; s16 unk22; } SlSaveWork;
extern Task *D_00632448;
extern void func_0054CF08(Task *task);
extern s32 D_00632458;
extern u8 D_00633108;
/* code */
/* Starts the save-game screen task and stops the play-time counter while it runs. */
void SL_StartGameDataSave(s16 arg0, s16 arg1)
{
    SlSaveWork *work;
    Task *task;

    task = SYS_RgstTask(func_0054CF08, sizeof(SlSaveWork), 0xFF);
    work = (SlSaveWork *)task->state;
    D_00632448 = task;
    work->unk22 = arg1;
    work->unk20 = arg0;
    work->unk14 = -1;
    work->stat = 0;
    work->padOn = 0;
    work->unk0 = 0;
    D_00632458 = 0;
    D_0063245C = 0;
    D_00633108 = 0;
    SYS_SetValResetKyokaFlag(0);
    GAME_PlayTimeCountStop();
}
