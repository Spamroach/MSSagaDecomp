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
/* Writes one bit; flushes the word when full. */
void BITIO_PutBit(u32 bit)
{
    D_003CA94C--;
    D_003CA944 |= bit << D_003CA94C;
    if (D_003CA94C <= 0) {
        *D_003CA940++ = D_003CA944;
        D_003CA94C = 32;
        D_003CA948 += 4;
        D_003CA944 = 0;
    }
}
