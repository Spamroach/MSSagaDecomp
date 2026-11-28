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
/* Starts bit writing into buf (MSB first, 32-bit words). */
void BITIO_PutBitInit(u32 *buf)
{
    D_003CA940 = buf;
    D_003CA944 = 0;
    D_003CA948 = 0;
    D_003CA94C = 32;
}
