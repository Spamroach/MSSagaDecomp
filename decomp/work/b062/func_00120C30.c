#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dMorphGeometry { u8 pad0[0x18]; s32 numMorphTargets; } B3dMorphGeometry;
typedef struct B3dMorphAtomic { u8 pad0[0x18]; B3dMorphGeometry *geometry; } B3dMorphAtomic;
typedef struct B3dMorphInterpolator { s32 flags; s16 startMorphTarget; s16 endMorphTarget; f32 time; f32 recipTime; void *atomic; } B3dMorphInterpolator;
extern B3dMorphInterpolator *RpMorphGeometryGetInterpolator(B3dMorphGeometry *geometry, s32 interpNum);
extern void *RpMorphAtomicSetCurrentInterpolator(B3dMorphAtomic *atomic, s32 interpNum);
extern void *RpMorphAtomicSetTime(B3dMorphAtomic *atomic, f32 time);
extern void func_00121FE8(const char *fmt, ...);
/* code */
/* Atomic iterator callback: finds the interpolator containing *time and sets the morph position there. */
B3dMorphAtomic *func_00120C30(B3dMorphAtomic *atomic, f32 *timeIn)
{
    B3dMorphGeometry *geometry = atomic->geometry;
    f32 time = *timeIn;
    B3dMorphInterpolator *interp;
    s32 last;
    s32 i;

    if (geometry != NULL) {
        last = geometry->numMorphTargets - 1;
        for (i = 0; i < last; i++) {
            interp = RpMorphGeometryGetInterpolator(geometry, i);
            if (interp != NULL) {
                if (interp->time <= time) {
                    time -= interp->time;
                } else {
                    RpMorphAtomicSetCurrentInterpolator(atomic, i);
                    RpMorphAtomicSetTime(atomic, time);
                    break;
                }
            } else {
                func_00121FE8("AtomicSetTimeInterpolator::inter == NULL\n");
                return atomic;
            }
        }
    }
    return atomic;
}
