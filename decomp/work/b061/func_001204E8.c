#include "common.h"
#include "game_decls.h"
/* decls */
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
/* code */
/* Atomic callback: sets the alpha of every material of the atomic's geometry to *data. */
void *func_001204E8(void *atomic, void *data)
{
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    s32 alpha = *(s32 *)data;
    B3dRpMaterial *material;
    B3dRwRGBA color;
    s32 numMaterials;
    s32 i;

    if (geometry != NULL) {
        numMaterials = geometry->numMaterials;
        for (i = 0; i < numMaterials; i++) {
            material = geometry->materials[i];
            color = material->color;
            color.alpha = alpha;
            material->color = color;
        }
    }
    return atomic;
}
