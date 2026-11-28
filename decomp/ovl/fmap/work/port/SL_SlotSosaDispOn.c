#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
extern u8 D_00620F88;
/* code */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00620F88 = 1;
}
