#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dParticle { void *clump; } B3dParticle;
extern B3dParticle *B3D_GetParticle(s32 handle);
extern void func_00121FE8(const char *fmt, ...);
typedef struct B3dPrtEmitter { s32 unk0; s32 flags; } B3dPrtEmitter;
extern void *func_0011BF18(void *clump);
extern void *func_0011C238(void *hierarchy, s32 nodeID);
extern void *func_00120050(void *frame);
extern B3dPrtEmitter *RpPrtStdAtomicGetEmitter(void *atomic);
/* code */
/* Returns the emitter flags of a particle node's atomic (0 on error). */
s32 B3D_ParticleGetEmitterFlags(s32 handle, s32 nodeID)
{
    void *hierarchy;
    void *frame;
    void *atomic;
    B3dPrtEmitter *emitter;

    hierarchy = func_0011BF18(B3D_GetParticle(handle)->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                emitter = RpPrtStdAtomicGetEmitter(atomic);
                if (emitter != NULL) {
                    return emitter->flags;
                } else {
                    func_00121FE8("B3D_ParticleGetEmitterFlags::handle[%d] nodeID[%d] error1 \n", handle, nodeID);
                }
            } else {
                func_00121FE8("B3D_ParticleGetEmitterFlags::handle[%d] nodeID[%d] error2 \n", handle, nodeID);
            }
        } else {
            func_00121FE8("B3D_ParticleGetEmitterFlags::frame == NULL \n");
        }
    } else {
        func_00121FE8("B3D_ParticleGetEmitterFlags::hierarchy == NULL \n");
    }
    return 0;
}
