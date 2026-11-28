#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; u8 pad48[0xC]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; s32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[0x16]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; u8 unkF5; s16 unkF6; u8 padF8[0xC]; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpc { u16 type; u8 pad2[4]; s16 model; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; u8 pad3E[2]; s16 anime; s16 animeNext; u8 pad44[0x10]; s16 animWork[0x17]; s8 unk82; u8 pad83[3]; s16 linkNo; f32 target[3]; f32 lookRate; s16 moveMode; u8 pad9A[2]; f32 moveTarget[3]; f32 moveSpeed; } FmapNpc;
typedef struct FmapPlayerWork { u16 unk0; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; f32 blend; s16 target; u8 pad1A[6]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0x40]; f32 unk80[4]; f32 unk90[4]; u8 padA0[0x40]; f32 moveMatrix[4][4]; } FmapCamera;
typedef struct FmapSaveWork { u8 pad0[0x2594]; f32 playerPos[3]; f32 playerRot[3]; } FmapSaveWork;
#define FMAP_SAVE_WORK ((FmapSaveWork *)0x01FFD000)
extern FmapPlayerWork FMAP_glb_player;
extern FmapCamera FMAP_glb_camera;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern s16 func_00537E60(void);
extern s32 FMAP_setNpcMoveXZ(FmapNpc *npc, f32 x, f32 z, f32 speed);
extern void FMAP_effect_woldMSalphaStart(s16 mode);
/* code */
/* Boarding event: brings ship model 0x44C to the saved boarding point and puts the player back into ship `msNo`. */
void FMAP_IventSetToujyo(s16 msNo)
{
    FmapNpc *npc;
    f32 dx;
    f32 dz;

    if (msNo == -1) {
        msNo = func_00537E60();
    }
    FMAP_glb_camera.unk80[0] = FMAP_glb_camera.unk20[0];
    FMAP_glb_camera.unk80[1] = FMAP_glb_camera.unk20[1];
    FMAP_glb_camera.unk80[2] = FMAP_glb_camera.unk20[2];
    FMAP_glb_camera.unk90[0] = FMAP_glb_camera.unk30[0];
    FMAP_glb_camera.unk90[1] = FMAP_glb_camera.unk30[1];
    FMAP_glb_camera.unk90[2] = FMAP_glb_camera.unk30[2];
    FMAP_glb_camera.blend = 1.0f;
    npc = (FmapNpc *)func_0052A270(FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68)->unk88, -1, 0x44C, -1, -1);
    if (npc != NULL) {
        dx = FMAP_SAVE_WORK->playerPos[0] - npc->pos[0];
        dz = FMAP_SAVE_WORK->playerPos[2] - npc->pos[2];
        if (dx * dx + dz * dz < 10000.0f) {
            FMAP_setNpcMoveXZ(npc, (FMAP_SAVE_WORK->playerPos[0] + npc->pos[0]) * 0.5f,
                              (FMAP_SAVE_WORK->playerPos[2] + npc->pos[2]) * 0.5f, 0.8137421f);
            npc->flags |= 0x100;
            FMAP_effect_woldMSalphaStart(2);
        }
    }
    FMAP_glb_player.pos[0] = FMAP_SAVE_WORK->playerPos[0];
    FMAP_glb_player.pos[1] = FMAP_SAVE_WORK->playerPos[1];
    FMAP_glb_player.pos[2] = FMAP_SAVE_WORK->playerPos[2];
    FMAP_glb_player.rot[0] = FMAP_SAVE_WORK->playerRot[0];
    FMAP_glb_player.rot[1] = FMAP_SAVE_WORK->playerRot[1];
    FMAP_glb_player.rot[2] = FMAP_SAVE_WORK->playerRot[2];
    FMAP_glb_player.unk10 = msNo;
    FMAP_glb_player.unk2 = 4;
}
