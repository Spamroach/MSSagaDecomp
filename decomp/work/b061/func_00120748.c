#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dMatTextureParam {
    void *texture;
    s32 materialID;
} B3dMatTextureParam;
extern s32 strcmp(const char *s1, const char *s2);
extern s32 RpUserDataArrayGetInt(void *userData, s32 index);
extern char *RpUserDataArrayGetName(void *userData);
extern s32 RpMaterialGetUserDataArrayCount(void *material);
extern void *RpMaterialGetUserDataArray(void *material, s32 index);
extern void *RpMaterialSetTexture(void *material, void *texture);
/* code */
/* Material callback: sets param->texture on the material if its "materialID" user data equals param->materialID. */
void *func_00120748(void *material, void *data)
{
    B3dMatTextureParam *param = data;
    void *userData;
    s32 count;
    s32 j;

    count = RpMaterialGetUserDataArrayCount(material);
    for (j = 0; j < count; j++) {
        userData = RpMaterialGetUserDataArray(material, j);
        if (strcmp(RpUserDataArrayGetName(userData), "materialID") == 0
            && RpUserDataArrayGetInt(userData, 0) == param->materialID) {
            RpMaterialSetTexture(material, param->texture);
        }
    }
    return material;
}
