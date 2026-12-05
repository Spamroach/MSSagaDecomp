#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectKeyModelWork { u8 stat; u8 prio; u16 frame; s32 handle; B3dQuat rot; B3dV3d pos; } MeffectKeyModelWork;
typedef struct MeffectDispHeader { u32 count; u32 nodeOfs; u32 keyOfs; } MeffectDispHeader;
typedef struct MeffectDispNode { u16 node; u16 first; u16 num; } MeffectDispNode;
typedef struct MeffectDispKey { u16 frame; s8 hide; u8 pad3; } MeffectDispKey;
typedef struct MeffectAlphaKey { u16 frame; u8 alpha; u8 pad3; } MeffectAlphaKey;
typedef struct MeffectUvNode { u16 node; u8 pad2[2]; f32 speed; u16 first; u16 num; } MeffectUvNode;
typedef struct MeffectUvKey { u16 frame; s8 on; u8 pad3; } MeffectUvKey;
typedef struct MeffectKeyModel { u8 pad0[8]; s8 prio; u8 pad9[5]; u16 flags; u8 pad10[4]; B3dRwMatrix *matrix; u8 pad18[0x10]; s16 anim; s16 nextAnim; s32 unk2C; f32 duration; f32 time; f32 speed; u8 pad3C[0x18]; void *callback; s32 unk58; u16 frame; s16 part; } MeffectKeyModel;
extern void func_005671D8(s32 handle);
/* B3D_TransformGeometryTextureUV as this caller sees it: the two floats come before the handle and the node. */
typedef s32 (*MeffectUvScrollFunc)(f32 u, f32 v, s32 handle, s32 node);
/* code */
/* Effect part: a model placed with a quaternion rotation whose nodes, material alpha and texture scroll follow key tables. */
void func_00565B48(s32 part, MeffectKeyModelWork *work)
{
    s32 i;
    MeffectKeyModel *model;
    s32 anim;
    u8 *data;
    MeffectDispHeader *hdr;
    u32 n;
    s32 k;
    s32 idx;
    s32 next;
    s32 prev;
    u8 alpha;
    s8 on;
    MeffectDispNode *node;
    MeffectDispKey *key;
    MeffectAlphaKey *akey;
    MeffectUvNode *uv;
    MeffectUvKey *ukey;
    MeffectDispNode *anode;
    MeffectUvNode *uv2;
    MeffectUvKey *ukey2;
    s8 on2;

    if (work->stat == 0) {
        for (i = 59; i >= 0; i--) {
            if (D_00656260[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_00656260[i] = 1;
            work->handle = i + 0xDC;
            B3D_SetModel(FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]))),
                         D_006562C0[D_005A2A58[part][1]].handle, work->handle);
            model = (MeffectKeyModel *)B3D_GetModel(work->handle);
            anim = D_005A2A58[part][3];
            model->prio = work->prio;
            model->flags = 1;
            if (anim != -1) {
                u16 animNo = D_006562C0[anim].handle;

                model->unk2C = 0;
                model->nextAnim = -1;
                model->anim = animNo;
                model->duration = B3D_GetAnimationDuration((s16)animNo);
                model->speed = 1.0f;
                model->flags |= 6;
                model->time = 0;
            } else {
                model->anim = anim;
                model->nextAnim = anim;
            }
            model->unk58 = 0;
            model->part = part;
            model->callback = func_005671D8;
            do {
                f32 scale;
                B3dV3d scaled;
                B3dV3d scaledW;
                B3dV3d square;
                B3dV3d cross;

                scale = 2.0f / (work->rot.real * work->rot.real
                                + (work->rot.imag.x * work->rot.imag.x + work->rot.imag.y * work->rot.imag.y + work->rot.imag.z * work->rot.imag.z));
                do {
                    scaled.x = work->rot.imag.x * scale;
                    scaled.y = work->rot.imag.y * scale;
                    scaled.z = work->rot.imag.z * scale;
                } while (0);
                do {
                    scaledW.x = scaled.x * work->rot.real;
                    scaledW.y = scaled.y * work->rot.real;
                    scaledW.z = scaled.z * work->rot.real;
                } while (0);
                square.x = work->rot.imag.x * scaled.x;
                square.y = work->rot.imag.y * scaled.y;
                square.z = work->rot.imag.z * scaled.z;
                cross.x = work->rot.imag.y * scaled.z;
                cross.y = work->rot.imag.z * scaled.x;
                cross.z = work->rot.imag.x * scaled.y;
                model->matrix->right.x = 1.0f - (square.y + square.z);
                model->matrix->right.y = cross.z + scaledW.z;
                model->matrix->right.z = cross.y - scaledW.y;
                model->matrix->up.x = cross.z - scaledW.z;
                model->matrix->up.y = 1.0f - (square.z + square.x);
                model->matrix->up.z = cross.x + scaledW.x;
                model->matrix->at.x = cross.y + scaledW.y;
                model->matrix->at.y = cross.x - scaledW.x;
                model->matrix->at.z = 1.0f - (square.x + square.y);
                model->matrix->pos.x = 0.0f;
                model->matrix->pos.y = 0.0f;
                model->matrix->pos.z = 0.0f;
                model->matrix->flags = 3;
            } while (0);
            model->matrix->pos = work->pos;
            RwMatrixOptimize((B3dMatrix *)model->matrix, NULL);
            work->stat = 1;
        }
    }
    if (work->stat == 1) {
        data = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][2]])));
        hdr = (MeffectDispHeader *)data;
        for (n = 0; n < hdr->count; n++) {
            node = (MeffectDispNode *)(data + hdr->nodeOfs) + n;
            key = (MeffectDispKey *)(data + hdr->keyOfs);
            for (k = 0; k < node->num; k++) {
                idx = node->first + k;
                if (key[idx].frame == work->frame) {
                    if (key[idx].hide == 0) {
                        B3D_ModelSetNodeDisp(work->handle, node->node, 1);
                    } else {
                        B3D_ModelSetNodeDisp(work->handle, node->node, 0);
                    }
                    break;
                }
            }
        }
        hdr++;
        for (n = 0; n < hdr->count; n++) {
            anode = (MeffectDispNode *)(data + hdr->nodeOfs) + n;
            akey = (MeffectAlphaKey *)(data + hdr->keyOfs);
            next = -1;
            prev = -1;
            for (k = 0; k < anode->num; k++) {
                idx = anode->first + k;
                if (akey[idx].frame < work->frame) {
                    prev = idx;
                } else {
                    next = idx;
                    break;
                }
            }
            if (next == 0) {
                alpha = akey[0].alpha;
            } else if (next == -1) {
                idx = anode->first + anode->num - 1;
                alpha = akey[idx].alpha;
            } else if (prev != -1) {
                alpha = akey[prev].alpha + (akey[next].alpha - akey[prev].alpha) * (s16)(work->frame - akey[prev].frame)
                                               / (s16)(akey[next].frame - akey[prev].frame);
            }
            if (prev != -1) {
                B3D_ModelSetMaterialAlpha(alpha, work->handle, anode->node);
            }
        }
        hdr++;
        for (n = 0; n < hdr->count; n++) {
            uv = (MeffectUvNode *)(data + hdr->nodeOfs) + n;
            ukey = (MeffectUvKey *)(data + hdr->keyOfs);
            on = 0;
            for (k = 0; k < uv->num; k++) {
                idx = uv->first + k;
                if (work->frame >= ukey[idx].frame) {
                    on = ukey[idx].on;
                }
            }
            if (on != 0) {
                ((MeffectUvScrollFunc)B3D_TransformGeometryTextureUV)(uv->speed, 0.0f, work->handle, uv->node);
            }
        }
        hdr++;
        for (n = 0; n < hdr->count; n++) {
            uv2 = (MeffectUvNode *)(data + hdr->nodeOfs) + n;
            ukey2 = (MeffectUvKey *)(data + hdr->keyOfs);
            on2 = 0;
            for (k = 0; k < uv2->num; k++) {
                idx = uv2->first + k;
                if (work->frame >= ukey2[idx].frame) {
                    on2 = ukey2[idx].on;
                }
            }
            if (on2 != 0) {
                ((MeffectUvScrollFunc)B3D_TransformGeometryTextureUV)(0.0f, uv2->speed, work->handle, uv2->node);
            }
        }
        model = (MeffectKeyModel *)B3D_GetModel(work->handle);
        model->frame = work->frame;
        model->time = (f32)(work->frame * SYS_GetVsyncVal()) / 60.0f;
    }
    if (work->stat == 0xFE) {
        B3D_DelModel(work->handle);
        D_00656260[work->handle - 0xDC] = 0;
        work->stat = 0xFF;
    }
}
