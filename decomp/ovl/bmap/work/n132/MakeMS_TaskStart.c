#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MakeMsWork { u16 stat; u16 unitNo; u8 readId; s8 cloned; u8 unk6; u8 unk7; u16 unk8[3][16]; u8 unk68[16]; s8 unk78[16]; u16 unk88[3][16]; u8 unkE8[16]; s16 unkF8[16]; s8 unk118[16]; } MakeMsWork;
extern Task *D_0059AB9C;
extern void func_00571090(Task *task);
extern s32 D_00657394;
extern s32 D_00657398;
/* code */
/* Starts the MS model build task: clears all part slots and starts loading the base model file. */
s32 MakeMS_TaskStart(u16 priority)
{
    MakeMsWork *work;
    s32 i;
    s32 j;

    D_0059AB9C = SYS_RgstTask(func_00571090, sizeof(MakeMsWork), priority);
    work = (MakeMsWork *)D_0059AB9C->state;
    work->unitNo = 0xFFFF;
    for (i = 0; i < 16; i++) {
        work->unk68[i] = 0;
        work->unk78[i] = -1;
        for (j = 0; j < 3; j++) {
            work->unk8[j][i] = 0xFFFF;
        }
        work->unkE8[i] = 0;
        work->unk118[i] = -1;
        work->unkF8[i] = -1;
        for (j = 0; j < 3; j++) {
            work->unk88[j][i] = 0xFFFF;
        }
    }
    work->readId = _DISC_RegistReadFile(0x3E58, 4, 0xFFFFFFFF);
    work->unk7 = 1;
    work->stat = 0;
    work->cloned = 0;
    work->unk6 = 0;
    D_00657390 = 4;
    D_00657394 = 7;
    D_00657398 = 0;
    return 1;
}
