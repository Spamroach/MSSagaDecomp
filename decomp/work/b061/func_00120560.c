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
typedef struct B3dMatColorParam {
    B3dRwRGBA *color;
    u8 mask;
} B3dMatColorParam;
/* code */
/* Atomic callback: copies the channels selected by param->mask (bit0 R .. bit3 A) of param->color into every material. */
void *func_00120560(void *atomic, void *data)
{
    u8 mask = ((B3dMatColorParam *)data)->mask;
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    B3dRpMaterial *material;
    B3dRwRGBA color;
    s32 i;

    /* data is reused to hold the source color */
    data = ((B3dMatColorParam *)data)->color;

    if (geometry != NULL) {
        for (i = geometry->numMaterials - 1; i >= 0; i--) {
            material = geometry->materials[i];
            if (material != NULL) {
                color = material->color;
                if (mask & 1) {
                    color.red = ((B3dRwRGBA *)data)->red;
                }
                if (mask & 2) {
                    color.green = ((B3dRwRGBA *)data)->green;
                }
                if (mask & 4) {
                    color.blue = ((B3dRwRGBA *)data)->blue;
                }
                if (mask & 8) {
                    color.alpha = ((B3dRwRGBA *)data)->alpha;
                }
                material->color = color;
            }
        }
    }
    return atomic;
}
