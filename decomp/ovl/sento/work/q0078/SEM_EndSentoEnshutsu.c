#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
extern Task *D_005ED160;
extern u8 D_005ED16B;
/* code */
/* Asks the battle cut-in control task to stop and marks the end as requested. */
void SEM_EndSentoEnshutsu(void)
{
    ((SemEnshutsuWork *)D_005ED160->state)->playStat = 5;
    D_005ED16B = 1;
}
