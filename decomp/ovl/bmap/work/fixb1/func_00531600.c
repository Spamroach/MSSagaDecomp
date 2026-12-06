#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u16 unk2; s16 unk4; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; union { s16 unk40[4]; struct { s16 pad40[2]; s16 unk44[2]; }; }; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; f32 unk6C; f32 unk70; f32 unk74; s16 unk78; u8 pad7A[2]; union { s32 unk7C; f32 moveDistance; }; s32 unk80; s32 unk84; f32 unk88; s16 unk8C; s16 unk8E; s16 unk90; u8 pad92[2]; f32 unk94; s16 unk98; s16 unk9A[4]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; s16 unkF2; s8 unkF4; u8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; s16 unk106; s32 unk108; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0xC]; s32 dataSize; s8 type; s8 unk11; u8 pad12[2]; f32 camOfs[3]; u8 pad20[4]; f32 camNear; f32 camFar; u8 pad2C[0x38]; f32 quat[4]; f32 unk74; f32 unk78; u8 pad7C[4]; s32 mdlList; s32 hitList; s32 unk88; s32 unk8C; s32 unk90; u8 pad94[4]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B; s16 cellW; s16 cellH; s16 width; s16 height; s16 unkA4; s16 unkA6; s16 grid[1]; } FmapMapData;
typedef struct FmapPlayerWork { u16 unk0; u16 movementState; s16 unk4; s16 unk6; s16 unk8; s16 stickLatch; s16 stickX; s16 stickY; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; f32 unk40; } FmapPlayerWork;
typedef struct FmapCamera { u8 mode; u8 moved; s16 angle; u8 pad4[4]; s16 dist; u8 padA[2]; f32 speed; f32 fov; f32 blend; s16 target; u8 pad1A[6]; f32 unk20[4]; f32 unk30[4]; u8 pad40[0x20]; f32 unk60[4]; f32 unk70[4]; f32 unk80[4]; f32 unk90[4]; u8 padA0[0x40]; f32 moveMatrix[4][4]; } FmapCamera;
typedef struct FmapStartPoint { s16 id; u16 flags; f32 pos[3]; f32 rot[3]; u8 pad1C[4]; } FmapStartPoint;
extern FmapPlayerWork FMAP_glb_player;
extern FmapCamera FMAP_glb_camera;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern const s16 FMAP_glb_map2fileId[];
extern s16 FMAP_glb_MapBuff[4];
extern u16 D_00587F34;
extern s8 D_00587F2E;
extern s16 D_00587F2C;
extern s16 D_00630BF0[];
extern f32 D_00587F50[3];
extern f32 D_00630BE0;
extern f32 D_00630BE4;
extern f32 D_00630BE8;
extern f32 D_00630BEC;
extern f32 D_006592C0[4][4];
extern void func_00525EC8(void);
extern void func_0052FD90(void);
extern s32 func_00534DA0(void);
extern s32 func_00532750(void);
extern void FMAP_effect_init(void);
extern void func_00534E18(void);
extern void FMAP_CreateObj(s16 msNo);
extern s16 func_00537E60(void);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern FmapGatePoint *func_0052A3B8(s32 handle, s32 gate, s32 id);
extern void func_0052F780(s16 objNo, s32 arg1);
extern void func_0052F6F8(void);
extern s32 func_0052FD20(void);
extern void func_00529F98(s16 mode);
extern void func_00538AD0(void);
extern void sceVu0RotMatrixY(f32 m0[4][4], f32 m1[4][4], f32 ry);
extern void sceVu0MulMatrix(f32 m0[4][4], f32 m1[4][4], f32 m2[4][4]);
extern void func_0052FDC8(s16 mapNo);
extern void func_005272D0(s16 mode);
extern void func_00530258(void);
extern s32 func_0052DDE0(void);
extern void func_0052DD68(void);
extern void func_00538E78(void);
extern void FMAP_effect_task(void);
extern s32 func_00521C80(f32 *in, void *obj, f32 *outY, u8 flags);
extern s32 MEFFECT_SozaiGetStat(s32 sozai);
extern s32 func_0052AE28(s16 id, s16 msNo);
extern void func_00523820(void);
extern void func_0052B798(s16 msNo);
extern void func_0052AF58(void);
extern void func_00523BF8(void);
extern void func_00523C68(s16 mode);
extern void func_00520C78(s32 arg0, s32 arg1);
extern void FMAP_effect_close(void);
extern void func_0052FCA0(s32 arg0);
extern void GM_EndFGMap(void);
extern void GM_EndDGMap(void);
extern s32 FMAP_DISC_ReadCancelIsEnd(void);
extern s32 MEFFECT_GetStat(void);
extern void func_00532F68(void);
extern void func_00533CF0(s32 handle);
extern void func_00533BE8(void);
extern void func_00533E18(void);
/* code */
/* Field map main task: loads the map file, places the player and objects, runs the map each frame
 * and tears everything down when the map is left. */
