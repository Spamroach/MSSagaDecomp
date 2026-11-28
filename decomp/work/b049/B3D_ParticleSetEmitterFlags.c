#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dV3d { f32 x; f32 y; f32 z; } B3dV3d;
typedef struct B3dMatrix { B3dV3d right; u32 flags; B3dV3d up; u32 pad1C; B3dV3d at; u32 pad2C; B3dV3d pos; u32 pad3C; } B3dMatrix;
typedef struct B3dFrame { u8 pad0[4]; struct B3dFrame *parent; u8 pad8[8]; B3dMatrix modelling; } B3dFrame;
typedef struct B3dClump { u8 pad0[4]; B3dFrame *frame; } B3dClump;
typedef struct B3dAnimInterp { u8 pad0[0x20]; s32 maxKeyFrameSize; } B3dAnimInterp;
typedef struct B3dHAnimHierarchy { s32 flags; u8 pad4[0x1C]; B3dAnimInterp *interp; } B3dHAnimHierarchy;
typedef struct B3dParticle { B3dClump *clump; struct B3dParticle *next; u8 pad8[2]; s16 unkA; u8 padC[4]; B3dHAnimHierarchy *hierarchy[3]; s16 unk1C; s16 unk1E; u8 pad20[0x10]; } B3dParticle;
extern void func_00121FE8(const char *fmt, ...);
extern B3dParticle *D_004430E4;
extern B3dParticle *B3D_GetParticle(s32 handle);
extern s32 D_00443114;
typedef struct B3dPrtEmitterClass { u8 pad0[0x10]; void *propTab; } B3dPrtEmitterClass;
typedef struct B3dPrtEmitter { s32 unk0; s32 flags; u8 pad8[4]; B3dPrtEmitterClass *emtClass; } B3dPrtEmitter;
extern B3dHAnimHierarchy *func_0011BF18(B3dClump *clump);
extern B3dFrame *func_0011C238(B3dHAnimHierarchy *hierarchy, s32 nodeID);
extern void *func_00120050(B3dFrame *frame);
extern B3dPrtEmitter *RpPrtStdAtomicGetEmitter(void *atomic);
extern B3dClump *RpClumpForAllAtomics(B3dClump *clump, void *(*callback)(void *atomic, void *data), void *data);
extern void *func_00120ED0(void *atomic, void *data);
/* code */
/* Sets the emitter flags of one particle node (or of every emitter atomic when nodeID is -1). */
s32 B3D_ParticleSetEmitterFlags(s32 handle, s32 nodeID, s32 flags)
{
    B3dParticle *particle;
    B3dHAnimHierarchy *hierarchy;
    B3dFrame *frame;
    void *atomic;
    B3dPrtEmitter *emitter;

    particle = B3D_GetParticle(handle);
    if (nodeID == -1) {
        RpClumpForAllAtomics(particle->clump, func_00120ED0, &flags);
        return 1;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                emitter = RpPrtStdAtomicGetEmitter(atomic);
                if (emitter != NULL) {
                    emitter->flags = flags;
                    return 1;
                } else {
                    func_00121FE8("B3D_ParticleSetEmitterFlags::emitter == NULL \n");
                }
            } else {
                func_00121FE8("B3D_ParticleSetEmitterFlags::atomic == NULL \n");
            }
        } else {
            func_00121FE8("B3D_ParticleSetEmitterFlags:: nodeID error \n");
        }
    } else {
        func_00121FE8("B3D_ParticleSetEmitterFlags::  hierarchy == NULL\n");
    }
    return -1;
}
