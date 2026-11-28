#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct BmapEntryInfo { u16 unk0; u16 unk2; u16 unk4; u8 unk6; u8 pad7; s16 unk8; s16 unkA; } BmapEntryInfo;
extern BmapEntryInfo D_6C2B18;
typedef struct BmapMapFileInfo { u16 unk0; u16 unk2; u16 unk4; s16 unk6; s16 bgFileId; s16 sceneFileId; s16 unkC; s16 unkE; } BmapMapFileInfo;
extern BmapMapFileInfo D_00594E10[];
extern BmapMapFileInfo D_00595040[];
typedef struct CmmaTwnPlane { f32 pos[3]; f32 rot[3]; } CmmaTwnPlane;
extern CmmaTwnPlane CMMA_mapplace_twn_plane[];
extern s32 func_00551118(void);
/* code */
/* Fills the event info with the destination map of the current map entry (and its start position); returns 0 when there is none. */
s32 func_00554598(FmapIventInfo *info)
{
    BmapMapFileInfo *entry;
    CmmaTwnPlane *plane;
    u16 mapNo;

    entry = NULL;
    info->active = 0;
    plane = NULL;
    if (D_6C2B18.unk6 == 1) {
        entry = &D_00594E10[D_6C2B18.unk4];
        if (EvtGetHensu(0x5B) == 0) {
            plane = &CMMA_mapplace_twn_plane[D_6C2B18.unk4];
        }
    } else if (D_6C2B18.unk6 == 2) {
        entry = &D_00595040[func_00551118()];
    }
    if (entry != NULL) {
        info->active = 1;
        info->kind = entry->unk0;
        info->mapNo = entry->unk2;
        info->unk8 = entry->unk4;
        if (D_6C2B18.unk6 == 2) {
            switch ((s16)entry->unk4) {
            case 0xDB2:
            case 0xDB4:
            case 0xDB5:
            case 0xDB6:
            case 0xDB8:
            case 0xDBA:
            case 0xDBC:
            case 0xDC7:
                mapNo = *(u16 *)0x01FFF872;
                if ((u32)(mapNo - 0xDAC) < 0x22) {
                    info->unk8 = mapNo;
                }
                break;
            }
        }
        if (plane != NULL) {
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[0] = plane->pos[0];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[1] = plane->pos[1];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[2] = plane->pos[2];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[0] = plane->rot[0];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[1] = plane->rot[1];
            ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[2] = plane->rot[2];
        }
        return 1;
    }
    return 0;
}
