#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern u8 D_00654688;
/* code */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00654688 = 1;
}
