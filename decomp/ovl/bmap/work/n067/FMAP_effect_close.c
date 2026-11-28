#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[4]; s16 unk90; u8 pad92[2]; f32 unk94; u8 pad98[0xA]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; u8 padF4[1]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct EvtSceneEffect { u8 unk0; s8 unk1; s16 unk2; s16 unk4; s16 unk6; f32 quat[4]; B3dV3d pos; } EvtSceneEffect;
extern EvtSceneEffect *MEFFECT_EffectGetWork(s32 handle);
extern s32 MEFFECT_EffectStart(u16 id);
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
extern void MEFFECT_SozaiRegist(s32 id);
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; u8 pad14[0xC]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0xA0]; f32 moveMatrix[4][4]; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
typedef struct FmapPlayerWork { u8 pad0[4]; s16 unk4; s16 unk6; s16 unk8; u8 padA[0x16]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
extern void func_0053A410(void);
extern void func_0053C7D8(void);
extern void func_0053CA10(void);
/* code */
/* Shuts down the field-map effects of the current map. */
void FMAP_effect_close(void)
{
    switch (FMAP_glb_player.unk4) {
    case 0:
        func_0053A410();
        break;
    case 0x10F ... 0x116:
    case 0x160 ... 0x162:
        func_0053C7D8();
        break;
    case 0xA1 ... 0xA6:
    case 0xDA:
    case 0x118 ... 0x11F:
    case 0x121 ... 0x125:
    case 0x163 ... 0x165:
        func_0053CA10();
        break;
    }
}
