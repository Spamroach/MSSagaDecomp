#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern s32 func_0053CB90(void *node);
extern s32 func_0053CB98(void *node);
extern void FMAP_setEyeLightModel(s16 msNo, s16 on);
extern u16 D_00587F34;
extern s32 D_0058ECF4;
extern u16 D_0058ECF8;
extern f32 D_0058ECFC;
extern f32 D_0058ED00;
/* code */
/* On map 0xE3, eases the value at offset 0x60 of models 0x301B toward a target that changes every 300 frames, and turns on the eye light of model 0x401 once. */
void func_0053BB38(void)
{
    FmapMapData *map;
    u8 *mdl;

    if ((s16)D_00587F34 != 0xE3) {
        return;
    }
    if (++D_0058ECF8 >= 1800) {
        D_0058ECF8 = 0;
    }
    switch (D_0058ECF8) {
    case 0:
        D_0058ECFC = 0.2f;
        break;
    case 600:
        D_0058ECFC = 0.2f;
        break;
    case 300:
    case 900:
        D_0058ECFC = 0.1f;
        break;
    }
    D_0058ED00 = (D_0058ED00 * 7.0f + D_0058ECFC) * 0.125f;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (u8 *)map->mdlList;
    while (mdl = FMAP_MdlSerch((s32)mdl, -1, 0x301B, -1), !func_0053CB90(mdl)) {
        *(f32 *)(mdl + 0x60) = D_0058ED00;
        mdl = (u8 *)func_0053CB98(mdl);
    }
    if (D_0058ECF4 == 0) {
        if (FMAP_MdlSerch(map->mdlList, -1, 0x401, -1) != NULL) {
            FMAP_setEyeLightModel(0x401, 0);
            D_0058ECF4 = 1;
        }
    }
}
