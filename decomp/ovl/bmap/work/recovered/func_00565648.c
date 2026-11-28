#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
typedef struct MeffectParticle { B3dClump *clump; u8 pad4[6]; u16 flags; s8 prio; u8 padD[0xF]; s16 anim; s16 nextAnim; s32 unk20; f32 duration; f32 time; f32 speed; } MeffectParticle;
typedef struct MeffectQuatParticleWork { u8 stat; u8 prio; u16 frame; s32 handle; B3dQuat rot; B3dV3d pos; } MeffectQuatParticleWork;
typedef struct MeffectDispHeader { u32 count; u32 nodeOfs; u32 keyOfs; } MeffectDispHeader;
typedef struct MeffectDispNode { u16 node; u16 first; u16 num; } MeffectDispNode;
typedef struct MeffectDispKey { u16 frame; s8 hide; u8 pad3; } MeffectDispKey;
extern u8 D_006562A0[12];
extern MeffectSozai D_006562C0[0x1B2];
extern s32 D_005A2A58[][6];
extern u16 D_005A2538[];
/* code */
/* Effect part: a particle system placed with a quaternion rotation, whose emitters are shown/hidden per frame by a key table. */
void func_00565648(s32 part, MeffectQuatParticleWork *work)
{
    u16 particleFlags;
    s32 i;
    u32 n;
    s32 k;
    MeffectParticle *particle;
    MeffectParticle *shown;
    B3dMatrix *matrix;
    s32 anim;
    u16 animNo;
    s32 fifo;
    s32 flags;
    MeffectDispHeader *disp;
    MeffectDispNode *node;
    MeffectDispKey *key;

    if (work->stat == 0) {
        for (i = 11; i >= 0; i--) {
            if (D_006562A0[i] == 0) {
                break;
            }
        }
        D_006562A0[i] = 1;
        work->handle = i;
        particle = (MeffectParticle *)B3D_GetParticle(i);
        fifo = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][0]]));
        i = D_006562C0[D_005A2A58[part][1]].handle;
        B3D_SetParticle(FIFO_GetAddress(fifo), i, work->handle);
        particleFlags = particle->flags | 0x11;
        __asm__ ("" : "+r"(particleFlags));
        anim = D_005A2A58[part][3];
        particle->prio = work->prio;
        particle->flags = particleFlags;
        if (anim != -1) {
            animNo = D_006562C0[anim].handle;
            particle->unk20 = 0;
            particle->nextAnim = -1;
            particle->anim = animNo;
            particle->duration = B3D_GetAnimationDuration((s16)animNo);
            particle->speed = 1.0f;
            particle->flags |= 6;
            particle->time = 0;
        } else {
            particle->anim = anim;
            particle->nextAnim = anim;
        }
        matrix = &particle->clump->frame->modelling;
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
            matrix->right.x = 1.0f - (square.y + square.z);
            matrix->right.y = cross.z + scaledW.z;
            matrix->right.z = cross.y - scaledW.y;
            matrix->up.x = cross.z - scaledW.z;
            matrix->up.y = 1.0f - (square.z + square.x);
            matrix->up.z = cross.x + scaledW.x;
            matrix->at.x = cross.y + scaledW.y;
            matrix->at.y = cross.x - scaledW.x;
            matrix->at.z = 1.0f - (square.x + square.y);
            matrix->pos.x = 0.0f;
            matrix->pos.y = 0.0f;
            matrix->pos.z = 0.0f;
            matrix->flags = 3;
        } while (0);
        matrix->pos = work->pos;
        RwMatrixOptimize(matrix, NULL);
        work->stat = 1;
    }
    if (work->stat == 1) {
        disp = FIFO_GetAddress(FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[part][2]])));
        shown = (MeffectParticle *)B3D_GetParticle(work->handle);
        shown->flags |= 0x10;
        for (n = 0; n < disp->count; n++) {
            key = (MeffectDispKey *)((u8 *)disp + disp->keyOfs);
            node = (MeffectDispNode *)((u8 *)disp + disp->nodeOfs) + n;
            for (k = 0; k < node->num; k++) {
                if (key[node->first + k].frame == work->frame) {
                    if (key[node->first + k].hide == 0) {
                        B3D_ParticleSetNodeDisp(work->handle, node->node, 1);
                        flags = B3D_ParticleGetEmitterFlags(work->handle, node->node);
                        B3D_ParticleSetEmitterFlags(work->handle, node->node, flags & 0xFFFFFFF7);
                    } else {
                        B3D_ParticleSetNodeDisp(work->handle, node->node, 0);
                        flags = B3D_ParticleGetEmitterFlags(work->handle, node->node);
                        B3D_ParticleSetEmitterFlags(work->handle, node->node, flags | 8);
                    }
                }
            }
        }
        shown->time = (f32)(work->frame * SYS_GetVsyncVal()) / 60.0f;
    }
    if (work->stat == 2) {
        ((MeffectParticle *)B3D_GetParticle(work->handle))->flags &= ~0x10;
    }
    if (work->stat == 0xFE) {
        B3D_DelParticle(work->handle);
        i = work->handle;
        D_006562A0[i] = 0;
        work->stat = 0xFF;
    }
}
