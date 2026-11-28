#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct CmmvMainWork { u8 pad0[2]; s16 step; u8 pad4[0xA]; s16 mode; u32 flags; u8 pad14[0x4C]; s16 unk60; s16 unk62; u32 unk64; } CmmvMainWork;
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
extern void ENCRADAR_RegistData(void);
/* code */
/* Registers the encounter radar data once, except on kind-1 maps and kind-2 maps past the 27th. */
s32 func_00551D68(CmmvMainWork *work)
{
    s16 fmapNo;
    s16 kind;

    if (work->flags & 0x20000) {
        return 1;
    }
    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, NULL, &kind);
    fmapNo--;
    if (kind == 1) {
        return 1;
    }
    if (kind == 2 && fmapNo >= 27) {
        return 1;
    }
    ENCRADAR_RegistData();
    work->flags |= 0x20000;
    return 1;
}
