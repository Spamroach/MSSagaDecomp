#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s16 id, s32 a3);
extern s32 func_0053CB90(void *node);
extern u16 D_00587F34;
extern u8 D_0058ECF2;
/* code */
/* Per-frame texture scrolling and alpha pulsing of the current map's animated models (water, falls, lights). */
void func_0053AE08(void)
{
    FmapMapData *map;
    u8 *mdl;
    s32 alpha;
    u8 color[4]; /* filled with the pulse alpha but never used */

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    D_0058ECF2++;
    if (D_0058ECF2 >= 140) {
        D_0058ECF2 = 0;
    }
    alpha = (u8)(D_0058ECF2 < 70 ? D_0058ECF2 * 127 / 70 : (140 - D_0058ECF2) * 127 / 70) + 0x80;
    color[0] = color[1] = color[2] = color[3] = alpha;

    switch ((s16)D_00587F34) {
    case 0x10F:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3034, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x110:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3035, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x111:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3036, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x112:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3037, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3038, -1);
        if (!func_0053CB90(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3039, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x113:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303A, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303B, -1);
        if (!func_0053CB90(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), 2);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303C, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x114:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303D, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303E, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0025f);
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x303F, -1);
        if (!func_0053CB90(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3040, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 4, 0.0001724138f, 0.0f);
        }
        break;
    case 0x115:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3041, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x116:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3042, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3043, -1);
        if (!func_0053CB90(mdl)) {
            B3D_ModelSetMaterialAlpha(alpha, *(s16 *)(mdl + 0x22), -1);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3044, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001724138f, 0.0f);
        }
        break;
    case 0x13D:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A6, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x152:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A7, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x153:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A8, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x157:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A9, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x15E:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AA, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.0025f);
        }
        break;
    case 0x166:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AB, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x167:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AC, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x168:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AD, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x169:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AE, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x16A:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30AF, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0001724138f, 0.0f);
        }
        break;
    case 0x1D1:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B0, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B1, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x240:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B2, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x241:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B3, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x242:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B4, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B5, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x243:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B6, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x246:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B7, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B8, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, 0.0025f);
        }
        break;
    case 0x24B:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30B9, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BA, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, 0.0025f);
        }
        break;
    case 0x24C:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BB, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        break;
    case 0x250:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BC, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0025f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30BD, -1);
        if (!func_0053CB90(mdl)) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, 0.0025f);
        }
        break;
    }
}
