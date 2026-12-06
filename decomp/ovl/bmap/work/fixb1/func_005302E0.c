#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapMapData { u8 pad0[0xC]; s32 dataSize; s8 type; s8 unk11; u8 pad12[2]; f32 camOfs[3]; u8 pad20[4]; f32 camNear; f32 camFar; u8 pad2C[0x38]; f32 quat[4]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 unk90; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B; s16 cellW; s16 cellH; s16 width; s16 height; s16 unkA4; s16 unkA6; s16 grid[1]; } FmapMapData;
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; f32 blend; s16 target; u8 pad1A[6]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0x20]; f32 unk60[4]; f32 unk70[4]; f32 unk80[4]; f32 unk90[4]; u8 padA0[0x40]; f32 moveMatrix[4][4]; } FmapCamera;
extern FmapCamera FMAP_glb_camera;
extern FmapPlayerWork FMAP_glb_player;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_00534038(s32 handle);
extern s32 FMAP_ChkID(s16 id);
extern void *FMAP_getNpcData(s32 a0, s32 a1, s32 a2);
extern void func_00535010(f32 *dst, f32 *eye, f32 *at);
extern void func_00535298(f32 *eye, f32 *at);
extern B3dV3d D_0058DDE0;
/* code */
/* Camera mode 0 of the field map: follows the player or a target NPC and places the B3D camera. */
void func_005302E0(void)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapMapData *map;
    FmapNpc *npc;
    B3dCamera *camera;
    B3dV3d *pos;
    B3dV3d at;
    s32 kind;
    f32 dx;
    f32 dz;
    f32 dist;

    if (func_00534038(work->unk68) != 0) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    switch (map->unk11) {
    case 0:
        if (FMAP_glb_camera.target != -1) {
            npc = FMAP_getNpcData(-1, FMAP_glb_camera.target, -1);
            if (npc != NULL) {
                FMAP_glb_camera.unk20[0] = map->camOfs[0] + npc->pos[0];
                FMAP_glb_camera.unk20[1] = map->camOfs[1] + npc->pos[1];
                FMAP_glb_camera.unk20[2] = map->camOfs[2] + npc->pos[2];
                FMAP_glb_camera.unk20[3] = 1.0f;
                FMAP_glb_camera.unk30[0] = npc->pos[0];
                FMAP_glb_camera.unk30[1] = npc->pos[1];
                FMAP_glb_camera.unk30[2] = npc->pos[2];
                FMAP_glb_camera.unk30[3] = 1.0f;
                switch (FMAP_ChkID(FMAP_glb_camera.target)) {
                case 0:
                    FMAP_glb_camera.unk30[1] += 1.5f;
                    break;
                case 1:
                case 10:
                    FMAP_glb_camera.unk30[1] += 7.0f;
                    break;
                }
            }
        } else {
            FMAP_glb_camera.unk20[0] = map->camOfs[0] + FMAP_glb_player.pos[0];
            FMAP_glb_camera.unk20[1] = map->camOfs[1] + FMAP_glb_player.pos[1];
            FMAP_glb_camera.unk20[2] = map->camOfs[2] + FMAP_glb_player.pos[2];
            FMAP_glb_camera.unk20[3] = 1.0f;
            FMAP_glb_camera.unk30[0] = FMAP_glb_player.pos[0];
            FMAP_glb_camera.unk30[1] = FMAP_glb_player.pos[1];
            FMAP_glb_camera.unk30[2] = FMAP_glb_player.pos[2];
            FMAP_glb_camera.unk30[3] = 1.0f;
            npc = FMAP_getNpcData(-1, 0x44C, -1);
            kind = 2;
            if (npc == NULL) {
                npc = FMAP_getNpcData(-1, 1, -1);
                kind = 1;
                if (npc == NULL) {
                    kind = 3;
                }
            }
            switch (kind) {
            case 1:
                FMAP_glb_camera.unk30[1] += 1.5f;
                break;
            case 2:
                FMAP_glb_camera.unk30[1] += 7.0f;
                break;
            case 3:
                FMAP_glb_camera.unk30[1] += 1.5f;
                if (FMAP_glb_camera.unk30[1] < 8.3) {
                    FMAP_glb_camera.unk30[1] = 8.3f;
                }
                break;
            }
            if (FMAP_glb_camera.blend != 0.0) {
                FMAP_glb_camera.unk20[0] = FMAP_glb_camera.unk20[0] * (1.0 - FMAP_glb_camera.blend) + FMAP_glb_camera.unk80[0] * FMAP_glb_camera.blend;
                FMAP_glb_camera.unk20[1] = FMAP_glb_camera.unk20[1] * (1.0 - FMAP_glb_camera.blend) + FMAP_glb_camera.unk80[1] * FMAP_glb_camera.blend;
                FMAP_glb_camera.unk20[2] = FMAP_glb_camera.unk20[2] * (1.0 - FMAP_glb_camera.blend) + FMAP_glb_camera.unk80[2] * FMAP_glb_camera.blend;
                FMAP_glb_camera.unk20[3] = 1.0f;
                FMAP_glb_camera.unk30[0] = FMAP_glb_camera.unk30[0] * (1.0 - FMAP_glb_camera.blend) + FMAP_glb_camera.unk90[0] * FMAP_glb_camera.blend;
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] * (1.0 - FMAP_glb_camera.blend) + FMAP_glb_camera.unk90[1] * FMAP_glb_camera.blend;
                FMAP_glb_camera.unk30[2] = FMAP_glb_camera.unk30[2] * (1.0 - FMAP_glb_camera.blend) + FMAP_glb_camera.unk90[2] * FMAP_glb_camera.blend;
                FMAP_glb_camera.unk30[3] = 1.0f;
                FMAP_glb_camera.blend -= 0.1f;
                if (FMAP_glb_camera.blend < 0.0) {
                    FMAP_glb_camera.blend = 0.0f;
                }
            }
        }
        FMAP_glb_camera.moved = 1;
        if (work->camera[0] != -1) {
            camera = B3D_GetCamera(work->camera[0]);
            camera->unk34 = map->camNear;
            camera->unk38 = map->camFar;
            if (camera->unk34 > 1.0f) {
                camera->unk34 = 1.0f;
            }
            if (camera->unk54 >= camera->unk38) {
                camera->unk54 = camera->unk38 - 1.0f;
            }
            pos = &camera->matrix->pos;
            pos->x = FMAP_glb_camera.unk20[0];
            pos->y = FMAP_glb_camera.unk20[1];
            pos->z = FMAP_glb_camera.unk20[2];
            at.x = FMAP_glb_camera.unk30[0];
            at.y = FMAP_glb_camera.unk30[1];
            at.z = FMAP_glb_camera.unk30[2];
            B3D_SetMatrixLookAt(camera->matrix, &at, &D_0058DDE0);
        }
        break;
    case 1:
        FMAP_glb_camera.unk20[0] = map->camOfs[0];
        FMAP_glb_camera.unk20[1] = map->camOfs[1];
        FMAP_glb_camera.unk20[2] = map->camOfs[2];
        FMAP_glb_camera.unk20[3] = 1.0f;
        if (FMAP_glb_camera.target != -1) {
            npc = FMAP_getNpcData(-1, FMAP_glb_camera.target, -1);
            if (npc != NULL) {
                FMAP_glb_camera.unk30[0] = npc->pos[0];
                FMAP_glb_camera.unk30[1] = npc->pos[1];
                FMAP_glb_camera.unk30[2] = npc->pos[2];
                FMAP_glb_camera.unk30[3] = 1.0f;
                switch (FMAP_ChkID(FMAP_glb_camera.target)) {
                case 0:
                    FMAP_glb_camera.unk30[1] += 1.5f;
                    break;
                case 1:
                case 10:
                    FMAP_glb_camera.unk30[1] += 7.0f;
                    break;
                }
            }
        } else {
            FMAP_glb_camera.unk30[0] = FMAP_glb_player.pos[0];
            FMAP_glb_camera.unk30[1] = FMAP_glb_player.pos[1];
            FMAP_glb_camera.unk30[2] = FMAP_glb_player.pos[2];
            FMAP_glb_camera.unk30[3] = 1.0f;
            switch (map->type) {
            case 1:
                npc = FMAP_getNpcData(-1, 1, -1);
                kind = 1;
                if (npc == NULL) {
                    npc = FMAP_getNpcData(-1, 0x44C, -1);
                    if (npc != NULL) {
                        kind = 2;
                    }
                }
                break;
            case 2:
                npc = FMAP_getNpcData(-1, 0x44C, -1);
                kind = 2;
                if (npc == NULL) {
                    npc = FMAP_getNpcData(-1, 1, -1);
                    if (npc != NULL) {
                        kind = 1;
                    }
                }
                break;
            }
            if (npc != NULL) {
                switch (kind) {
                case 1:
                    FMAP_glb_camera.unk30[1] += 1.4f;
                    break;
                case 2:
                    FMAP_glb_camera.unk30[1] += 7.0f;
                    break;
                }
            }
        }
        func_00535010(FMAP_glb_camera.unk30, FMAP_glb_camera.unk20, FMAP_glb_camera.unk30);
        func_00535298(FMAP_glb_camera.unk20, FMAP_glb_camera.unk30);
        dx = FMAP_glb_camera.unk20[0] - FMAP_glb_camera.unk30[0];
        dz = FMAP_glb_camera.unk20[2] - FMAP_glb_camera.unk30[2];
        dist = dx * dx + dz * dz;
        switch (kind) {
        case 1:
            if (dist < 1.0f && dist != 0.0) {
                /* close enough: keep the height */
            } else if (dist < 9.0f && dist != 0.0) {
                dist = sqrt(dist);
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] - (dist - 1.0f) * 0.7 * 0.5;
            } else if (dist < 100.0f && dist != 0.0) {
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] - 0.7;
            } else if (dist < 225.0f && dist != 0.0) {
                dist = sqrt(dist);
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] - ((15.0f - dist) * 0.85 / 5.0 - 0.15);
            } else {
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] + 0.15;
            }
            break;
        case 2:
            if (dist < 25.0f && dist != 0.0) {
                /* close enough: keep the height */
            } else if (dist < 225.0f && dist != 0.0) {
                dist = sqrt(dist);
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] - (dist - 5.0f) * 4.5 / 10.0;
            } else {
                FMAP_glb_camera.unk30[1] = FMAP_glb_camera.unk30[1] - 4.5;
            }
            break;
        }
        FMAP_glb_camera.moved = 1;
        if (work->camera[0] != -1) {
            camera = B3D_GetCamera(work->camera[0]);
            camera->unk34 = map->camNear;
            camera->unk38 = map->camFar;
            if (camera->unk34 > 1.0f) {
                camera->unk34 = 1.0f;
            }
            if (camera->unk54 >= camera->unk38) {
                camera->unk54 = camera->unk38 - 1.0f;
            }
            pos = &camera->matrix->pos;
            pos->x = FMAP_glb_camera.unk20[0];
            pos->y = FMAP_glb_camera.unk20[1];
            pos->z = FMAP_glb_camera.unk20[2];
            at.x = FMAP_glb_camera.unk30[0];
            at.y = FMAP_glb_camera.unk30[1];
            at.z = FMAP_glb_camera.unk30[2];
            B3D_SetMatrixLookAt(camera->matrix, &at, &D_0058DDE0);
        }
        break;
    }
}
