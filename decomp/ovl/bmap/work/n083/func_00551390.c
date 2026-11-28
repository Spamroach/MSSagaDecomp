#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct BmapMapFileInfo { u8 pad0[6]; s16 unk6; s16 bgFileId; s16 sceneFileId; s16 unkC; s16 unkE; } BmapMapFileInfo;
extern BmapMapFileInfo *func_00551098(s32 kind);
extern s16 D_00595A48[];
/* code */
/* Looks up the replacement for the current map's scene id in the condition table (by event variable 6 or map number). */
s32 func_00551390(s32 kind)
{
    u16 mapNo;
    s32 result;
    s16 sceneId;
    s32 progress;
    s32 i;
    s16 type;
    s32 value;

    mapNo = *(u16 *)0x01FFF57A;
    result = -1;
    sceneId = func_00551098(kind)->unkC;
    progress = EvtGetHensu(6);
    /* entries: scene id, condition type, parameters..., negative terminator; a 0 scene id ends the table */
    for (i = 0; (value = D_00595A48[i]) != 0; i++) {
        if (value == sceneId) {
            i++;
            type = D_00595A48[i];
            i++;
            switch (type) {
            case 0:
                if (D_00595A48[i + 1] <= progress) {
                    result = D_00595A48[i];
                }
                break;
            case 1:
                if (D_00595A48[i + 1] <= mapNo && mapNo <= D_00595A48[i + 2]) {
                    result = D_00595A48[i];
                }
                break;
            case 4:
                if (D_00595A48[i + 1] <= mapNo && mapNo <= D_00595A48[i + 2]) {
                    value = D_00595A48[i];
                    i += 3;
                    while (D_00595A48[i] >= 0) {
                        if (D_00595A48[i] <= progress) {
                            result = value;
                        }
                        i++;
                        value++;
                    }
                }
                break;
            }
        }
        while (D_00595A48[i] >= 0) {
            i++;
        }
    }
    if (result < 0) {
        return sceneId;
    }
    return result;
}
