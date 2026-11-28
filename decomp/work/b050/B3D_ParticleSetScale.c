#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dParticle { void *clump; } B3dParticle;
extern B3dParticle *B3D_GetParticle(s32 handle);
extern void func_00121FE8(const char *fmt, ...);
typedef struct B3dParticleScale { f32 x; f32 y; } B3dParticleScale;
typedef struct B3dPrtSizeProp { f32 startX; f32 startY; u8 pad8[8]; f32 endX; f32 endY; } B3dPrtSizeProp;
typedef struct B3dPrtStdProp { u8 pad0[0x74]; f32 sizeX; f32 sizeY; } B3dPrtStdProp;
extern void *B3D_ParticleGetEmitterProperty(s32 handle, s32 nodeID, s32 propId);
extern void *RpClumpForAllAtomics(void *clump, void *(*callback)(void *atomic, void *data), void *data);
extern void *func_00120910(void *atomic, void *data);
/* code */
/* Scales a particle's emitter size (all atomics when nodeID is -1, else one node's size property). */
void B3D_ParticleSetScale(s32 handle, s32 nodeID, f32 scaleX, f32 scaleY)
{
    B3dParticleScale scale;
    B3dPrtSizeProp *size;
    B3dPrtStdProp *std;

    if (nodeID == -1) {
        scale.x = scaleX;
        scale.y = scaleY;
        RpClumpForAllAtomics(B3D_GetParticle(handle)->clump, func_00120910, &scale);
    } else {
        size = B3D_ParticleGetEmitterProperty(handle, nodeID, 5);
        if (size != NULL) {
            size->startX *= scaleX;
            size->startY *= scaleY;
            size->endX *= scaleX;
            size->endY *= scaleY;
        } else {
            std = B3D_ParticleGetEmitterProperty(handle, nodeID, 1);
            if (std != NULL) {
                std->sizeX *= scaleX;
                std->sizeY *= scaleY;
            }
        }
    }
}
