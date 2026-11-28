#include "common.h"
#include "game_decls.h"
/* decls */
extern u32 *D_003CA940;
extern u32 D_003CA944;
extern s32 D_003CA948;
extern s32 D_003CA94C;
extern u32 *D_003CA950;
extern u32 D_003CA954;
extern s32 D_003CA958;
extern s32 D_003CA95C;
/* code */
/* Reads one bit; loads the next word when empty. */
s32 BITIO_GetBit(void)
{
    s32 bit;

    D_003CA95C--;
    bit = (D_003CA954 >> D_003CA95C) & 1;
    if (D_003CA95C <= 0) {
        D_003CA954 = *D_003CA950++;
        D_003CA95C = 32;
        D_003CA958 += 4;
    }
    return bit;
}
