#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InputNameWork { u8 state; u8 suspend; u8 unk2; s8 mode; u8 name[0x12]; s16 unk16; u8 pad18[8]; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
extern Task *D_00543F40;
/* code */
/* Resumes the name input screen and clears its result. */
void INPUTNAME_SuspendOFF(void)
{
    InputNameWork *work = (InputNameWork *)D_00543F40->state;

    work->result = -1;
    work->suspend = 0;
    work->state = 6;
}
