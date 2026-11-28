#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InputNameWork { u8 state; u8 suspend; u8 unk2; s8 mode; u8 name[0x12]; s16 unk16; u8 pad18[8]; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
extern Task *D_00543F40;
/* code */
/* Stores the result of the name input screen. */
void INPUTNAME_GetInfo(s32 *result)
{
    InputNameWork *work = (InputNameWork *)D_00543F40->state;

    *result = work->result;
}
