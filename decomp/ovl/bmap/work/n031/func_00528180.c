#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapTaskWork { u8 state; u8 flags; u8 pad2[4]; s16 unk6; s16 unk8; u8 padA[2]; s32 unkC; s32 unk10; u8 pad14[4]; u8 unk18; u8 pad19[3]; s16 unk1C; u8 pad1E[0x22]; s16 unk40[4]; s16 unk48[4]; u8 pad50[4]; s32 camera[1]; s32 unk58[1]; s32 unk5C[3]; s32 unk68; s32 unk6C; f32 unk70; s32 unk74; s16 unk78; u8 pad7A[2]; f32 unk7C; s32 unk80; s32 unk84; s32 unk88; u8 pad8C[4]; s16 unk90; u8 pad92[2]; f32 unk94; u8 pad98[0xA]; s16 unkA2[10]; s16 unkB6[10]; s16 unkCA[10]; s16 unkDE[10]; u8 padF2[3]; s8 unkF5; s16 unkF6; f32 unkF8; f32 unkFC; f32 unk100; s16 unk104; u8 pad106[6]; s16 unk10C[6]; } FmapTaskWork;
typedef struct FmapMapData { u8 pad0[0x10]; s8 type; u8 pad11[0x6F]; s32 mdlList; s32 hitList; s32 unk88; u8 pad8C[0xC]; s8 objNum; s8 eventNum; s8 soundNum; u8 pad9B[5]; s16 width; s16 height; u8 padA4[4]; s16 grid[1]; } FmapMapData;
typedef struct FmapNpc { u16 type; u16 cond[2]; s16 model; u8 pad8[4]; f32 radius; u8 pad10[8]; f32 pos[3]; f32 rot[3]; u8 pad30[0xC]; u16 flags; s16 animeIdle; s16 anime; s16 animeNext; s16 faceAnime; s16 faceAnimeIdle; s16 faceAnimeCur; s16 faceAnimeHandle; s16 face; s16 faceCur; s16 faceHandle; u8 pad52[2]; s16 animWork[0x17]; s8 unk82; s8 unk83; u8 pad84[2]; s16 linkNo; f32 target[3]; f32 turnSpeed; s16 moveLink; u8 pad9A[2]; f32 movePos[3]; f32 moveSpeed; } FmapNpc;
typedef struct FmapNpcAnim { s16 flags; s16 cur; s16 no; s16 req; s16 next; u8 padA[6]; f32 time; f32 speed; f32 nextTime; f32 nextSpeed; f32 blend; f32 blendSpeed; void *se; s16 model; } FmapNpcAnim;
#define FMAP_NPC_ANIM(npc) ((FmapNpcAnim *)(npc)->animWork)
typedef struct FmapMdlObj { u8 pad0[0x22]; s16 model; u8 pad24[2]; u16 flags; u8 pad28[8]; f32 pos[3]; f32 rot[3]; u8 pad48[8]; u16 anim; u8 pad52[2]; u16 animNext; u8 pad56[6]; f32 animTime; s32 animFlag; f32 animNextTime; s32 animNextFlag; f32 animBlend; f32 animBlendSpeed; } FmapMdlObj;
typedef struct HFaceAnimBuf { u8 *anim; f32 duration; f32 time; u8 padC[0xC]; s32 handle; u32 flags; } HFaceAnimBuf;
typedef struct FmapCokpitFace { s16 face0; s16 face1; } FmapCokpitFace;
typedef struct FmapFaceSelect { s16 id; s16 no; } FmapFaceSelect;
extern FmapMapData *FMAP_maddress(s16 mapNo);
extern u8 *FMAP_MdlSerch(s32 list, s32 a1, s32 id, s32 a3);
extern s32 func_00534040(s32 handle);
extern s32 func_00532248(u16 *cond);
extern s32 func_0052A270(s32 handle, s32 flags, s32 msNo, s32 id, s32 objStart);
extern s32 func_005227C8(f32 *pos, void *obj, f32 *move, f32 *out, u8 flags);
extern s32 func_00521C80(f32 *in, void *obj, f32 *outY, u8 flags);
extern f32 func_00527DE8(B3dV3d *a, B3dV3d *b);
extern f32 func_00527F10(f32 from, f32 to);
extern f32 func_00528010(f32 cur, f32 target, f32 step);
extern s32 FMAP_ChkID(s16 id);
extern s16 func_0052E240(s16 id, s32 kind);
extern s32 func_0052E820(void *anim, s32 id, s32 mode, f32 speed, f32 start);
extern void func_0052E308(void *anim);
extern void func_00525740(void);
extern void func_005269E8(s16 id);
extern void func_00526A30(s16 id);
extern s16 func_0052F120(s16 num);
extern void func_0052F750(s16 objNo, s32 arg1, s16 arg2);
extern void func_0052F780(s16 objNo, s32 arg1);
extern void func_0052F7A8(s16 objNo, s16 arg1);
extern s32 FMAP_getCokpitID(s16 id);
extern s32 FMAP_chkNpcAnimeIsEnd(FmapNpc *npc);
extern void sceVu0Normalize(f32 v0[4], f32 v1[4]);
extern s32 EVPF_PachiGetHandle(s32 id);
extern void EVPF_PachiCharaFaceStart(s32 id, s32 handle, u8 *data, s32 face);
extern HFaceAnimBuf *HFaceAnimGetBuf(s32 no);
extern f32 HFaceAnimGetAnimDuration(u8 *anim);
extern f32 D_00587770[4];
extern u8 D_00587F2F;
extern u8 D_00587780[];
extern u8 D_00587798[];
extern u8 D_005877B0[];
extern u8 D_005877C8[];
extern s16 D_0059BB00[];
extern s16 D_0059BAB8[];
extern s16 D_0059BFE0[];
extern FmapCokpitFace D_0059BFF0[];
extern FmapFaceSelect D_00586A18[];
extern u8 D_00626BE0[];
extern u8 D_0062E3E0[];
extern s8 FMAP_get_faceHandl[24];
/* code */
/* Per-frame update of one field NPC: turning, walking and moving toward targets, ground following, animation, face animation and syncing its models. */
void func_00528180(s16 mapNo, FmapNpc *npc, s32 active)
{
    FmapMapData *map;
    FmapMdlObj *mdl;
    FmapNpc *other;
    B3dModel *model;
    HFaceAnimBuf *buf;
    u8 *data;
    u8 *tbl;
    f32 vec[4];
    f32 pos[4];
    f32 groundY;
    f32 oldRot;
    f32 angle;
    f32 len;
    f32 walkMax;
    f32 walkDiv;
    f32 runDiv;
    s32 handle;
    s32 anim;
    s16 slot;
    s16 val;
    s16 i;
    s32 mode;
    s32 n;

    if (active == 0 || func_00532248(npc->cond) == 0 || npc->model == -1) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052F780(npc->unk82 + slot, -1);
            }
            npc->unk82 = -1;
        }
        return;
    }
    if (npc->model != FMAP_NPC_ANIM(npc)->model) {
        if (npc->unk82 >= 0) {
            for (slot = 0; slot < npc->unk83; slot++) {
                func_0052F780(npc->unk82 + slot, -1);
            }
            npc->unk82 = -1;
        }
        FMAP_NPC_ANIM(npc)->cur = -1;
        FMAP_NPC_ANIM(npc)->no = -1;
        FMAP_NPC_ANIM(npc)->req = -1;
        FMAP_NPC_ANIM(npc)->next = -1;
        FMAP_NPC_ANIM(npc)->model = npc->model;
    }
    map = FMAP_maddress(((FmapTaskWork *)FMAP_glb_task_info->state)->unk68);
    mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model, -1);
    if ((D_00587F2F & 2) && mdl != NULL && mdl->model != -1) {
        model = B3D_GetModel(mdl->model);
        if (model->matrix != NULL) {
            npc->pos[0] = model->matrix->pos.x;
            npc->pos[1] = model->matrix->pos.y;
            npc->pos[2] = model->matrix->pos.z;
        }
    }

    /* turn toward the look-at target (the original tests the flags with a 32-bit load) */
    if ((*(u32 *)&npc->flags & 6) == 2) {
        anim = -1;
        oldRot = npc->rot[1];
        npc->flags |= 0x200;
        switch (npc->linkNo) {
        case -1:
            vec[0] = npc->target[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->target[2] - npc->pos[2];
            vec[3] = 1.0f;
            angle = func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec);
            break;
        case -2:
            angle = npc->target[1];
            break;
        default:
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->linkNo, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                angle = func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec);
            }
            break;
        }
        npc->rot[1] = func_00528010(npc->rot[1], angle, npc->turnSpeed);
        if (oldRot == npc->rot[1]) {
            npc->flags &= ~2;
        }
        angle = func_00527F10(npc->rot[1], angle);
        if (angle > -0.3490658503988659 && angle < 0.3490658503988659) {
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                if (npc->animeIdle != -1) {
                    anim = npc->animeIdle;
                } else if (npc->anime != -1) {
                    anim = npc->anime;
                } else {
                    anim = func_0052E240(other->model, 2);
                }
                tbl = NULL;
                break;
            case 1:
                if (npc->animeIdle == -1) {
                    anim = func_0052E240(npc->model, 1);
                } else {
                    anim = npc->animeIdle;
                }
                tbl = NULL;
                break;
            }
        } else {
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                tbl = NULL;
                anim = func_0052E240(npc->model, 8);
                break;
            case 1:
                tbl = NULL;
                anim = func_0052E240(npc->model, 9);
                break;
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052E820(npc->animWork, anim, 0, 1.0f, 0.2f);
                FMAP_NPC_ANIM(npc)->se = tbl;
            }
        }
        if (FMAP_NPC_ANIM(npc)->next != -1) {
            FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
        } else if (FMAP_NPC_ANIM(npc)->no != -1) {
            FMAP_NPC_ANIM(npc)->speed = 1.0f;
        }
    }

    /* walk toward the move target */
    if (npc->flags & 4) {
        npc->flags |= 0x200;
        if (mdl != NULL) {
            if (npc->moveLink != -1) {
                other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
                if (other != NULL) {
                    vec[0] = other->pos[0] - npc->pos[0];
                    vec[1] = 0.0f;
                    vec[2] = other->pos[2] - npc->pos[2];
                    vec[3] = 1.0f;
                    npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
                }
            } else {
                vec[0] = npc->movePos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = npc->movePos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
            }
            if (npc->moveLink != -1) {
                other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
                if (other != NULL) {
                    vec[0] = other->pos[0] - npc->pos[0];
                    vec[1] = 0.0f;
                    vec[2] = other->pos[2] - npc->pos[2];
                    vec[3] = 1.0f;
                    len = vec[0] * vec[0] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
                } else {
                    vec[0] = 0.0f;
                    vec[1] = 0.0f;
                    vec[2] = 0.0f;
                    vec[3] = 1.0f;
                    len = vec[0];
                }
                if (npc->moveSpeed * npc->moveSpeed < len) {
                    sceVu0Normalize(vec, vec);
                    vec[0] *= npc->moveSpeed;
                    vec[2] *= npc->moveSpeed;
                    pos[0] = npc->pos[0];
                    pos[1] = npc->pos[1];
                    pos[2] = npc->pos[2];
                    if (npc->flags & 0x100) {
                        func_005227C8(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_005227C8(vec, vec, pos, (f32 *)npc, 1);
                    }
                    npc->pos[0] = vec[0];
                    npc->pos[1] = vec[1];
                    npc->pos[2] = vec[2];
                    angle = npc->moveSpeed;
                } else {
                    angle = 0.0f;
                    npc->flags &= ~0x104;
                }
            } else {
                vec[0] = npc->movePos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = npc->movePos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[2] * vec[2];
                if (npc->moveSpeed * npc->moveSpeed < len) {
                    sceVu0Normalize(vec, vec);
                    vec[0] *= npc->moveSpeed;
                    vec[2] *= npc->moveSpeed;
                    pos[0] = npc->pos[0];
                    pos[1] = npc->pos[1];
                    pos[2] = npc->pos[2];
                    if (npc->flags & 0x100) {
                        func_005227C8(vec, vec, pos, (f32 *)npc, 0);
                    } else {
                        func_005227C8(vec, vec, pos, (f32 *)npc, 1);
                    }
                    npc->pos[0] = vec[0];
                    npc->pos[1] = vec[1];
                    npc->pos[2] = vec[2];
                    angle = npc->moveSpeed;
                } else {
                    npc->pos[0] = npc->movePos[0];
                    npc->pos[2] = npc->movePos[2];
                    npc->flags &= ~0x104;
                    angle = vec[1];
                }
            }
            switch (FMAP_ChkID(npc->model)) {
            case 1:
            case 10:
                walkMax = 0.54678184f;
                walkDiv = 6.8f;
                runDiv = 22.0f;
                break;
            case 0:
                walkMax = 0.12483871f;
                walkDiv = 1.9f;
                runDiv = 3.0f;
                break;
            }
            if (angle > walkMax) {
                mode = 2;
            } else if (angle > 0.0f) {
                mode = 1;
            } else {
                mode = 0;
            }
            switch (FMAP_ChkID(npc->model)) {
            case 0:
                switch (mode) {
                case 0:
                    anim = npc->anime;
                    if (anim == -1) {
                        anim = npc->animeIdle;
                    }
                    tbl = NULL;
                    break;
                case 1:
                    tbl = NULL;
                    anim = func_0052E240(npc->model, 8);
                    break;
                case 2:
                    tbl = NULL;
                    anim = func_0052E240(npc->model, 9);
                    break;
                }
                if (npc->model >= 1 && npc->model < 60) {
                    switch (mode) {
                    case 0:
                        tbl = NULL;
                        break;
                    case 1:
                        tbl = D_00587780;
                        break;
                    case 2:
                        tbl = D_00587798;
                        break;
                    }
                }
                break;
            case 1:
                switch (mode) {
                case 0:
                    if (npc->animeIdle != -1) {
                    anim = npc->animeIdle;
                } else {
                    anim = func_0052E240(npc->model, 1);
                }
                    tbl = NULL;
                    func_00525740();
                    break;
                case 1:
                    anim = func_0052E240(npc->model, 9);
                    tbl = D_005877B0;
                    break;
                case 2:
                    anim = func_0052E240(npc->model, 10);
                    tbl = D_005877C8;
                    break;
                }
                break;
            }
            if (anim != -1) {
                if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                    func_0052E820(npc->animWork, anim, 0, 1.0f, 0.2f);
                    FMAP_NPC_ANIM(npc)->se = tbl;
                }
            }
            if (angle > 0.0f) {
                if (FMAP_NPC_ANIM(npc)->next != -1) {
                    switch (mode) {
                    case 0:
                        FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
                        break;
                    case 1:
                        FMAP_NPC_ANIM(npc)->nextSpeed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF) / walkDiv;
                        break;
                    case 2:
                        FMAP_NPC_ANIM(npc)->nextSpeed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->next & 0x7FFF) / runDiv;
                        break;
                    }
                } else if (FMAP_NPC_ANIM(npc)->no != -1) {
                    switch (mode) {
                    case 0:
                        FMAP_NPC_ANIM(npc)->speed = 1.0f;
                        break;
                    case 1:
                        FMAP_NPC_ANIM(npc)->speed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF) / walkDiv;
                        break;
                    case 2:
                        FMAP_NPC_ANIM(npc)->speed = angle * 30.0f * B3D_GetAnimationDuration(FMAP_NPC_ANIM(npc)->no & 0x7FFF) / runDiv;
                        break;
                    }
                }
            }
        }
    }

    /* fly toward the move target (with collision) */
    if (npc->flags & 8) {
        npc->flags |= 0x200;
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
            } else {
                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                len = vec[0];
            }
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                func_005227C8(vec, vec, pos, (f32 *)npc, 1);
                npc->pos[0] = vec[0];
                npc->pos[1] = vec[1];
                npc->pos[2] = vec[2];
            } else {
                npc->flags &= ~8;
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            len = vec[0] * vec[0] + vec[2] * vec[2];
            if (npc->moveSpeed * npc->moveSpeed <= len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                func_005227C8(vec, vec, pos, (f32 *)npc, 1);
                npc->pos[0] = vec[0];
                npc->pos[1] = vec[1];
                npc->pos[2] = vec[2];
            } else {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                func_005227C8(vec, vec, pos, (f32 *)npc, 1);
                npc->pos[0] = vec[0];
                npc->pos[1] = vec[1];
                npc->pos[2] = vec[2];
                npc->flags &= ~8;
            }
        }
        anim = npc->anime;
        if (anim == -1) {
            anim = npc->animeIdle;
            if (anim == -1) {
                switch (FMAP_ChkID(npc->model)) {
                case 0:
                    tbl = NULL;
                    anim = func_0052E240(npc->model, 2);
                    break;
                case 1:
                    tbl = NULL;
                    anim = func_0052E240(npc->model, 1);
                    break;
                }
            }
        }
        if (anim != -1) {
            if (FMAP_NPC_ANIM(npc)->req == -1 ? FMAP_NPC_ANIM(npc)->cur != anim : FMAP_NPC_ANIM(npc)->req != anim) {
                func_0052E820(npc->animWork, anim, 0, 1.0f, 0.2f);
                FMAP_NPC_ANIM(npc)->se = tbl;
                FMAP_NPC_ANIM(npc)->nextSpeed = 1.0f;
            }
        }
    }

    /* move straight toward the move target in 3D (no collision) */
    if (npc->flags & 0x10) {
        npc->flags |= 0x200;
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = other->pos[1] - npc->pos[1];
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
            } else {
                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                len = vec[0];
            }
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
            } else {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
                npc->flags &= ~0x10;
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = npc->movePos[1] - npc->pos[1];
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            len = vec[0] * vec[0] + vec[1] * vec[1] + vec[2] * vec[2];
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
            } else {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[1] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                npc->pos[0] += vec[0];
                npc->pos[1] += vec[1];
                npc->pos[2] += vec[2];
                npc->flags &= ~0x10;
            }
        }
    }

    /* slide toward the move target on the ground */
    if (npc->flags & 0x20) {
        npc->flags |= 0x200;
        func_005269E8(npc->model);
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            npc->rot[1] = func_00528010(npc->rot[1], func_00527DE8((B3dV3d *)D_00587770, (B3dV3d *)vec), 0.4f);
        }
        if (npc->moveLink != -1) {
            other = (FmapNpc *)func_0052A270(map->unk88, -1, npc->moveLink, -1, -1);
            if (other != NULL) {
                vec[0] = other->pos[0] - npc->pos[0];
                vec[1] = 0.0f;
                vec[2] = other->pos[2] - npc->pos[2];
                vec[3] = 1.0f;
                len = vec[0] * vec[0] + vec[2] * vec[2] - (other->radius * other->radius + npc->radius * npc->radius);
            } else {
                vec[0] = 0.0f;
                vec[1] = 0.0f;
                vec[2] = 0.0f;
                vec[3] = 1.0f;
                len = vec[0];
            }
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                if (npc->flags & 0x100) {
                    func_005227C8(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_005227C8(vec, vec, pos, (f32 *)npc, 5);
                }
                npc->pos[0] = vec[0];
                npc->pos[2] = vec[2];
            } else {
                npc->flags &= ~0x120;
            }
        } else {
            vec[0] = npc->movePos[0] - npc->pos[0];
            vec[1] = 0.0f;
            vec[2] = npc->movePos[2] - npc->pos[2];
            vec[3] = 1.0f;
            len = vec[0] * vec[0] + vec[2] * vec[2];
            if (npc->moveSpeed * npc->moveSpeed < len) {
                sceVu0Normalize(vec, vec);
                vec[0] *= npc->moveSpeed;
                vec[2] *= npc->moveSpeed;
                pos[0] = npc->pos[0];
                pos[1] = npc->pos[1];
                pos[2] = npc->pos[2];
                if (npc->flags & 0x100) {
                    func_005227C8(vec, vec, pos, (f32 *)npc, 4);
                } else {
                    func_005227C8(vec, vec, pos, (f32 *)npc, 5);
                }
                npc->pos[0] = vec[0];
                npc->pos[2] = vec[2];
            } else {
                npc->pos[0] = npc->movePos[0];
                npc->pos[2] = npc->movePos[2];
                npc->flags &= ~0x120;
            }
        }
    }

    /* settle onto the ground (lift up) */
    if (npc->flags & 0x40) {
        npc->flags |= 0x200;
        func_00526A30(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_00521C80(pos, npc, &groundY, 4) != 0) {
            if (pos[1] < groundY) {
                pos[1] += 1.0f;
                if (groundY < pos[1]) {
                    pos[1] = groundY;
                }
            } else if (groundY < pos[1]) {
                pos[1] -= 1.0f;
                if (pos[1] < groundY) {
                    pos[1] = groundY;
                }
            }
            if (pos[1] == groundY) {
                npc->flags &= ~0x140;
            }
        } else {
            func_005269E8(npc->model);
            npc->flags &= ~0x140;
        }
        npc->pos[1] = pos[1];
    }

    /* settle onto the ground */
    if (npc->flags & 0x80) {
        npc->flags |= 0x200;
        func_00526A30(npc->model);
        pos[0] = npc->pos[0];
        pos[1] = npc->pos[1];
        pos[2] = npc->pos[2];
        if (func_00521C80(pos, npc, &groundY, 10) != 0) {
            if (pos[1] < groundY) {
                pos[1] += 1.0f;
                if (groundY < pos[1]) {
                    pos[1] = groundY;
                }
            } else if (groundY < pos[1]) {
                pos[1] -= 1.0f;
                if (pos[1] < groundY) {
                    pos[1] = groundY;
                }
            }
            if (pos[1] == groundY) {
                npc->flags &= ~0x180;
            }
        } else {
            npc->flags &= ~0x180;
        }
        npc->pos[1] = pos[1];
    }

    /* allocate the NPC's map objects once its model is not on the map */
    if (npc->model != -1 && npc->unk82 == -1
        && FMAP_MdlSerch(map->mdlList, -1, npc->model, -1) == NULL) {
        slot = func_0052F120(1);
        if (slot != -1) {
            npc->unk83 = 1;
            switch (FMAP_ChkID(npc->model)) {
            case 0:
            case 4:
                func_0052F780(slot, D_0059BB00[npc->model - 1]);
                break;
            case 12:
                func_0052F750(slot, 0x637C, npc->model);
                break;
            case 10:
                func_0052F780(slot, D_0059BAB8[npc->model - 0x2E4]);
                break;
            case 1:
                func_0052F7A8(slot, npc->model);
                break;
            case 5:
                func_0052F750(slot, 0x4ED3, npc->model);
                break;
            case 9:
                func_0052F750(slot, 0x4EDF, npc->model);
                break;
            case 3:
                val = -1;
                for (i = 0; D_00586A18[i].id != -1; i++) {
                    if (D_00586A18[i].id == npc->model) {
                        val = D_00586A18[i].no;
                        break;
                    }
                }
                if (val == -1) {
                    val = npc->model > 0x86A;
                }
                func_0052F750(slot, D_0059BFE0[val], npc->model);
                break;
            case 8:
                if (D_0059BFF0[FMAP_getCokpitID(npc->model)].face1 != -1) {
                    slot = func_0052F120(2);
                    if (slot >= 0) {
                        func_0052F750(slot, D_0059BFF0[FMAP_getCokpitID(npc->model)].face0, npc->model);
                        func_0052F750(slot + 1, D_0059BFF0[FMAP_getCokpitID(npc->model)].face1, npc->model + 0x16);
                        npc->unk83 = 2;
                    }
                } else {
                    func_0052F750(slot, D_0059BFF0[FMAP_getCokpitID(npc->model)].face0, npc->model);
                }
                break;
            default:
                slot = -1;
                break;
            }
            FMAP_NPC_ANIM(npc)->cur = -1;
            FMAP_NPC_ANIM(npc)->no = -1;
            FMAP_NPC_ANIM(npc)->req = -1;
            FMAP_NPC_ANIM(npc)->next = -1;
            npc->unk82 = slot;
        }
    }

    /* animation requests */
    if (npc->anime != npc->animeNext) {
        func_0052E820(npc->animWork, npc->anime, 0, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime;
    }
    if (npc->animeIdle != -1 && FMAP_chkNpcAnimeIsEnd(npc) != 0
        && FMAP_NPC_ANIM(npc)->cur != npc->animeIdle && !(FMAP_NPC_ANIM(npc)->no & 0x8000)) {
        func_0052E820(npc->animWork, npc->animeIdle, 1, 1.0f, 999.0f);
        FMAP_NPC_ANIM(npc)->se = NULL;
        npc->animeNext = npc->anime = npc->animeIdle;
    }
    func_0052E308(npc->animWork);

    /* copy the state into the NPC's models */
    if (FMAP_ChkID(npc->model) == 8) {
        mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model, -1);
        if (mdl != NULL) {
            mdl->pos[0] = npc->pos[0];
            mdl->pos[1] = npc->pos[1];
            mdl->pos[2] = npc->pos[2];
            mdl->rot[0] = npc->rot[0];
            mdl->rot[1] = npc->rot[1];
            mdl->rot[2] = npc->rot[2];
            mdl->anim = FMAP_NPC_ANIM(npc)->no;
            mdl->animTime = FMAP_NPC_ANIM(npc)->time;
            mdl->animFlag = 0;
            mdl->animNext = FMAP_NPC_ANIM(npc)->next;
            mdl->animNextTime = FMAP_NPC_ANIM(npc)->nextTime;
            mdl->animNextFlag = 0;
            mdl->animBlend = FMAP_NPC_ANIM(npc)->blend;
            mdl->animBlendSpeed = FMAP_NPC_ANIM(npc)->blendSpeed;
        }
        mdl = (FmapMdlObj *)FMAP_MdlSerch(map->mdlList, -1, npc->model + 0x16, -1);
        if (mdl != NULL) {
            mdl->pos[0] = npc->pos[0];
            mdl->pos[1] = npc->pos[1];
            mdl->pos[2] = npc->pos[2];
            mdl->rot[0] = npc->rot[0];
            mdl->rot[1] = npc->rot[1];
            mdl->rot[2] = npc->rot[2];
        }
    } else {
        mdl = (FmapMdlObj *)map->mdlList;
        while ((mdl = (FmapMdlObj *)FMAP_MdlSerch((s32)mdl, -1, npc->model, npc->unk82)) != NULL) {
            /* face animation (NAC data) */
            if (D_00626BE0[0] == 'N' && D_00626BE0[1] == 'A' && D_00626BE0[2] == 'C') {
                handle = EVPF_PachiGetHandle(npc->model);
                if (handle != -1) {
                    if (npc->faceAnimeHandle == -1) {
                        for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                        }
                        FMAP_get_faceHandl[n] = 1;
                        npc->faceAnimeHandle = n;
                    }
                    buf = HFaceAnimGetBuf(npc->faceAnimeHandle);
                    buf->handle = handle;
                    if (npc->faceAnime != -1) {
                        if (npc->faceAnime != npc->faceAnimeCur) {
                            data = D_00626BE0 + ((s32 *)(D_00626BE0 + 12))[npc->faceAnime];
                            buf->anim = data;
                            buf->duration = HFaceAnimGetAnimDuration(data);
                            buf->flags = 0x50100000;
                            buf->time = 0.0f;
                            npc->faceAnimeCur = npc->faceAnime;
                        }
                        if (buf->time >= buf->duration) {
                            buf->flags = 0;
                            npc->faceAnime = npc->faceAnimeCur = -1;
                        }
                    }
                    if (npc->faceAnime == -1 && npc->faceAnimeIdle != -1
                        && npc->faceAnimeIdle != npc->faceAnimeCur) {
                        data = D_00626BE0 + ((s32 *)(D_00626BE0 + 12))[npc->faceAnimeIdle];
                        buf = HFaceAnimGetBuf(npc->faceAnimeHandle);
                        buf->anim = data;
                        buf->duration = HFaceAnimGetAnimDuration(data);
                        buf->flags = 0x50100000;
                        buf->handle = handle;
                        buf->time = 0.0f;
                        npc->faceAnimeCur = npc->faceAnimeIdle;
                    }
                }
            }
            /* face texture (FAC data) */
            if (D_0062E3E0[0] == 'F' && D_0062E3E0[1] == 'A' && D_0062E3E0[2] == 'C'
                && EVPF_PachiGetHandle(npc->model) != -1) {
                if (npc->faceHandle == -1) {
                    for (n = 0; n < 24 && FMAP_get_faceHandl[n] != 0; n++) {
                    }
                    FMAP_get_faceHandl[n] = 1;
                    npc->faceHandle = n;
                }
                if (npc->face != npc->faceCur) {
                    EVPF_PachiCharaFaceStart(npc->model, npc->faceHandle, D_0062E3E0 + ((s32 *)(D_0062E3E0 + 12))[npc->face], npc->face);
                    npc->faceCur = npc->face;
                }
            }
            mdl->pos[0] = npc->pos[0];
            mdl->pos[1] = npc->pos[1];
            mdl->pos[2] = npc->pos[2];
            mdl->rot[0] = npc->rot[0];
            mdl->rot[1] = npc->rot[1];
            mdl->rot[2] = npc->rot[2];
            mdl->anim = FMAP_NPC_ANIM(npc)->no;
            mdl->animTime = FMAP_NPC_ANIM(npc)->time;
            mdl->animFlag = 0;
            mdl->animNext = FMAP_NPC_ANIM(npc)->next;
            mdl->animNextTime = FMAP_NPC_ANIM(npc)->nextTime;
            mdl->animNextFlag = 0;
            mdl->animBlend = FMAP_NPC_ANIM(npc)->blend;
            mdl->animBlendSpeed = FMAP_NPC_ANIM(npc)->blendSpeed;
            if ((s16)mdl->flags != -1) {
                if (npc->flags & 0x10) {
                    mdl->flags |= 0x4000;
                } else {
                    mdl->flags &= ~0x4000;
                }
            }
            mdl = (FmapMdlObj *)func_00534040((s32)mdl);
        }
    }
}
