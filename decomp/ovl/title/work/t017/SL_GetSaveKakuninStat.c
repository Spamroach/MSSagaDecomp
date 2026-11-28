#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
extern Task *D_005450C4;
/* code */
/* Returns the status of the save confirmation task. */
s32 SL_GetSaveKakuninStat(void)
{
    return ((SlKakuninWork *)D_005450C4->state)->stat;
}
