#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632444;
/* code */
void SL_SaveKakuninPadOn(void)
{
    *(s32 *)((u8 *)D_00632444->state + 0x8) = 1;
}
