#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dNamedTexture {
    u8 pad0[0x10];
    char name[32];
} B3dNamedTexture;
extern void func_00121FE8(const char *fmt, ...);
extern void *RpMaterialSetTexture(void *material, void *texture);
extern void *RwTexDictionaryGetCurrent(void);
extern void *RwTexDictionaryFindNamedTexture(void *dict, const char *name);
/* code */
/* Material callback: replaces the material's texture with the same-named texture of the current dictionary. */
void *func_00120850(void *material, void *data)
{
    B3dNamedTexture *texture = *(B3dNamedTexture **)material;
    char *name;
    void *dict;
    void *found;

    if (texture != NULL) {
        name = texture->name;
        if (name == NULL || name[0] == '\0') {
            func_00121FE8("MaterialReadTextureSubCB:: name error \n");
        }
        dict = RwTexDictionaryGetCurrent();
        if (dict == NULL) {
            func_00121FE8("MaterialReadTextureSubCB:: dic == NULL\n");
        }
        found = RwTexDictionaryFindNamedTexture(dict, name);
        if (found != NULL) {
            RpMaterialSetTexture(material, found);
        } else {
            func_00121FE8("MaterialReadTextureSubCB:: name:%s\n", name);
        }
    }
    return material;
}
