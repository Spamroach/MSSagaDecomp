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
typedef struct B3dMatAlphaParam {
    s32 alpha;
    s32 materialID;
} B3dMatAlphaParam;
extern s32 strcmp(const char *s1, const char *s2);
extern s32 RpUserDataArrayGetInt(void *userData, s32 index);
extern char *RpUserDataArrayGetName(void *userData);
extern s32 RpMaterialGetUserDataArrayCount(void *material);
extern void *RpMaterialGetUserDataArray(void *material, s32 index);
/* code */
/* Atomic callback: sets the alpha of the materials whose "materialID" user data equals param->materialID. */
void *func_001202D8(void *atomic, void *data)
{
    B3dRpGeometry *geometry = ((B3dGeomAtomic *)atomic)->geometry;
    s32 alpha = ((B3dMatAlphaParam *)data)->alpha;
    s32 materialID = ((B3dMatAlphaParam *)data)->materialID;
    B3dRpMaterial *material;
    B3dRwRGBA color;
    void *userData;
    s32 numMaterials;
    s32 count;
    s32 i;
    s32 j;

    if (geometry != NULL) {
        numMaterials = geometry->numMaterials;
        for (i = 0; i < numMaterials; i++) {
            material = geometry->materials[i];
            count = RpMaterialGetUserDataArrayCount(material);
            for (j = 0; j < count; j++) {
                userData = RpMaterialGetUserDataArray(material, j);
                if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0) {
                    if (RpUserDataArrayGetInt(userData, 0) == materialID) {
                        color = material->color;
                        color.alpha = alpha;
                        material->color = color;
                    }
                    break;
                }
            }
        }
    }
    return atomic;
}
