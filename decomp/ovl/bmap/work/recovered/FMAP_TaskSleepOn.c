#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s8 D_00587F2F;
/* code */
void FMAP_TaskSleepOn(void)
{
    D_00587F2F |= 2;
}
