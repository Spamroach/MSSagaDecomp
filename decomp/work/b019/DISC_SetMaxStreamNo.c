#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_00437D40;
/* code */
/* Stores the maximum number of audio streams. */
void DISC_SetMaxStreamNo(s32 maxNo)
{
    D_00437D40 = maxNo;
}
