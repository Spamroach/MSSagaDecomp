#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
extern Task *D_005ED160;
/* code */
/* Returns the play status of the battle cut-in (0 = idle). */
s32 SEM_GetSentoEnshutsuPlayStat(void)
{
    return ((SemEnshutsuWork *)D_005ED160->state)->playStat;
}
