#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s16 id, s32 a3);
extern s32 func_0053CB90(void *node);
/* code */
/* Sets the alpha of the map's water models 0x3011..0x3014 to 200 and offsets their texture V by 0, 1/4, 1/2, 3/4. */
void func_00539468(void)
{
    FmapMapData *map;
    u8 *mdl;
    s32 alpha = 200;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3011, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3012, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.25f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3013, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.5f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x3014, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.75f);
        B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
    }
}
