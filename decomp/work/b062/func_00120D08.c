#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dMorphGeometry { u8 pad0[0x18]; s32 numMorphTargets; } B3dMorphGeometry;
typedef struct B3dMorphAtomic { u8 pad0[0x18]; B3dMorphGeometry *geometry; } B3dMorphAtomic;
typedef struct B3dMorphInterpolator { s32 flags; s16 startMorphTarget; s16 endMorphTarget; f32 time; f32 recipTime; void *atomic; } B3dMorphInterpolator;
extern B3dMorphInterpolator *RpMorphGeometryGetInterpolator(B3dMorphGeometry *geometry, s32 interpNum);
/* code */
/* Atomic iterator callback: sums the durations of a morph atomic's interpolators; stops at the first morph atomic. */
B3dMorphAtomic *func_00120D08(B3dMorphAtomic *atomic, f32 *total)
{
    B3dMorphGeometry *geometry = atomic->geometry;
    s32 count;
    s32 i;

    *total = 0.0f;
    if (geometry != NULL && (count = geometry->numMorphTargets) != 0) {
        for (i = 0; i < count - 1; i++) {
            *total += RpMorphGeometryGetInterpolator(geometry, i)->time;
        }
        return NULL;
    }
    return atomic;
}
