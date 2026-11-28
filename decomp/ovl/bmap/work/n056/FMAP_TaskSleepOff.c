#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00587F2F;
/* code */
/* Clears the field map task's sleep flag (bit 1). */
void FMAP_TaskSleepOff(void)
{
    D_00587F2F &= ~2;
}
