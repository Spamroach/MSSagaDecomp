#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapMapFileInfo { u8 pad0[6]; s16 unk6; s16 bgFileId; s16 sceneFileId; s16 unkC; s16 unkE; } BmapMapFileInfo;
extern BmapMapFileInfo *func_00551098(s32 kind);
extern s32 func_00551118(void);
extern s32 D_00594DB8;
extern s16 D_00595AE0[][6];
/* code */
/* Picks the variant of the current map's id from progress (or event variable 0x1C) and stores the variant index in array 0x5F when it changed. */
s32 func_00551580(s32 map, s32 prevId)
{
    s32 id;
    s32 baseId;
    s32 progress;
    s32 fmapNo;
    s32 value;
    s32 n;

    id = baseId = func_00551098(D_00594DB8)->unkE;
    if (id < 0) {
        return -1;
    }
    if (id == 0x643B && (u32)(*(u16 *)0x01FFF57A - 0x4D) < 14) {
        id = baseId = 0x6441;
    }
    progress = EvtGetHensu(6);
    fmapNo = func_00551118();
    if (baseId == 0x6477) {
        value = EvtGetHensu(0x1C);
        for (n = 0; n < 6; n++) {
            if (value == D_00595AE0[fmapNo][n]) {
                id = baseId + n;
                break;
            }
        }
    } else {
        for (n = 0; n < 6; n++) {
            if (D_00595AE0[fmapNo][n] >= 0 && D_00595AE0[fmapNo][n] < progress) {
                id = baseId + n;
            }
        }
    }
    if (id != prevId) {
        for (n = 0; n < 0x100; n++) {
            EvtSetHairetsu(0x5F, n, id - baseId);
        }
    }
    return id;
}
