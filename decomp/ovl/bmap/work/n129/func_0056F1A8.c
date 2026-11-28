#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void TownNaibu_MsNorikae(s16 msNo, s8 mode, s16 otherNo);
/* code */
/* Swaps unit msNo with other (a negative value encodes MS -other - 1); returns whether other was an MS. */
s32 func_0056F1A8(s32 msNo, s32 other)
{
    s32 otherNo = other;

    if (otherNo < 0) {
        otherNo = -otherNo - 1;
    }
    TownNaibu_MsNorikae(msNo, (u32)other >> 31, otherNo);
    if (other < 0) {
        return 1;
    }
    return 0;
}
