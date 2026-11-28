#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[4]; s16 unk90; u8 pad92[2]; f32 unk94; u8 pad98[0xA]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapPlayerWork { u8 pad0[2]; u16 unk2; s16 unk4; s16 unk6; s16 unk8; s16 unkA; u8 padC[4]; s16 unk10; u8 pad12[0xE]; f32 pos[4]; f32 rot[4]; } FmapPlayerWork;
extern FmapPlayerWork FMAP_glb_player;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapMsObj { u8 pad0[6]; s16 id; u8 pad8[0x10]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; s16 unk3E; u8 pad40[0x16]; s16 unk56; s16 unk58; s16 unk5A; s16 unk5C; u8 pad5E[6]; f32 unk64; f32 unk68; f32 unk6C; f32 unk70; f32 unk74; f32 unk78; void *unk7C; } FmapMsObj;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern s32 func_0052A270(s32 data, s32 a1, s16 msNo, s32 a3, s32 a4);
extern s32 func_005227C8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags);
extern f32 D_00587770[4];
extern u8 D_00587F2F;
extern f32 FMAP_getHoukouKeyVector(s32 mode, f32 *vec, f32 rate, f32 speedX, f32 speedZ);
extern void FMAP_MoveVectorCamera_calc(void);
extern void FMAP_MoveVectorCamera(f32 *in, f32 *out);
extern f32 func_00527DE8(f32 *from, f32 *to);
extern f32 func_00528010(f32 cur, f32 target, f32 rate);
extern void func_00526A58(s16 mode);
extern s32 FMAP_ChkID(s16 id);
extern s16 func_0052E240(s16 id, s32 kind);
extern s16 FMAP_AnHandleSerch(s16 anim);
extern void func_00525740(void);
extern void func_005256F8(void);
extern u8 D_00587780[];
extern u8 D_00587798[];
extern u8 D_005877B0[];
extern u8 D_005877C8[];
/* code */
/* Per-frame player movement on the field map in MS form: walking with the stick, then picking the idle/walk/run animation of the player's MS object. */
void func_005272D0(s16 mode)
{
    FmapTaskWork *work;
    FmapMapData *map;
    FmapMsObj *obj;
    s16 msNo;
    s32 motion;
    s16 anim;
    s16 handle;
    s16 tmp;
    f32 vec[4];
    f32 oldX, oldY, oldZ;
    f32 rate, speedMax, runSpeed, walkAnimSpeed, runAnimSpeed;
    f32 len;
    f32 angle;
    f32 diff;
    f32 dx, dz;
    void *motionData;

    work = (FmapTaskWork *)FMAP_glb_task_info->state;
    if (work == NULL) {
        return;
    }
    map = FMAP_maddress(work->unk68);
    if (map == NULL) {
        return;
    }
    switch (map->type) {
    case 0:
        if (GLB_DATA->unkB8F & 0x80) {
            func_00526A58(mode);
            return;
        }
        msNo = 0x44C;
        break;
    case 1:
        msNo = 1;
        break;
    case 2:
        msNo = 0x44C;
        break;
    }
    work->unk7C = 0.0f;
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

    len = 0.0f;
    oldY = FMAP_glb_player.pos[1];
    oldX = FMAP_glb_player.pos[0];
    oldZ = FMAP_glb_player.pos[2];
    if (mode != 1) {
        if (msNo != 1) {
            if (msNo == 0x44C) {
                rate = 0.14634146f;
                speedMax = 1.4811428f;
                runSpeed = 0.54678184f;
                walkAnimSpeed = 6.8f;
                runAnimSpeed = 22.0f;
            }
        } else {
            rate = 0.06967742f;
            speedMax = 0.18f;
            runSpeed = 0.12483871f;
            walkAnimSpeed = 1.9f;
            runAnimSpeed = 3.0f;
        }
        if (work->unk90 != -1 && work->unk94 != -4.0f) {
            diff = FMAP_glb_player.rot[1] - work->unk94;
            while (diff > 3.141592653589793) {
                diff -= 6.283185307179586;
            }
            while (diff < -3.141592653589793) {
                diff += 6.283185307179586;
            }
            if (diff < 0.0) {
                diff = -diff;
            }
            if (diff >= 2.792526803190927) {
                work->unk90 = -1;
                work->unk94 = -4.0f;
            }
        }
        len = FMAP_getHoukouKeyVector(0, vec, rate, speedMax, runSpeed);
        if (len > 0.0) {
            if (FMAP_glb_player.unkA != 1) {
                FMAP_MoveVectorCamera_calc();
            }
            FMAP_MoveVectorCamera(vec, vec);
            func_005227C8(FMAP_glb_player.pos, vec, FMAP_glb_player.pos, (f32 *)obj, 3);
            angle = func_00527DE8(D_00587770, vec);
            FMAP_glb_player.rot[1] = func_00528010(FMAP_glb_player.rot[1], angle, len / speedMax * 0.25f * 3.141592653589793);
        }
        if (work->unkF5 != 0 && FMAP_glb_player.unk4 == 0) {
            dx = FMAP_glb_player.pos[0] - work->unkF8;
            dz = FMAP_glb_player.pos[2] - work->unkFC;
            if (work->unk100 * work->unk100 < dx * dx + dz * dz) {
                FMAP_glb_player.pos[1] = oldY;
                FMAP_glb_player.pos[0] = oldX;
                FMAP_glb_player.pos[2] = oldZ;
                work->unk48[0] = 0x1287;
                len = 0.0f;
                work->unk18 |= 2;
            }
        }
    }
    /* distance walked this frame (the old position variables are reused for the delta) */
    oldX = FMAP_glb_player.pos[0] - oldX;
    oldZ = FMAP_glb_player.pos[2] - oldZ;
    work->unk7C = sqrt(oldX * oldX + oldZ * oldZ);
    if (work->unk7C < 0.001) {
        work->unk7C = 0.0f;
    }
    if (obj == NULL) {
        return;
    }
    obj->pos[0] = FMAP_glb_player.pos[0];
    obj->pos[1] = FMAP_glb_player.pos[1];
    obj->pos[2] = FMAP_glb_player.pos[2];
    obj->rot[0] = FMAP_glb_player.rot[0];
    obj->rot[1] = FMAP_glb_player.rot[1];
    obj->rot[2] = FMAP_glb_player.rot[2];

    if (runSpeed < len) {
        motion = 2;
    } else if (len > 0.0f) {
        motion = 1;
    } else {
        motion = 0;
    }
    if (FMAP_glb_player.unk8 != (s16)motion) {
        anim = -1;
        switch (FMAP_ChkID(obj->id)) {
        case 0:
            switch (motion) {
            case 0:
                motionData = NULL;
                anim = func_0052E240(obj->id, 2);
                break;
            case 1:
                anim = func_0052E240(obj->id, 8);
                motionData = D_00587780;
                break;
            case 2:
                anim = func_0052E240(obj->id, 9);
                motionData = D_00587798;
                break;
            }
            break;
        case 1:
            switch (motion) {
            case 0:
                if (obj->unk3E != -1) {
                    anim = obj->unk3E;
                } else {
                    anim = func_0052E240(obj->id, 1);
                }
                func_00525740();
                motionData = NULL;
                break;
            case 1:
                anim = func_0052E240(obj->id, 9);
                func_00525740();
                motionData = D_005877B0;
                break;
            case 2:
                switch (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[0]].unk0].unk52[5]) {
                case 0x31:
                case 0x37:
                case 0x3D:
                case 0x3E:
                case 0x3F:
                    motionData = NULL;
                    anim = func_0052E240(obj->id, 0xB);
                    func_005256F8();
                    break;
                default:
                    anim = func_0052E240(obj->id, 0xA);
                    motionData = D_005877C8;
                    break;
                }
                break;
            }
            break;
        }
        if (anim != -1) {
            handle = FMAP_AnHandleSerch(anim);
            if (handle != -1) {
                if (obj->unk56 != -1 && obj->unk5A != -1 && obj->unk56 == anim) {
                    /* going back to the previous animation: swap the two blend slots */
                    obj->unk7C = motionData;
                    obj->unk56 = obj->unk5A;
                    obj->unk5A = anim;
                    tmp = obj->unk58;
                    obj->unk58 = obj->unk5C;
                    obj->unk5C = tmp;
                    tmp = obj->unk64;
                    obj->unk64 = obj->unk6C;
                    obj->unk6C = tmp;
                    tmp = obj->unk68;
                    obj->unk68 = obj->unk70;
                    obj->unk70 = tmp;
                    obj->unk74 = 0.2f;
                    obj->unk78 = 0.2f - obj->unk78;
                } else {
                    obj->unk5C = handle;
                    obj->unk7C = motionData;
                    obj->unk5A = anim;
                    obj->unk70 = 1.0f;
                    obj->unk6C = 0.0f;
                    switch (GLB_DATA->unk1DA8[GLB_DATA->unkB90[GLB_DATA->unkB89[0]].unk0].unk52[5]) {
                    case 0x31:
                    case 0x37:
                    case 0x3D:
                    case 0x3E:
                    case 0x3F:
                        break;
                    default:
                        if (obj->unk58 != -1) {
                            obj->unk6C = B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) * obj->unk64
                                         / B3D_GetAnimationDuration(obj->unk58 & 0x7FFF);
                            while (B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) < obj->unk6C) {
                                obj->unk6C -= B3D_GetAnimationDuration(obj->unk5C & 0x7FFF);
                            }
                        }
                        break;
                    }
                    obj->unk78 = 0.0f;
                    obj->unk74 = 0.2f;
                }
            }
        }
    }
    FMAP_glb_player.unk8 = motion;
    if (len > 0.0f) {
        if (obj->unk5C != -1) {
            switch (FMAP_glb_player.unk8) {
            case 0:
                obj->unk70 = 1.0f;
                break;
            case 1:
                obj->unk70 = len * 30.0f * B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) / walkAnimSpeed;
                break;
            case 2:
                obj->unk70 = len * 30.0f * B3D_GetAnimationDuration(obj->unk5C & 0x7FFF) / runAnimSpeed;
                break;
            }
        } else if (obj->unk58 != -1) {
            switch (FMAP_glb_player.unk8) {
            case 0:
                obj->unk68 = 1.0f;
                break;
            case 1:
                obj->unk68 = len * 30.0f * B3D_GetAnimationDuration(obj->unk58 & 0x7FFF) / walkAnimSpeed;
                break;
            case 2:
                obj->unk68 = len * 30.0f * B3D_GetAnimationDuration(obj->unk58 & 0x7FFF) / runAnimSpeed;
                break;
            }
        }
    }
}
