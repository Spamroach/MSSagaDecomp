#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_00633108;
/* code */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00633108 = 1;
}
