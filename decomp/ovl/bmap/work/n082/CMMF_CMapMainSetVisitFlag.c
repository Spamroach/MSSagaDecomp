#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
static inline void CMMF_SetFlagBit(u32 *flags, s32 bitNo) { *flags |= 1 << bitNo; }
/* code */
/* Marks the current map (and for dungeon maps its area) as visited in the save data; returns 1 on success. */
s32 CMMF_CMapMainSetVisitFlag(void)
{
    s16 fmapNo;
    s16 areaNo;
    s16 kind;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, &areaNo, &kind);
    fmapNo--;
    areaNo--;
    if (kind == 1) {
        if (fmapNo >= 14) {
            return 0;
        }
        CMMF_SetFlagBit((u32 *)0x01FFFB2C, fmapNo);
        CMMF_SetFlagBit((u32 *)0x01FFFD28, fmapNo);
    } else if (kind == 2) {
        if (fmapNo >= 27) {
            return 0;
        }
        CMMF_SetFlagBit((u32 *)0x01FFFB30, fmapNo);
        CMMF_SetFlagBit((u32 *)0x01FFFB34 + areaNo / 32 + fmapNo * 3, areaNo);
    } else {
        return 0;
    }
    return 1;
}
