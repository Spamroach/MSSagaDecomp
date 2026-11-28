#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 no);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern s32 func_0053CB90(void *node);
extern u16 D_00587F34;
extern u16 D_00630D3C;
/* code */
/* Per-frame map effects: scrolls the texture UVs of water/sky models of the current map and pulses the brightness of some models. */
void func_0053A480(void)
{
    FmapMapData *map;
    u8 *mdl;
    B3dRwRGBA color;
    s32 level;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    switch ((s16)D_00587F34) {
    case 0x4:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3003, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0025f);
        }
        break;
    case 0x19:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3004, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.008333334f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3005, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0016666667f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0016666667f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3063, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3064, -1);
        if (func_0053CB90(mdl) == 0) {
            while (D_00630D3C > 140) {
                D_00630D3C -= 140;
            }
            if (D_00630D3C < 70) {
                level = D_00630D3C * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_00630D3C) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_00630D3C++;
        }
        break;
    case 0x1A:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3006, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.008333334f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3007, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0016666667f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 5, 0.0f, -0.0016666667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3069, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x306A, -1);
        if (func_0053CB90(mdl) == 0) {
            while (D_00630D3C > 140) {
                D_00630D3C -= 140;
            }
            if (D_00630D3C < 70) {
                level = D_00630D3C * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_00630D3C) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_00630D3C++;
        }
        break;
    case 0x1B:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3008, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0011111111f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0011111111f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x306D, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0001f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A3, -1);
        if (func_0053CB90(mdl) == 0) {
            while (D_00630D3C > 140) {
                D_00630D3C -= 140;
            }
            if (D_00630D3C < 70) {
                level = D_00630D3C * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            } else {
                level = (140 - D_00630D3C) * 127 / 70 - 128;
                color.red = color.green = color.blue = color.alpha = level;
            }
            B3D_ModelSetMaterialColorInFrame((s32)&color, 0xF, *(s16 *)(mdl + 0x22), 4);
            D_00630D3C++;
        }
        break;
    case 0x1C:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3009, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0016666667f, 0.0f);
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 3, 0.0016666667f, 0.0f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3070, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0001f, 0.0f);
        }
        break;
    case 0x2F:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300A, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0f, -0.0055555557f);
        }
        break;
    case 0x35:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3075, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.004166667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3076, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.004166667f, 0.0f);
        }
        break;
    case 0x36:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3077, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.004166667f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3078, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.004166667f, 0.0f);
        }
        break;
    case 0x93:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300B, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x94:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300C, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x95:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300D, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0x96:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300E, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00016666666f);
        }
        break;
    case 0xB2:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x300F, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.00033333333f);
        }
        break;
    case 0xB3:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x3010, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, 0.00033333333f);
        }
        break;
    case 0xE7:
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A4, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 1, 0.0f, -0.0005f);
        }
        mdl = FMAP_MdlSerch(map->mdlList, -1, 0x30A5, -1);
        if (func_0053CB90(mdl) == 0) {
            B3D_TransformGeometryTextureUV(*(s16 *)(mdl + 0x22), 2, 0.0001724138f, 0.0f);
        }
        break;
    }
}
