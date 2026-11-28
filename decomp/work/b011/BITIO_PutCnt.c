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
/* Returns the number of bytes written so far. */
s32 BITIO_PutCnt(void)
{
    return D_003CA948;
}
