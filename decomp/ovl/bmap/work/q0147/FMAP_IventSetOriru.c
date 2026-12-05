#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; f32 blend; s16 target; u8 pad1A[6]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0x40]; f32 unk80[4]; f32 unk90[4]; u8 padA0[0x40]; f32 moveMatrix[4][4]; } FmapCamera;
/* code */
/* Disembark event: spawns the ship model 0x44C at the player, sends it off and makes the player walk on foot. */
void FMAP_IventSetOriru(s16 msNo)
{
    FmapPlayerWork *player;
    FmapMapData *map;
    FmapNpc *npc;
    B3dV3d dest;

    if (msNo != -1 && func_00537E60() != msNo) {
        return;
    }
    if (msNo == -1) {
        msNo = func_00537E60();
    }
    player = &FMAP_glb_player;
    FMAP_glb_camera.unk80[0] = FMAP_glb_camera.unk20[0];
    FMAP_glb_camera.unk80[1] = FMAP_glb_camera.unk20[1];
    FMAP_glb_camera.unk80[2] = FMAP_glb_camera.unk20[2];
    FMAP_glb_camera.unk90[0] = FMAP_glb_camera.unk30[0];
    FMAP_glb_camera.unk90[1] = FMAP_glb_camera.unk30[1];
    FMAP_glb_camera.unk90[2] = FMAP_glb_camera.unk30[2];
    dest.x = player->pos[0];
    dest.z = player->pos[2] + 19.0f;
    dest.y = player->pos[1];
    FMAP_glb_camera.blend = 1.0f;
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    FMAP_CreateObj(0x44C);
    npc = (FmapNpc *)func_0052A270(map->unk88, -1, 0x44C, -1, -1);
    npc->pos[0] = player->pos[0];
    npc->pos[1] = player->pos[1];
    npc->pos[2] = player->pos[2] + 4.75f;
    npc->rot[0] = player->rot[0];
    npc->rot[1] = player->rot[1];
    npc->rot[2] = player->rot[2];
    FMAP_setNpcMoveXZ(npc, dest.x, dest.z, 1.4811428f);
    FMAP_effect_woldMSalphaStart(1);
    npc->flags |= 0x100;
    player->unk8 = -1;
    player->unk10 = 0x44C;
    player->pos[2] = dest.z;
    player->rot[1] = 0.0f;
}
