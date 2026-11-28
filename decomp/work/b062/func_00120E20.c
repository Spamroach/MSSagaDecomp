#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dPrtEmitterClass { u8 pad0[0x10]; void *propTab; } B3dPrtEmitterClass;
typedef struct B3dPrtEmitter { s32 unk0; s32 flags; u8 pad8[4]; B3dPrtEmitterClass *emtClass; } B3dPrtEmitter;
typedef struct B3dSphere { f32 x; f32 y; f32 z; f32 radius; } B3dSphere;
typedef struct B3dPrtAtomic { u8 pad0[0x1C]; B3dSphere boundingSphere; u8 pad2C[0x20]; s32 interpFlags; } B3dPrtAtomic;
extern s32 RpAtomicIsPTank(B3dPrtAtomic *atomic);
extern s32 RpAtomicIsParticleEmitter(B3dPrtAtomic *atomic);
extern void *RpPrtStdAtomicUpdate(B3dPrtAtomic *atomic, void *data);
extern B3dPrtEmitter *RpPrtStdAtomicGetEmitter(void *atomic);
extern void *_rpAtomicResyncInterpolatedSphere(B3dPrtAtomic *atomic);
extern u16 func_0011FEF0(void *atomic);
extern f32 func_0011FFC8(void *atomic);
/* code */
/* Atomic iterator callback: updates a particle atomic and, if B3D flag 0x20 is set, refreshes its bounding radius. */
B3dPrtAtomic *func_00120E20(B3dPrtAtomic *atomic, void *data)
{
    B3dPrtEmitter *emitter;
    B3dSphere *sphere;
    f32 radius;

    if (RpAtomicIsPTank(atomic) || RpAtomicIsParticleEmitter(atomic)) {
        RpPrtStdAtomicUpdate(atomic, data);
    }
    emitter = RpPrtStdAtomicGetEmitter(atomic);
    if (emitter != NULL && (func_0011FEF0(atomic) & 0x20)) {
        if (atomic->interpFlags & 2) {
            _rpAtomicResyncInterpolatedSphere(atomic);
        }
        sphere = &atomic->boundingSphere;
        radius = func_0011FFC8(atomic);
        sphere->radius = radius;
        *(f32 *)((u8 *)emitter + 0x24) = radius;
    }
    return atomic;
}
