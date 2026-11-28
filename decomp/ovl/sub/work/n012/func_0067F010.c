#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
typedef struct SubMainWork { s16 unk0; s16 unk2; s16 unk4; s16 unk6; u16 unk8; u8 padA[0xA]; u16 unk14; u8 pad16[0x10]; u8 unk26; u8 pad27[0x31]; s16 unk58; u8 pad5A[2]; } SubMainWork;
extern s32 (*D_006A6658[])(SubMainWork *work);
/* code */
/* Sub-screen main task: runs the handler of the current state until one reports that the frame is done. */
void func_0067F010(Task *task)
{
    SubMainWork *work;

    do {
        work = (SubMainWork *)task->state;
    } while (D_006A6658[work->unk0](work) != 1);
}
