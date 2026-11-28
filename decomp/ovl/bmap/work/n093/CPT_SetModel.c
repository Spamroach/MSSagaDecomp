#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct EvtSceneCockpit { s32 model; u8 pad4[0x1E4]; } EvtSceneCockpit;
typedef struct CptModelSlot { u8 state; u8 cameraKind; u8 pad2[2]; u8 unk4; u8 unk5; u8 pad6[2]; s16 unk8; u8 padA[2]; s32 model; s32 subModel; s32 camParam0; s32 camParam1; u8 pad1C[0x6C]; } CptModelSlot;
typedef struct CptWork { u8 cameraOwner[8]; CptModelSlot slot[5]; } CptWork;
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[7]; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; u8 pad2C[4]; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[0xC]; s32 visible; } FmapModelObj;
extern Task *D_0063E248;
extern EvtSceneCockpit D_0063E280[];
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 no, s32 id, s32 kind);
extern void FMAP_setSceneModel(s16 id, s16 disp);
extern void FMAP_setLocateModelXYZ(s16 id, f32 x, f32 y, f32 z);
extern void FMAP_setRotetoModelXYZ(s16 id, f32 x, f32 y, f32 z);
extern s32 FMAP_getCokpitID(s16 id);
extern void CPT_EffectInit(s32 model, s32 cockpit, EvtSceneCockpit *work);
/* code */
/* Puts the cockpit model pair (`model`, `subModel`) into slot `no`: shows both in the slot's scene at the origin and starts the cockpit effect of cockpit models 0x453..0x484. */
void CPT_SetModel(s32 no, s32 model, s32 subModel)
{
    CptWork *work;
    FmapModelObj *obj;

    work = (CptWork *)D_0063E248->state;
    work->slot[no].state = 0;
    work->slot[no].model = model;
    work->slot[no].subModel = subModel;
    work->slot[no].unk4 = 1;
    work->slot[no].unk8 = 0;
    work->slot[no].unk5 = 0;
    FMAP_setSceneModel(model, no + 8);
    FMAP_setLocateModelXYZ(model, 0.0f, 0.0f, 0.0f);
    FMAP_setRotetoModelXYZ(model, 0.0f, 0.0f, 0.0f);
    FMAP_setSceneModel(subModel, no + 8);
    FMAP_setLocateModelXYZ(subModel, 0.0f, 0.0f, 0.0f);
    FMAP_setRotetoModelXYZ(subModel, 0.0f, 0.0f, 0.0f);
    if (subModel >= 0x453 && subModel < 0x485) {
        obj = (FmapModelObj *)FMAP_MdlSerch(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->mdlList, -1, subModel + 0x16, -1);
        if (obj != NULL) {
            D_0063E280[no].model = obj->handle;
            CPT_EffectInit(obj->handle, FMAP_getCokpitID(subModel), &D_0063E280[no]);
        }
    }
}
