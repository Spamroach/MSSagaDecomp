#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlKakuninWork { s32 state; s32 stat; s32 padOn; s32 unkC; } SlKakuninWork;
extern Task *D_005450C4;
/* code */
/* Lets the save confirmation task accept pad input. */
void SL_SaveKakuninPadOn(void)
{
    ((SlKakuninWork *)D_005450C4->state)->padOn = 1;
}
