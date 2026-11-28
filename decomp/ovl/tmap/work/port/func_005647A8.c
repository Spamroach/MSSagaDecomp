#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; s16 unkA; u16 unkC; s16 unkE; u8 pad10[2]; s16 unk12; u16 unk14; u16 unk16; u16 unk18; u16 unk1A; u16 unk1C; u8 pad1E[2]; s16 unk20; s16 unk22; s8 unk24; s8 unk25; u8 unk26; u8 pad27; s32 unk28; s32 unk2C; s32 unk30[3]; u8 pad3C[0xC]; s32 unk48[3]; s32 unk54; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern s32 (*D_00590B68[])(SubMainWork *work);
/* code */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_005647A8(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_00590B68[work->unk0](work) != 1);
}
