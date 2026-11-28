#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwSphereShape {
    f32 x;
    f32 y;
    f32 z;
    f32 radius;
} RwSphereShape;
typedef struct RpMorphTargetShape {
    void *parent;
    RwSphereShape boundingSphere;
    void *verts;
    void *normals;
} RpMorphTargetShape;
typedef struct RpGeometryShape {
    u8 pad0[0x18];
    s32 numMorphTargets;
    u8 pad1C[0x5C - 0x1C];
    RpMorphTargetShape *morphTarget;
} RpGeometryShape;
typedef struct RpAtomicShape {
    u8 pad0[0x18];
    RpGeometryShape *geometry;
    RwSphereShape boundingSphere;
    u8 pad2C[0x4C - 0x2C];
    s32 interpFlags;
} RpAtomicShape;
extern s32 RpDMorphGeometryGetNumDMorphTargets(RpGeometryShape *geometry);
extern void *RpDMorphGeometryGetDMorphTarget(RpGeometryShape *geometry, s32 index);
extern RwSphereShape *RpDMorphTargetGetBoundingSphere(void *dmorphTarget);
extern void _rpAtomicResyncInterpolatedSphere(RpAtomicShape *atomic);
/* code */
/* Atomic callback: sets the atomic's bounding radius to the largest radius of its morph targets and delta-morph targets. */
void *func_0011FB90(void *object, void *data)
{
    RpAtomicShape *atomic = (RpAtomicShape *)object;
    RpGeometryShape *geometry = atomic->geometry;
    RwSphereShape *sphere;
    void *target;
    f32 radius;
    s32 count;
    s32 i;

    if (geometry == NULL) {
        return atomic;
    }
    count = geometry->numMorphTargets;
    radius = 0.0f;
    sphere = &atomic->boundingSphere;
    for (i = 0; i < count; i++) {
        if (radius < geometry->morphTarget[i].boundingSphere.radius) {
            radius = geometry->morphTarget[i].boundingSphere.radius;
        }
    }
    count = RpDMorphGeometryGetNumDMorphTargets(geometry);
    for (i = 0; i < count; i++) {
        target = RpDMorphGeometryGetDMorphTarget(geometry, i);
        if (radius < RpDMorphTargetGetBoundingSphere(target)->radius) {
            radius = RpDMorphTargetGetBoundingSphere(target)->radius;
        }
    }
    if (atomic->interpFlags & 2) {
        _rpAtomicResyncInterpolatedSphere(atomic);
    }
    sphere->radius = radius;
    return atomic;
}
