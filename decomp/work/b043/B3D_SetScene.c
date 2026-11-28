#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dStreamMemory {
    void *start;
    u32 length;
} B3dStreamMemory;
extern void *RwTexDictionaryCreate(void);
extern void *RwTexDictionarySetCurrent(void *dict);
extern s32 RwTexDictionaryDestroy(void *dict);
extern void *RpWorldStreamRead(void *stream);
/* code */
/* Reads a scene (RpWorld) from an in-memory RenderWare stream into the given slot (or the first free one), using the given texture dictionary (a temporary one for a negative handle); returns the handle or -1. */
s32 B3D_SetScene(B3dSceneFile *file, s32 texDic, s32 handle)
{
    B3dStreamMemory mem;
    void *stream;
    void *world;
    s32 i;

    if (handle >= D_004430F0) {
        func_00121FE8("B3D_SetScene::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F0; i++) {
            if (D_004430C0[i].unk0 == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_SetScene::No Space sceneData\n");
            return -1;
        }
    }
    if (D_004430C0[handle].unk0 != NULL) {
        func_00121FE8("B3D_SetScene::sceneData[%d] Used\n", handle);
        return -1;
    }
    if (texDic < 0) {
        RwTexDictionarySetCurrent(RwTexDictionaryCreate());
    } else if (texDic >= D_00443104) {
        func_00121FE8("B3D_SetScene::texdicHn invalid. [%d]\n", handle);
    } else if (D_004430D4[texDic].unk0 != NULL) {
        RwTexDictionarySetCurrent(D_004430D4[texDic].unk0);
    } else {
        func_00121FE8("B3D_SetScene::texdicHn invalid. [%d]\n", handle);
    }
    mem.start = file;
    mem.length = file->size + 12;
    stream = RwStreamOpen(3, 1, &mem);
    if (stream == NULL) {
        func_00121FE8("B3D_SetScene::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0xB, NULL, NULL) == 0) {
        func_00121FE8("B3D_SetScene::RwStreamFindChunk error\n");
        return -1;
    }
    world = RpWorldStreamRead(stream);
    RwStreamClose(stream, &mem);
    if (world == NULL) {
        func_00121FE8("B3D_SetScene:: RpWorldStreamRead error\n");
        return -1;
    }
    D_004430C0[handle].unk0 = world;
    if (texDic < 0) {
        RwTexDictionaryDestroy(RwTexDictionaryGetCurrent());
    }
    return handle;
}
