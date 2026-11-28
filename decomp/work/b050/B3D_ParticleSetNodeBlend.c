#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dParticle { void *clump; } B3dParticle;
extern B3dParticle *B3D_GetParticle(s32 handle);
extern void func_00121FE8(const char *fmt, ...);
extern void *func_0011BF18(void *clump);
extern void *func_0011C238(void *hierarchy, s32 nodeID);
extern void *func_00120050(void *frame);
extern void *RpClumpForAllAtomics(void *clump, void *(*callback)(void *atomic, void *data), void *data);
extern void *func_00120AC8(void *atomic, void *data);
/* code */
/* Sets the blend mode of a particle's atomics (all when nodeID is -1, else one node). */
s32 B3D_ParticleSetNodeBlend(s32 handle, s32 nodeID, u8 blend)
{
    B3dParticle *particle;
    void *hierarchy;
    void *frame;
    void *atomic;
    u8 blendArg;

    blendArg = blend;
    particle = B3D_GetParticle(handle);
    if (nodeID == -1) {
        RpClumpForAllAtomics(particle->clump, func_00120AC8, &blendArg);
        return 1;
    }
    hierarchy = func_0011BF18(particle->clump);
    if (hierarchy != NULL) {
        frame = func_0011C238(hierarchy, nodeID);
        if (frame != NULL) {
            atomic = func_00120050(frame);
            if (atomic != NULL) {
                func_00120AC8(atomic, &blendArg);
                return 1;
            }
        }
    }
    func_00121FE8("B3D_ParticleSetNodeBlend::error handle = %d nodeID = %d\n", handle, nodeID);
    return -1;
}
