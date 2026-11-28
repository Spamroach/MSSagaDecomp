#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s16 id, s32 a3);
extern s32 func_0053CB90(void *node);
extern s32 func_0053CB98(void *node);
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; u8 pad14[0xC]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0xA0]; f32 moveMatrix[4][4]; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
typedef struct FmapMdlObj { u8 pad0[0x22]; s16 model; u8 pad24[2]; u16 flags; u8 pad28[8]; f32 pos[3]; f32 rot[3]; u8 pad48[8]; u16 anim; u8 pad52[2]; u16 animNext; u8 pad56[6]; f32 animTime; s32 animFlag; f32 animNextTime; s32 animNextFlag; f32 animBlend; f32 animBlendSpeed; } FmapMdlObj;
extern s16 FMAP_TxHandleSerch(s16 tex);
extern u8 D_0058ECE0;
extern u16 D_00630D38;
extern u16 D_00630D3A;
/* code */
/* Per-frame water animation: scrolls the water textures, keeps the water planes centred on the camera's 105-unit cell, and cycles the wave textures wt100j17..26. */
void func_00539610(void)
{
    FmapMapData *map;
    FmapMdlObj *mdl;
    FmapMdlObj *next;
    FmapCamera *cam;
    s16 cellX;
    s16 cellZ;
    f32 posX;
    f32 posZ;
    register f32 u __asm__("$f12");
    register f32 v __asm__("$f13");
    register f32 zero __asm__("$f20");
    register f32 speed __asm__("$f21");
    register s32 handle __asm__("$4");
    register s32 channel __asm__("$5");
    s32 alpha;
    s32 texDic;
    const char *texName;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    if (map->type == 1) {
        return;
    }
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x30C9, -1), !func_0053CB90(mdl)) {
        zero = 0.0f;
        speed = 0.01f;
        B3D_TransformGeometryTextureUV(mdl->model, 1, zero, 0.005f);
        handle = mdl->model;
        __asm__ ("mov.s %0, %2\n\tmov.s %1, %3" : "=f"(u), "=f"(v) : "f"(zero), "f"(speed));
        channel = 2;
        B3D_TransformGeometryTextureUV(handle, channel, u, v);
        B3D_TransformGeometryTextureUV(mdl->model, 3, zero, speed);
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }

    cam = &FMAP_glb_camera;
    cellX = cam->unk20[0] * 8400.0f / 8400.0f;
    cellZ = cam->unk20[2] * 4725.0f / 4800.0f;
    posX = (f32)(cellX - cellX % 105) + (cam->unk20[0] * 0.0f) / 8400.0 + 52.5;
    posZ = (f32)(cellZ - cellZ % 105) + (cam->unk20[2] * 75.0f) / 4800.0 + 24.0 + 10.0 + 32.0 + 10.0;

    if (++D_0058ECE0 >= 120) {
        D_0058ECE0 = 0;
    }

    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 200;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3011, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 900.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 1;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3012, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 990.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 1;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3013, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 1080.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
    alpha = ((D_0058ECE0 < 60) ? D_0058ECE0 : 120 - D_0058ECE0) / 60;
    alpha = 1;
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, -1, 0x3014, -1), !func_0053CB90(mdl)) {
        B3D_TransformGeometryTextureUV(mdl->model, 1, 0.0f, 1.0f / 1170.0f);
        B3D_ModelSetMaterialAlpha(alpha, mdl->model, -1);
        mdl->pos[0] = posX;
        mdl->pos[1] = 3.5f;
        mdl->pos[2] = posZ;
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }

    texDic = FMAP_TxHandleSerch(0x3000);
    if (texDic == -1) {
        return;
    }
    if (++D_00630D38 < 6) {
        return;
    }
    D_00630D38 = 0;
    if (++D_00630D3A >= 5) {
        D_00630D3A = 0;
    }
    next = (FmapMdlObj *)map->mdlList;
    while (mdl = next = (FmapMdlObj *)FMAP_MdlSerch((s32)next, 0x3001, -1, -1), !func_0053CB90(mdl)) {
        switch (D_00630D3A) {
        case 0:
            texName = "wt100j17";
            break;
        case 1:
        case 7:
            texName = "wt100j18";
            break;
        case 2:
        case 6:
            texName = "wt100j19";
            break;
        case 3:
        case 5:
            texName = "wt100j20";
            break;
        case 4:
            texName = "wt100j21";
            break;
        }
        B3D_ModelSetTexture(texDic, texName, mdl->model, 0);
        switch (D_00630D3A) {
        case 0:
            texName = "wt100j22";
            break;
        case 1:
        case 7:
            texName = "wt100j23";
            break;
        case 2:
        case 6:
            texName = "wt100j24";
            break;
        case 3:
        case 5:
            texName = "wt100j25";
            break;
        case 4:
            texName = "wt100j26";
            break;
        }
        B3D_ModelSetTexture(texDic, texName, mdl->model, 5);
        next = (FmapMdlObj *)func_0053CB98(mdl);
    }
}
