#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RwTexDictionarySetCurrent(void *dict);
extern s32 RwTexDictionaryDestroy(void *dict);
/* code */
/* Destroys the texture dictionary in a slot and clears it; returns 1, 0 on destroy failure, -1 on bad handle. */
s32 B3D_DelTextureDictionary(s32 handle)
{
    if (handle >= D_00443104 || handle < 0) {
        func_00121FE8("B3D_DelTextureDictionary::handle error\n");
        return -1;
    }
    RwTexDictionarySetCurrent(NULL);
    if (D_004430D4[handle].unk0 != NULL) {
        if (RwTexDictionaryDestroy(D_004430D4[handle].unk0) == 1) {
            D_004430D4[handle].unk0 = NULL;
        } else {
            func_00121FE8("B3D_DelTextureDictionary::RwTexDictionaryDestroy error %d \n", handle);
            return 0;
        }
    } else {
        func_00121FE8("B3D_DelTextureDictionary::texDicData[handle].texDic == NULL\n");
    }
    return 1;
}
