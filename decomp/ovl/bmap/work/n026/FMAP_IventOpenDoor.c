#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; s16 unk106; u8 pad108[4]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
typedef struct FmapChengInfo { s16 unk0; s16 unk2; s16 unk4; u8 pad6[2]; f32 pos[3]; f32 rot[3]; s16 unk20; s16 unk22; } FmapChengInfo;
extern s32 func_005242B8(s16 id, FmapChengInfo *info);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s16 id, s32 a3);
extern s32 func_0052E820(void *anim, s16 id, s32 mode, f32 speed, f32 start);
typedef struct FmapDoorSound { s16 id; u16 soundNo; } FmapDoorSound;
extern FmapDoorSound D_005877F0[];
/* code */
/* Starts the opening animation and sound of door model `id` in the current map, then applies the map change `info`. */
s32 FMAP_IventOpenDoor(s16 id, FmapChengInfo *info)
{
    FmapMapData *map;
    u8 *mdl;
    s16 i;

    if ((u32)(id - 0xAF0) >= 0x222) {
        return 0;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = FMAP_MdlSerch(map->mdlList, -1, id, -1);
    if (mdl != NULL) {
        func_0052E820(mdl + 0x4C, id, 1, 4.0f, 0.0f);
    }
    for (i = 0; D_005877F0[i].id != -1; i++) {
        if (D_005877F0[i].id == id) {
            SNDDRV_StartSound(D_005877F0[i].soundNo);
            break;
        }
    }
    if (D_005877F0[i].id == -1) {
        switch (map->type) {
        case 1:
            switch (id) {
            case 0xB49:
            case 0xB4D:
                SNDDRV_StartSound(0x108);
                break;
            case 0xB4E:
            case 0xB4F:
            case 0xB50:
            case 0xB51:
                SNDDRV_StartSound(0x109);
                break;
            default:
                SNDDRV_StartSound(0x107);
                break;
            }
            break;
        case 0:
        case 2:
            SNDDRV_StartSound(0x108);
            break;
        }
    }
    if (info != NULL) {
        func_005242B8(id, info);
    }
    return 1;
}
