#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SemEnshutsuWork { u8 step; u8 kind; u8 playStat; u8 pad3; s32 unk4; } SemEnshutsuWork;
extern Task *D_005ED160;
/* code */
/* Lets a waiting battle cut-in continue playing. */
void SEM_RestartPlaySentoEnshutsu(void)
{
    ((SemEnshutsuWork *)D_005ED160->state)->playStat = 2;
}
