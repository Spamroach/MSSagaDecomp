#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapMapFileInfo { u8 pad0[6]; s16 unk6; s16 bgFileId; s16 sceneFileId; s16 unkC; s16 unkE; } BmapMapFileInfo;
extern BmapMapFileInfo D_00594DF0[];
extern BmapMapFileInfo D_00594E10[];
extern BmapMapFileInfo D_00595040[];
extern void FMAP_getMapAreaNo(s16 mapNo, s16 *fmapNo, s16 *areaNo, s16 *kind);
/* code */
/* Returns the file info entry of the current field map from the table of the given kind. */
BmapMapFileInfo *func_00551098(s32 kind)
{
    BmapMapFileInfo *table;
    s16 fmapNo;
    s16 mapNo;

    if (kind == 0) {
        table = D_00594DF0;
        mapNo = *(s16 *)0x01FFF57A;
    } else if (kind == 1) {
        table = D_00594E10;
        mapNo = *(s16 *)0x01FFF57A;
    } else {
        table = D_00595040;
        mapNo = *(s16 *)0x01FFF57A;
    }
    FMAP_getMapAreaNo(mapNo, &fmapNo, NULL, NULL);
    return &table[fmapNo - 1];
}
