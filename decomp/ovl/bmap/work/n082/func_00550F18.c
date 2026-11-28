#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapIventInfo { u8 active; u8 pad1[3]; s16 kind; s16 mapNo; s16 unk8; u8 padA[2]; f32 pos[3]; f32 rot[3]; s32 unk24; s16 unk28; u8 pad2A[2]; s16 unk2C; u8 pad2E[2]; s16 unk30; u8 pad32[2]; s32 unk34[2]; } FmapIventInfo;
typedef struct FmapEncountTeam { u8 unk0; u8 unk1; u16 unk2[5]; s8 unkC; u8 unkD; } FmapEncountTeam;
typedef struct CmmvMainWork { s16 unk0; s16 step; s16 unk4; s16 unk6; s16 unk8; s16 unkA; s16 unkC; s16 mode; u32 flags; FmapIventInfo ivent; FmapEncountTeam encount; u8 pad5E[2]; s16 unk60; s16 unk62; u32 unk64; s32 unk68; s32 unk6C; u8 pad70[4]; s32 unk74; u8 pad78[2]; s16 msgNo; s16 unk7C; s16 bgFileId; s16 sceneFileId; s16 bgReadId; s16 sceneReadId; s16 unk86; u16 loadFlags; u8 pad8A[2]; f32 unk8C; s16 unk90; s16 unk92; } CmmvMainWork;
typedef struct BmapMapFileInfo { u8 pad0[6]; s16 unk6; s16 bgFileId; s16 sceneFileId; s16 unkC; s16 unkE; } BmapMapFileInfo;
extern BmapMapFileInfo *func_00551098(s32 kind);
extern u8 D_00633248[];
extern u8 D_0063D248[];
/* code */
/* Starts reading the current field map's background and scene files; returns 0 when a read cannot be registered. */
s32 func_00550F18(CmmvMainWork *work, s32 kind)
{
    BmapMapFileInfo *info;

    info = func_00551098(kind);
    if (info->bgFileId < 0) {
        work->bgReadId = -1;
        return 1;
    }
    if (work->bgReadId < 0) {
        work->bgReadId = _DISC_RegistReadFile(info->bgFileId, 4, (u32)D_00633248);
        if (work->bgReadId < 0) {
            return 0;
        }
        work->bgFileId = info->bgFileId;
    }
    if (info->sceneFileId < 0) {
        work->sceneReadId = -1;
        return 1;
    }
    if (work->sceneReadId < 0) {
        work->sceneReadId = _DISC_RegistReadFile(info->sceneFileId, 4, (u32)D_0063D248);
        if (work->sceneReadId < 0) {
            return 0;
        }
        work->sceneFileId = info->sceneFileId;
    }
    return 1;
}
