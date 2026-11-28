#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct AtomicExtPair {
    s32 a;
    s32 b;
} AtomicExtPair;
typedef struct B3dTexUV {
    f32 u;
    f32 v;
} B3dTexUV;
typedef struct B3dRwRGBA {
    u8 red;
    u8 green;
    u8 blue;
    u8 alpha;
} B3dRwRGBA;
typedef struct B3dRpMaterial {
    void *texture;
    B3dRwRGBA color;
} B3dRpMaterial;
typedef struct B3dRpGeometry {
    u8 pad0[0x14];
    s32 numVertices;
    u8 pad18[8];
    B3dRpMaterial **materials;
    s32 numMaterials;
    u8 pad28[0xC];
    B3dTexUV *texCoords;
} B3dRpGeometry;
typedef struct B3dGeomAtomic {
    u8 pad0[0x18];
    B3dRpGeometry *geometry;
} B3dGeomAtomic;
extern void func_00121FE8(const char *fmt, ...);
extern void *RpGeometryLock(void *geometry, s32 lockMode);
extern void *RpGeometryUnlock(void *geometry);
/* code */
/* Atomic callback: adds the UV delta (data) to the atomic's scroll offset (wrapped to [-2,2]) and to every texture coordinate. */
void *func_00120100(void *atomic, void *data)
{
    B3dTexUV *delta = data;
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    B3dTexUV *offset;
    B3dTexUV *uv;
    s32 numVertices;
    s32 i;

    if (geometry == NULL) {
        return atomic;
    }
    offset = (B3dTexUV *)((AtomicExtPair *(*)())func_00120030)(); /* called without the atomic argument, as in the original */
    offset->u += delta->u;
    offset->v += delta->v;
    if (offset->u > 2.0f) {
        delta->u = offset->u - 4.0f;
        offset->u += delta->u;
    } else if (offset->u < -2.0f) {
        delta->u = offset->u + 4.0f;
        offset->u += delta->u;
    }
    if (offset->v > 2.0f) {
        delta->v = offset->v - 4.0f;
        offset->v += delta->v;
    } else if (offset->v < -2.0f) {
        delta->v = offset->v + 4.0f;
        offset->v += delta->v;
    }
    uv = geometry->texCoords;
    if (uv == NULL) {
        return atomic;
    }
    numVertices = geometry->numVertices;
    if (RpGeometryLock(geometry, 0x10) != NULL) {
        for (i = 0; i < numVertices; i++) {
            uv->u += delta->u;
            uv->v += delta->v;
            uv++;
        }
        RpGeometryUnlock(geometry);
    } else {
        func_00121FE8("AtomicAddTextureUVs:\x83W\x83I\x83\x81\x83g\x83\x8a\x82\xcc\x83\x8d\x83" "b\x83N\x82\xc9\x8e\xb8\x94s\x82\xb5\x82\xdc\x82\xb5\x82\xbd\n");
        return NULL;
    }
    return atomic;
}
