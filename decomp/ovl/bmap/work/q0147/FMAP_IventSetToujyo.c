#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; f32 blend; s16 target; u8 pad1A[6]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0x40]; f32 unk80[4]; f32 unk90[4]; u8 padA0[0x40]; f32 moveMatrix[4][4]; } FmapCamera;
typedef struct FmapSaveWork { u8 pad0[0x2594]; f32 playerPos[3]; f32 playerRot[3]; } FmapSaveWork;
#define FMAP_SAVE_WORK ((FmapSaveWork *)0x01FFD000)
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
    FMAP_glb_player.movementState = 4;
}
