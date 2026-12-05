#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapObj { s16 id; u16 flags; f32 pos[3]; f32 rot[3]; u8 pad1C[4]; } FmapMapObj;
typedef struct FmapSaveWork { u8 pad0[0x2594]; f32 playerPos[3]; f32 playerRot[3]; } FmapSaveWork;
#define FMAP_SAVE_WORK ((FmapSaveWork *)0x01FFD000)
/* code */
/* Space-travel event: saves the position/direction of map object 0x12BD as the return point, then starts the warp (player state 5). */
void FMAP_IventSetUtyuido(s16 msNo)
{
    FmapMapData *map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    FmapMapObj *obj;
    s16 i;

    if (msNo != -1 && func_00537E60() != msNo) {
        return;
    }
    switch (FMAP_glb_player.unk4) {
    case 0:
    case 1:
        obj = (FmapMapObj *)(((u32)&map->grid[map->width * map->height] + 3) & 0xFFFFFFFC);
        for (i = 0; i < map->objNum; i++, obj++) {
            if (obj->id != 0x12BD) {
                continue;
            }
            if (!(obj->flags & 1)) {
                /* both branches are the same in the original (the 0x4 test survives as a dead andi) */
                if (obj->flags & 4) {
                    FMAP_SAVE_WORK->playerRot[0] = obj->rot[0];
                    FMAP_SAVE_WORK->playerRot[1] = obj->rot[1];
                    FMAP_SAVE_WORK->playerRot[2] = obj->rot[2];
                } else {
                    FMAP_SAVE_WORK->playerRot[0] = obj->rot[0];
                    FMAP_SAVE_WORK->playerRot[1] = obj->rot[1];
                    FMAP_SAVE_WORK->playerRot[2] = obj->rot[2];
                }
            }
            if (!(obj->flags & 2)) {
                FMAP_SAVE_WORK->playerPos[0] = obj->pos[0];
                FMAP_SAVE_WORK->playerPos[1] = obj->pos[1];
                FMAP_SAVE_WORK->playerPos[2] = obj->pos[2];
            }
            break;
        }
        break;
    }
    FMAP_glb_player.movementState = 5;
}
