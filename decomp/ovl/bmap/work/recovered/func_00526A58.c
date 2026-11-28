#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMsObj { u8 pad0[0x18]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; } FmapMsObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern s32 func_00521C80(f32 *in, void *obj, f32 *outY, u8 flags);
extern s32 func_005227C8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags);
extern f32 D_00587770[4];
extern u8 D_00587F2F;
extern s16 func_00537E60(void);
extern s32 func_0052FD20(void);
extern void func_005269E8(s16 msNo);
extern void func_00526A30(s16 msNo);
extern f32 FMAP_getHoukouKeyVector(s32 mode, f32 *vec, f32 rate, f32 speedX, f32 speedZ);
extern void FMAP_MoveVectorCamera_calc(void);
extern void FMAP_MoveVectorCamera(f32 *in, f32 *out);
extern f32 func_00527DE8(f32 *from, f32 *to);
extern f32 func_00528010(f32 cur, f32 target, f32 rate);
extern void FMAP_CameraMode(s32 mode);
/* code */
/* Per-frame player movement on the field map: walking with the stick, climbing/landing states and syncing the MS object. */
void func_00526A58(s16 mode)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMsObj *obj;
    s16 msNo;
    f32 vec[4];
    f32 groundY;
    f32 oldX, oldY, oldZ;
    f32 speed;
    f32 len;
    f32 angle;
    f32 dx, dz;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work == NULL) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    if (map == NULL) {
        return;
    }
    work->moveDistance = 0.0f;
    msNo = func_00537E60();
    obj = (FmapMsObj *)func_0052A270(map->unk88, -1, msNo, -1, -1);
    if (obj != NULL && (obj->flags & 0x20E)) {
        FMAP_glb_player.pos[0] = obj->pos[0];
        FMAP_glb_player.pos[1] = obj->pos[1];
        FMAP_glb_player.pos[2] = obj->pos[2];
        FMAP_glb_player.rot[0] = obj->rot[0];
        FMAP_glb_player.rot[1] = obj->rot[1];
        FMAP_glb_player.rot[2] = obj->rot[2];
        obj->flags &= ~0x200;
        return;
    }
    if (D_00587F2F & 2) {
        return;
    }

    switch ((s16)FMAP_glb_player.movementState) {
    case 1:
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
            if (FMAP_glb_player.pos[1] < groundY) {
                FMAP_glb_player.pos[1] += 1.0f;
                if (groundY < FMAP_glb_player.pos[1]) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            } else if (groundY < FMAP_glb_player.pos[1]) {
                FMAP_glb_player.pos[1] -= 1.0f;
                if (FMAP_glb_player.pos[1] < groundY) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            }
            if (FMAP_glb_player.pos[1] == groundY) {
                func_005269E8(msNo);
                FMAP_glb_player.movementState = 2;
            }
        }
        break;
    case 2:
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 4) != 0) {
            FMAP_glb_player.pos[1] = groundY;
        }
        func_005269E8(msNo);
        oldY = FMAP_glb_player.pos[1];
        oldX = FMAP_glb_player.pos[0];
        oldZ = FMAP_glb_player.pos[2];
        if (mode != 1) {
            __asm__ volatile ("" : : : "memory");
            if (msNo < 0x2E6) {
                if (msNo >= 0x2E4) {
                    speed = 2.9622855f;
                }
            }
            len = FMAP_getHoukouKeyVector(0, vec, 1.4811428f, speed, speed);
            if (len > 0.0) {
                if (FMAP_glb_player.stickLatch != 1) {
                    FMAP_MoveVectorCamera_calc();
                }
                FMAP_MoveVectorCamera(vec, vec);
                func_005227C8(FMAP_glb_player.pos, vec, FMAP_glb_player.pos, (f32 *)obj, 4);
                angle = func_00527DE8(D_00587770, vec);
                FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], angle, len / speed * 0.25f * 3.141592653589793);
            }
            if (*(s8 *)&work->unkF5 != 0 && FMAP_glb_player.unk4 == 0) {
                dx = FMAP_glb_player.pos[0] - work->unkF8;
                dz = FMAP_glb_player.pos[2] - work->unkFC;
                if (work->unk100 * work->unk100 < dx * dx + dz * dz) {
                    FMAP_glb_player.pos[1] = oldY;
                    FMAP_glb_player.pos[0] = oldX;
                    FMAP_glb_player.pos[2] = oldZ;
                    work->unk48[0] = 0x1287;
                    work->unk18 |= 2;
                }
            }
        }
        oldX = FMAP_glb_player.pos[0] - oldX;
        oldZ = FMAP_glb_player.pos[2] - oldZ;
        work->moveDistance = sqrt(oldX * oldX + oldZ * oldZ);
        if (work->moveDistance < 0.001) {
            work->moveDistance = 0.0f;
        }
        if (sys_padTrig[0] & 0x40) {
            work->unk18 |= 4;
            switch (GLB_DATA->unkB8F & 0x7F) {
            case 2:
                work->unk40[0] = 0x12BB;
                break;
            case 1:
                work->unk48[0] = 0x12BC;
                break;
            }
        }
        if (sys_padTrig[0] & 0x20) {
            work->unk18 |= 4;
            if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 8) != 0) {
                work->unk40[0] = 0x12B9;
            } else {
                work->unk48[0] = 0x12BA;
            }
        }
        break;
    case 3:
        func_00526A30(msNo);
        FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], 0.0f, 0.083f);
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
            if (FMAP_glb_player.pos[1] < groundY) {
                FMAP_glb_player.pos[1] += 1.0f;
                if (groundY < FMAP_glb_player.pos[1]) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            } else if (groundY < FMAP_glb_player.pos[1]) {
                FMAP_glb_player.pos[1] -= 1.0f;
                if (FMAP_glb_player.pos[1] < groundY) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            }
            if (mode != 1 && (sys_padTrig[0] & 0x40)) {
                FMAP_glb_player.movementState = 2;
            }
            if (func_0052FD20() != 0 && FMAP_glb_player.pos[1] == groundY) {
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[0] = FMAP_glb_player.pos[0];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[1] = FMAP_glb_player.pos[1];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[2] = FMAP_glb_player.pos[2];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[0] = FMAP_glb_player.rot[0];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[1] = FMAP_glb_player.rot[1];
                ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[2] = FMAP_glb_player.rot[2];
                FMAP_glb_player.movementState = 4;
            }
        }
        break;
    case 4:
        func_00526A30(msNo);
        if (func_00521C80(FMAP_glb_player.pos, obj, &groundY, 10) != 0) {
            if (FMAP_glb_player.pos[1] < groundY) {
                FMAP_glb_player.pos[1] += 1.0f;
                if (groundY < FMAP_glb_player.pos[1]) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            } else if (groundY < FMAP_glb_player.pos[1]) {
                FMAP_glb_player.pos[1] -= 1.0f;
                if (FMAP_glb_player.pos[1] < groundY) {
                    FMAP_glb_player.pos[1] = groundY;
                }
            }
            if (mode != 1 && (sys_padTrig[0] & 0x40)) {
                FMAP_glb_player.movementState = 1;
            }
        }
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[0] = FMAP_glb_player.pos[0];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[1] = FMAP_glb_player.pos[1];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk22594)[2] = FMAP_glb_player.pos[2];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[0] = FMAP_glb_player.rot[0];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[1] = FMAP_glb_player.rot[1];
        ((f32 *)((GlbData *)GLB_GetFixedData())->unk225A0)[2] = FMAP_glb_player.rot[2];
        break;
    case 5:
        FMAP_glb_player.rot[0] = func_00528010(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], 1.57f, 0.083f);
        FMAP_glb_player.pos[1] += 0.1f;
        FMAP_glb_player.pos[0] += 0.5f;
        if (FMAP_glb_player.pos[1] >= 45.0f) {
            FMAP_CameraMode(-1);
            FMAP_glb_player.movementState = 6;
        }
        break;
    case 6:
        FMAP_glb_player.rot[0] = func_00528010(FMAP_glb_player.rot[0], -0.785f, 0.008f);
        FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], 1.57f, 0.083f);
        FMAP_glb_player.pos[0] += 1.0f;
        FMAP_glb_player.pos[1] += 1.0f;
        if (FMAP_glb_player.pos[1] >= 100.0f) {
            FMAP_glb_player.movementState = 6;
        }
        break;
    }

    if (obj != NULL) {
        obj->pos[0] = FMAP_glb_player.pos[0];
        obj->pos[1] = FMAP_glb_player.pos[1];
        obj->pos[2] = FMAP_glb_player.pos[2];
        obj->rot[0] = FMAP_glb_player.rot[0];
        obj->rot[1] = FMAP_glb_player.rot[1];
        obj->rot[2] = FMAP_glb_player.rot[2];
    }
}
