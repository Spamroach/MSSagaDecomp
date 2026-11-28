#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_0064FAB8;
typedef struct InputNameWork { u8 state; u8 suspend; u8 tab; u8 mode; u8 name[0x12]; s16 unk16; s16 cursorAnim; s16 cursor; s16 col; s16 row; s32 titleMsg; s32 readId; s32 texture[2]; s32 result; s32 primBase; s32 unk38; s32 unk3C; } InputNameWork;
/* code */
/* Resumes the name input screen and clears its result. */
void INPUTNAME_SuspendOFF(void)
{
    InputNameWork *work = (InputNameWork *)D_0064FAB8->state;

    work->result = -1;
    work->suspend = 0;
    work->state = 6;
}
