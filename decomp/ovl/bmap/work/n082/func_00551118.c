#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
/* code */
/* Returns the zero-based field map number of the current map. */
s32 func_00551118(void)
{
    s16 fmapNo;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, NULL, NULL);
    return fmapNo - 1;
}
