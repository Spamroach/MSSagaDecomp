#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_003CABA0;
/* code */
/* Selects the memory card slot. */
void MC_SetSlot(s32 slot)
{
    D_003CABA0 = slot;
}
