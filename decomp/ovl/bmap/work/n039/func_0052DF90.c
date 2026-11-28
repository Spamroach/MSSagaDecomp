#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
extern s32 FMAP_ChkID(s16 id);
typedef struct EvtSceneEffect { u8 unk0; u8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
/* A map model object (shadow model, effect or particle placed on the field map). */
typedef struct FmapModelObj { u8 pad0[0x10]; u16 cond[3]; s16 animNo; s16 animHandle; s16 texNo; s16 texHandle; s16 type; s16 id; s16 handle; s16 kage; s16 node; f32 yOfs; u8 pad2C[4]; f32 pos[3]; f32 rot[4]; s32 animWork; s16 anime; u8 pad52[2]; s16 animeNext; u8 pad56[6]; f32 animeTime; u8 pad60[4]; f32 animeEnd; u8 pad68[4]; f32 animeDiv; f32 animeLen; u8 pad74[0xC]; s32 visible; } FmapModelObj;
extern B3dV3d D_00588008[2];
extern void func_00533320(s32 handle);
extern void func_00533560(s32 handle);
extern void func_005336B8(s32 handle);
extern s16 FMAP_TxHandleSerch(s16 tex);
extern s16 FMAP_AnHandleSerch(s16 anim);
extern void FMAP_B3D_DelAnimation(s32 handle);
/* code */
/* Releases a map model object: hands its effect to the map's effect list or deletes its model/scene, shadow, texture and animation. */
void func_0052DF90(FmapModelObj *obj)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    s16 n;
    s16 no;

    switch ((s8)FMAP_ChkID(obj->id)) {
    case 5:
        if ((FMAP_glb_player.unk0 & 1) && obj->id >= 0x779) {
            goto common;
        }
        if (obj->handle != -2) {
            if (obj->handle != -1) {
                MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
                for (n = 0; work->unkCA[n] != -2; n++) {
                }
                work->unkCA[n] = obj->handle;
                work->unkDE[n] = 3;
            }
        }
        obj->handle = -1;
        break;
    case 9:
        if (obj->handle != -1) {
            MEFFECT_EffectGetWork(obj->handle)->unk0 = 0xFE;
        }
        for (n = 0; work->unkCA[n] != -2; n++) {
        }
        work->unkCA[n] = obj->handle;
        work->unkDE[n] = 4;
        obj->handle = -1;
        break;
    case -1:
    case 0:
    case 1:
    case 2:
    case 3:
    case 4:
    case 6:
    case 8:
    case 10:
    case 12:
    common:
        if (obj->handle != -1) {
            if (obj->type == 1) {
                B3D_DelScene(work->unk58[0]);
                work->unk58[0] = B3D_MakeSceneSpace(&D_00588008[0], &D_00588008[1], work->unk58[0]);
            } else if (obj->type == 2) {
                func_00533560(obj->handle);
            } else {
                func_00533320(obj->handle);
            }
            obj->handle = -1;
        }
        if (obj->kage != -1) {
            func_00533320(obj->kage & 0x7FFF);
            obj->kage = -1;
        }
        if (obj->texHandle != -1) {
            no = obj->texNo;
            obj->texNo = -1;
            if (no == -1 || FMAP_TxHandleSerch(no) == -1) {
                func_005336B8(obj->texHandle);
            }
            obj->texNo = no;
            obj->texHandle = -1;
        }
        if (obj->animHandle != -1) {
            no = obj->animNo;
            obj->animNo = -1;
            if (no == -1 || FMAP_AnHandleSerch(no) == -1) {
                FMAP_B3D_DelAnimation(obj->animHandle);
            }
            obj->animNo = no;
            obj->animHandle = -1;
        }
        break;
    }
}
