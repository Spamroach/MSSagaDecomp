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
extern void *func_00120850(void *material, void *data);
extern void *RpGeometryForAllMaterials(void *geometry, void *(*callback)(void *material, void *data), void *data);
/* code */
/* Atomic callback: re-binds the textures of all materials of the atomic's geometry by name. */
void *func_00120810(void *atomic, void *data)
{
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;

    if (geometry != NULL) {
        RpGeometryForAllMaterials(geometry, func_00120850, data);
    }
    return atomic;
}
