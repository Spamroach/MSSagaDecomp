#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
extern Task *D_005ED160;
/* code */
/* Starts playing the given kind of battle cut-in. */
void SEM_PlaySentoEnshutsu(s32 kind)
{
    SemEnshutsuWork *work = (SemEnshutsuWork *)D_005ED160->state;

    work->kind = kind;
    work->playStat = 1;
}
