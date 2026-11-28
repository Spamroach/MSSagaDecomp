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
/* Material callback: sets the material's alpha when param->materialID is -1 or matches its "materialID" user data. */
void *func_00120400(void *mat, void *data)
{
    s32 materialID = ((B3dMatAlphaParam *)data)->materialID;
    s32 alpha = ((B3dMatAlphaParam *)data)->alpha;
    B3dRwRGBA color;
    void *userData;
    s32 count;
    s32 j;

    if (materialID == -1) {
        color = ((B3dRpMaterial *)mat)->color;
        color.alpha = alpha;
        ((B3dRpMaterial *)mat)->color = color;
    } else {
        count = RpMaterialGetUserDataArrayCount(mat);
        j = 0;
        while (j < count) {
            userData = RpMaterialGetUserDataArray(mat, j);
            if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0
                && RpUserDataArrayGetInt(userData, 0) == materialID) {
                color = ((B3dRpMaterial *)mat)->color;
                color.alpha = alpha;
                ((B3dRpMaterial *)mat)->color = color;
                break;
            }
            j++;
        }
    }
    return mat;
}
