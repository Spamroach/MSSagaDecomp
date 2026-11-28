#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[2]; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; s32 evList; s32 encList; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; s16 animeInit; s16 mdlTexNo; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[4]; s32 animSize; s32 texSize; s32 visible; } FmapModelObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
typedef struct FmapCustomMs { u8 used; u8 pad1[0x13]; s16 group; u8 pad16[0xA]; s16 msNo; s16 model; s16 eyeModel; s16 eyeLight; f32 eyeScale; u8 pad2C[0x24]; s16 anim; u8 pad52[2]; s16 nextAnim; u8 pad56[6]; f32 animTime; u8 pad60[4]; f32 nextAnimTime; u8 pad68[4]; f32 animSpeed; f32 animScale; u8 pad74[0x10]; } FmapCustomMs;
extern FmapCustomMs FMAP_glb_customMsModel[6];
extern s8 FMAP_glb_customMsEye[6];
extern void FMAP_LDMS_LightModelDisp(s16 no, s16 msNo, s16 disp, s16 mode);
/* code */
/* Turns the eye light of MS model `msNo` on or off and remembers the state for custom MS slots. */
void FMAP_setEyeLightModel(s16 msNo, s16 on)
{
    FmapMapData *map;
    FmapModelObj *obj;
    s16 disp;
    s16 i;

    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    obj = (FmapModelObj *)FMAP_MdlSerch(map->mdlList, -1, msNo, -1);
    if (obj->handle == -1) {
        return;
    }
    disp = B3D_GetModel(obj->handle)->unk8;
    FMAP_LDMS_LightModelDisp(obj->handle, obj->id, disp, on ? 2 : 1);
    for (i = 0; i < 6; i++) {
        if (obj == (FmapModelObj *)&FMAP_glb_customMsModel[i]) {
            FMAP_glb_customMsEye[i] = on != 0;
        }
    }
}
