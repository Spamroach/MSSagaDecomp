#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
extern Task *D_00602878;
/* code */
/* Sets the flag of the running fade task. */
void FADE_SetFlag(s32 flag)
{
    ((TitleFadeWork *)D_00602878->state)->flag = flag;
}
