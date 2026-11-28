#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
extern u8 D_00545D88;
/* code */
/* Turns on the slot operation guide display. */
void SL_SlotSosaDispOn(void)
{
    D_00545D88 = 1;
}
