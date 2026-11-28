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
/* Reads n bits, MSB first. */
s32 BITIO_GetBits(s32 n)
{
    s32 value = 0;

    if (n >= D_003CA95C) {
        value = D_003CA954 & ((1 << D_003CA95C) - 1);
        n -= D_003CA95C;
        D_003CA954 = *D_003CA950++;
        D_003CA958 += 4;
        D_003CA95C = 32;
        value <<= n;
        if (n <= 0) {
            return value;
        }
    }
    D_003CA95C -= n;
    return value | ((D_003CA954 >> D_003CA95C) & (s32)((1L << n) - 1));
}
