#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct MeffectSozai { u8 stat; u8 refCount; u8 pad2[2]; s32 handle; } MeffectSozai;
typedef struct FmapB3dParticleAnim { u8 pad0[0x20]; f32 unk20; f32 unk24; f32 unk28; f32 speed; } FmapB3dParticleAnim;
/* Work of a particle map effect (the start of its MEFFECT slot work). */
typedef struct MeffectParticleWork { u8 stat; u8 unk1; u8 pad2[4]; s16 particle; B3dV3d pos; f32 scale; } MeffectParticleWork;
extern MeffectSozai D_006562C0[0x1B2];
extern u8 D_006562A0[12];
extern const s32 D_005A2A58[][6];
extern const u16 D_005A2538[];
extern void *RwFrameSetIdentity(B3dFrame *frame);
extern void *RwFrameScale(B3dFrame *frame, B3dV3d *scale, s32 combineOp);
extern void func_005674B8(const char *fmt, ...);
/* code */
/* Runs a particle map effect: sets the particle up from the effect's materials, follows its position, deletes it on request (0xFE). */
void func_00563F68(s32 group, MeffectParticleWork *work)
{
    s32 i;
    s32 fifo;
    s32 texDic;
    s32 anim;
    B3dParticle *particle;
    B3dFrame *frame;
    B3dV3d scale;

    if (work->stat == 0) {
        for (i = 11; i >= 0; i--) {
            if (D_006562A0[i] == 0) {
                break;
            }
        }
        if (i >= 0) {
            D_006562A0[i] = 1;
            work->particle = i;
            particle = B3D_GetParticle(work->particle);
            fifo = FIFO_GetHandle(DISC_GetFifoId(D_005A2538[D_005A2A58[group][0]]));
            texDic = D_006562C0[D_005A2A58[group][1]].handle;
            B3D_SetParticle(FIFO_GetAddress(fifo), texDic, work->particle);
            anim = D_005A2A58[group][2];
            particle->unkC = work->unk1;
            particle->unkA |= 0x11;
            if (anim != -1) {
                particle->unk1C = D_006562C0[anim].handle;
                ((FmapB3dParticleAnim *)particle)->unk20 = 0.0f;
                particle->unk1E = -1;
                ((FmapB3dParticleAnim *)particle)->unk24 = B3D_GetAnimationDuration(particle->unk1C);
                ((FmapB3dParticleAnim *)particle)->speed = 1.0f;
                particle->unkA |= 6;
                ((FmapB3dParticleAnim *)particle)->unk28 = 0.0f;
            } else {
                particle->unk1E = particle->unk1C = anim;
            }
            frame = particle->clump->frame;
            RwFrameSetIdentity(frame);
            scale.x = scale.y = scale.z = work->scale;
            RwFrameScale(frame, &scale, 1);
            B3D_ParticleSetScale(particle->unk8, -1, work->scale, work->scale);
            work->stat = 1;
        } else {
            func_005674B8("particle over \n");
        }
    }
    if (work->stat == 1) {
        particle = B3D_GetParticle(work->particle);
        particle->clump->frame->modelling.pos = work->pos;
        RwFrameUpdateObjects((B3dRwFrame *)particle->clump->frame);
    }
    if (work->stat == 0xFE) {
        B3D_DelParticle(work->particle);
        i = work->particle;
        D_006562A0[i] = 0;
        work->stat = 0xFF;
    }
}
