#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_003CABAC;
/* code */
/* Clears the save/load size counter. */
void MC_InitSLSize(void)
{
    D_003CABAC = 0;
}
