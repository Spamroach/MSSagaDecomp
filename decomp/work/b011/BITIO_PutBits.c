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
/* Writes the low n bits of value, MSB first. */
void BITIO_PutBits(s32 value, s32 n)
{
    if (n >= D_003CA94C) {
        s32 rest = n - D_003CA94C;
        D_003CA944 |= (value >> rest) & ((1 << D_003CA94C) - 1);
        *D_003CA940++ = D_003CA944;
        D_003CA94C = 32;
        D_003CA948 += 4;
        D_003CA944 = 0;
        n = rest;
    }
    D_003CA94C -= n;
    D_003CA944 |= (value & ((1 << n) - 1)) << D_003CA94C;
}
