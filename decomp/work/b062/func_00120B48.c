#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dMorphGeometry { u8 pad0[0x18]; s32 numMorphTargets; } B3dMorphGeometry;
typedef struct B3dMorphAtomic { u8 pad0[0x18]; B3dMorphGeometry *geometry; } B3dMorphAtomic;
typedef struct B3dMorphKeys { s32 *targets; f32 *times; } B3dMorphKeys;
extern void *RpMorphGeometrySetInterpolator(B3dMorphGeometry *geometry, s32 interpNum, s32 startKey, s32 endKey, f32 time);
extern void *RpMorphAtomicSetCurrentInterpolator(B3dMorphAtomic *atomic, s32 interpNum);
/* code */
/* Atomic iterator callback: builds a looping chain of morph interpolators from a key list and restarts it. */
B3dMorphAtomic *func_00120B48(B3dMorphAtomic *atomic, B3dMorphKeys *keys)
{
    B3dMorphGeometry *geometry = atomic->geometry;
    s32 count;
    s32 i;

    if (geometry != NULL && (count = geometry->numMorphTargets) >= 2) {
        for (i = 0; i < count - 1; i++) {
            RpMorphGeometrySetInterpolator(geometry, i, keys->targets[i], keys->targets[i + 1], keys->times[i]);
        }
        RpMorphGeometrySetInterpolator(geometry, i, keys->targets[i], keys->targets[0], keys->times[i]);
        RpMorphAtomicSetCurrentInterpolator(atomic, 0);
    }
    return atomic;
}
