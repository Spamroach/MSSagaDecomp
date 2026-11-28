#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapAreaEffectTbl { u8 *depth; s32 count; } BmapAreaEffectTbl;
extern BmapAreaEffectTbl D_00595D88[];
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
/* code */
/* Sets the sound effect (reverb) depth of the current area; returns 1 when one was set from the table. */
s32 func_00551710(s32 kind)
{
    s16 fmapNo;
    s16 areaNo;

    FMAP_getMapAreaNo(*(s16 *)0x01FFF57A, &fmapNo, &areaNo, NULL);
    fmapNo--;
    areaNo--;
    if (kind == 2) {
        if (fmapNo >= 27) {
            return 0;
        }
        if (areaNo < D_00595D88[fmapNo].count) {
            SND_SetEffect(D_00595D88[fmapNo].depth[areaNo]);
            return 1;
        }
    } else {
        SND_SetEffect(0);
    }
    return 0;
}
