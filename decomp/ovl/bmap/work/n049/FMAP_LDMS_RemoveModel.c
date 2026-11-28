#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern u8 D_0058EBE8[];
extern u8 D_0058EBF0[];
extern u8 D_0058EBF8[];
/* code */
/* Removes field model slot no and resets its cached flags, light id and light mode. */
void FMAP_LDMS_RemoveModel(u8 no)
{
    LDMS_RemoveModel(no, D_0058EBF0[no]);
    D_0058EBF0[no] = 7;
    D_0058EBE8[no] = 0xFF;
    D_0058EBF8[no] = 0xFF;
}