void func_00531600(Task *task)
{
    FmapTaskWork *work = (FmapTaskWork *)FMAP_glb_task_info->state;
    FmapMapData *map = FMAP_maddress(work->unk68);
    FmapStartPoint *start;
    FmapGatePoint *gate;
    FmapMsObj *obj;
    B3dLightSlot *light;
    u8 *src;
    u8 *dst;
    s32 size;
    s16 readId;
    s16 i;
    f32 angleY;
    f32 groundY;
    f32 rotMatrix[4][4];

    D_00587F2E = 0;
    func_00525EC8();
again:
    switch (work->state) {
    case 1:
        func_0052FD90();
        work->state = 2;
        work->unk2 = FMAP_glb_map2fileId[(s16)D_00587F34];
        work->unkF4 = 0;
        FMAP_glb_camera.target = -1;
        FMAP_glb_camera.mode = 0;
        FMAP_glb_camera.speed = 1.0f;
        FMAP_glb_camera.angle = 0;
        FMAP_glb_camera.blend = 0.0f;
        FMAP_glb_camera.moved = 0;
        EvtSetHensu(0x1F, 0);
        goto again;
    case 2:
        if (func_00534DA0() == 0) {
            return;
        }
        readId = ((s32 (*)(u16, u8, u32))FMAP_DISC_RegistReadFile)(work->unk2, 4, 0xFFFFFFFF);
        if (readId < 0) {
            if (readId >= -2) {
                return;
            }
        }
        work->unk4 = readId;
        work->state = 3;
        goto again;
    case 3:
        if (DISC_ReadEndChk(work->unk4) != 1) {
            break;
        }
        FIFO_LockMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk2)));
        work->state = 4;
        goto again;
    case 4:
        work->moveDistance = 0.0f;
        map = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(work->unk2)));
        D_00630BE0 = map->cellW * map->width;
        D_00630BE4 = map->cellH * map->height;
        D_00630BE8 = D_00630BE0 * 0.5f;
        D_00630BEC = D_00630BE4 * 0.5f;
        size = map->dataSize;
        src = (u8 *)map;
        work->unk68 = func_00533BF0(size, work->unk6);
        dst = (u8 *)FMAP_maddress(work->unk68);
        for (i = 0; i < size; i++) {
            *dst++ = *src++;
        }
        map = FMAP_maddress(work->unk68);
        FIFO_UnLockMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk2)));
        FIFO_OpenMemory(FIFO_GetHandle(DISC_GetFifoId(work->unk2)));
        func_00532750();
        FMAP_effect_init();
        for (i = 0; i < 4; i++) {
            FMAP_glb_MapBuff[i] = -1;
        }
        light = B3D_GetLight(work->unk5C[0]);
        light->unk8 = work->unk58[0];
        B3D_QuatConvertToMatrix((B3dMatrix *)light->unk14, map->quat[0], map->quat[1], map->quat[2], map->quat[3]);
        B3D_MatrixUpdate((B3dMatrix *)light->unk14);
        func_00534E18();
        if (FMAP_glb_player.unk6 != -1) {
            start = (FmapStartPoint *)((s32)&map->grid[map->width * map->height] + 3 & ~3U);
            for (i = 0; i < map->objNum; i++, start++) {
                if (FMAP_glb_player.unk6 == -2 || start->id == FMAP_glb_player.unk6) {
                    if (!(start->flags & 1)) {
                        /* both branches are the same in the original */
                        if (start->flags & 4) {
                            FMAP_glb_player.rot[0] = start->rot[0];
                            FMAP_glb_player.rot[1] = start->rot[1];
                        } else {
                            FMAP_glb_player.rot[0] = start->rot[0];
                            FMAP_glb_player.rot[1] = start->rot[1];
                        }
                        FMAP_glb_player.rot[2] = start->rot[2];
                    }
                    if (!(start->flags & 2)) {
                        FMAP_glb_player.pos[0] = start->pos[0];
                        FMAP_glb_player.pos[1] = start->pos[1];
                        FMAP_glb_player.pos[2] = start->pos[2];
                    }
                    break;
                }
            }
            if (i >= map->objNum) {
                FMAP_glb_player.pos[0] = FMAP_glb_player.pos[1] = FMAP_glb_player.pos[2] = FMAP_glb_player.rot[0] = FMAP_glb_player.rot[1] = FMAP_glb_player.rot[2] = 0.0f;
            }
        }
        switch (map->type) {
        case 0:
            FMAP_glb_player.stickLatch = 0;
            switch (GLB_DATA->unkB8F) {
            case 0:
                FMAP_CreateObj(0x44C);
                FMAP_glb_player.unk10 = 0x44C;
                break;
            case 1:
            case 2:
                FMAP_CreateObj(0x44C);
                FMAP_glb_player.unk10 = 0x44C;
                FMAP_CreateObj(func_00537E60());
                obj = (FmapMsObj *)func_0052A270(map->unk88, -1, func_00537E60(), -1, -1);
                if (obj != NULL) {
                    obj->pos[0] = SL_FIELD_POS->playerPos[0];
                    obj->pos[1] = SL_FIELD_POS->playerPos[1];
                    obj->pos[2] = SL_FIELD_POS->playerPos[2];
                    obj->rot[0] = SL_FIELD_POS->playerRot[0];
                    obj->rot[1] = SL_FIELD_POS->playerRot[1];
                    obj->rot[2] = SL_FIELD_POS->playerRot[2];
                }
                FMAP_glb_player.movementState = 4;
                break;
            case 0x81:
            case 0x82:
                FMAP_glb_player.unk10 = func_00537E60();
                FMAP_CreateObj(func_00537E60());
                obj = (FmapMsObj *)func_0052A270(map->unk88, -1, func_00537E60(), -1, -1);
                if (obj != NULL) {
                    obj->pos[0] = SL_FIELD_POS->playerPos[0];
                    obj->pos[1] = SL_FIELD_POS->playerPos[1];
                    obj->pos[2] = SL_FIELD_POS->playerPos[2];
                    obj->rot[0] = SL_FIELD_POS->playerRot[0];
                    obj->rot[1] = SL_FIELD_POS->playerRot[1];
                    obj->rot[2] = SL_FIELD_POS->playerRot[2];
                }
                FMAP_glb_player.pos[0] = SL_FIELD_POS->playerPos[0];
                FMAP_glb_player.pos[1] = SL_FIELD_POS->playerPos[1];
                FMAP_glb_player.pos[2] = SL_FIELD_POS->playerPos[2];
                FMAP_glb_player.rot[0] = SL_FIELD_POS->playerRot[0];
                FMAP_glb_player.rot[1] = SL_FIELD_POS->playerRot[1];
                FMAP_glb_player.rot[2] = SL_FIELD_POS->playerRot[2];
                FMAP_glb_player.movementState = 2;
                break;
            }
            break;
        case 1:
            FMAP_glb_player.unk10 = 1;
            break;
        case 2:
            FMAP_glb_player.unk10 = 0x44C;
            break;
        }
        work->state = 5;
    case 5:
        if (func_00534DA0() == 0) {
            break;
        }
        if (map->unkA4 > 0) {
            func_0052F780(0, map->unkA4 + 0x43CB);
        }
        if (map->unkA6 > 0) {
            func_0052F780(1, map->unkA6 + 0x43CB);
        }
        work->state = 6;
    case 6:
        work->flags |= 0x80;
        func_0052F6F8();
        work->flags &= 0x7F;
        if (func_0052FD20() == 0) {
            break;
        }
        func_00529F98(1);
        if (FMAP_glb_player.unk6 >= 0) {
            gate = func_0052A3B8(map->unk88, FMAP_glb_player.unk6, -1);
            if (gate != NULL) {
                FMAP_glb_player.pos[0] = gate->pos[0];
                FMAP_glb_player.pos[1] = gate->pos[1];
                FMAP_glb_player.pos[2] = gate->pos[2];
                FMAP_glb_player.rot[0] = gate->rotX;
                FMAP_glb_player.rot[1] = gate->rotY;
                FMAP_glb_player.rot[2] = gate->rotZ;
                obj = (FmapMsObj *)func_0052A270(map->unk88, -1, FMAP_glb_player.unk10, -1, -1);
                if (obj != NULL) {
                    obj->pos[0] = gate->pos[0];
                    obj->pos[1] = gate->pos[1];
                    obj->pos[2] = gate->pos[2];
                    obj->rot[0] = gate->rotX;
                    obj->rot[1] = gate->rotY;
                    obj->rot[2] = gate->rotZ;
                }
            }
        }
        for (i = 0; i < D_00587F2C; i++) {
            FMAP_CreateObj(D_00630BF0[i]);
            D_00630BF0[i] = -1;
        }
        D_00587F2C = 0;
        func_00538AD0();
        if (FMAP_glb_player.stickLatch == 1) {
            angleY = FMAP_glb_player.rot[1] - FMAP_glb_player.unk40;
            while (angleY > 3.141592653589793) {
                angleY -= 6.283185307179586;
            }
            while (angleY < -3.141592653589793) {
                angleY += 6.283185307179586;
            }
            sceVu0UnitMatrix(rotMatrix);
            sceVu0RotMatrixY(rotMatrix, rotMatrix, angleY);
            sceVu0MulMatrix(D_006592C0, D_006592C0, rotMatrix);
        }
        work->state = 7;
        break;
    case 7:
        /* called without a prototype in the original: the map handle is passed as a full word */
        ((void (*)(s32))func_0052FDC8)(work->unk68);
        func_0052F6F8();
        func_00529F98(1);
        func_005272D0(1);
        ((void (*)(s32))func_00530258)(1);
        func_0052DDE0();
        func_0052DD68();
        func_00538E78();
        FMAP_effect_task();
        if (map->type == 0) {
            switch (GLB_DATA->unkB8F) {
            case 0x81:
            case 0x82:
                if (func_00521C80(D_00587F50, 0, &groundY, 4) != 0) {
                    D_00587F50[1] = groundY;
                }
                break;
            }
        }
        if (func_0052FD20() == 0 || MEFFECT_SozaiGetStat(-1) == 0 || SNDDRV_ReadAdxDataEndChk() == 0) {
            break;
        }
        if (FMAP_glb_player.unk6 != -1) {
            switch (FMAP_maddress(work->unk68)->type) {
            case 0:
            case 2:
                func_0052AE28(FMAP_glb_player.unk6, 0x44C);
                break;
            case 1:
                func_0052AE28(FMAP_glb_player.unk6, 1);
                break;
            }
        }
        work->flags |= 1;
        func_00523820();
        func_0052B798(-1);
        ((void (*)(s32))func_0052AF58)(1);
        work->state = 9;
        break;
    case 9:
        if (work->flags & 4) {
            work->flags &= ~4;
            work->state = 10;
            goto again;
        }
        func_00523BF8();
        work->unkC = sys_pad[0];
        work->unk10 = sys_padTrig[0];
        ((void (*)(s32))func_0052FDC8)(work->unk68);
        func_0052F6F8();
        if (work->flags & 1) {
            func_00529F98(1);
            ((void (*)(s32))func_0052AF58)(1);
            func_005272D0(1);
            ((void (*)(s32))func_00530258)(1);
            func_00523C68(1);
        } else {
            func_00529F98(0);
            ((void (*)(s32))func_0052AF58)(0);
            func_005272D0(0);
            ((void (*)(s32))func_00530258)(0);
            func_00523C68(0);
            func_00520C78(0, 0);
        }
        func_0052DDE0();
        func_0052DD68();
        func_00538E78();
        FMAP_effect_task();
        break;
    case 10:
        FMAP_glb_player.stickLatch = 1;
        FMAP_glb_player.unk40 = FMAP_glb_player.rot[1];
        work->state = 11;
    case 11:
        FMAP_effect_close();
        func_0052FCA0(0);
        func_00534BE0();
        if (work->unkF4 == 1) {
            GM_EndFGMap();
        } else if (work->unkF4 == 2) {
            GM_EndDGMap();
        }
        work->state = 12;
        SNDDRV_AllStopADXSE();
    case 12:
        func_0052F6F8();
        if (func_0052DDE0() == 0 && func_0052FD20() != 0 && FMAP_DISC_ReadCancelIsEnd() != 0
            && func_00534DA0() != 0 && MEFFECT_GetStat() == 0 && SNDDRV_EndChkAllStopADXSE() != 0) {
            func_00532F68();
            func_00533CF0(work->unk6);
            func_00533BE8();
            SNDDRV_DelAdxData_All();
            work->state = 0xFF;
            SYS_DelTask(FMAP_glb_task_info);
            FMAP_glb_task_info = NULL;
            return;
        }
        break;
    case 0:
    case 8:
        break;
    }
    func_00533E18();
}
