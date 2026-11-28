#include "common.h"
#include "game_decls.h"
/* decls */
extern void *RwTexDictionaryStreamRead(void *stream);
/* code */
/* Reads a texture dictionary from an in-memory RW chunk into a slot (a free one if handle < 0); returns the handle or -1. */
s32 B3D_SetTextureDictionary(B3dChunkHeader *data, s32 handle)
{
    B3dRwMemory memory;
    void *stream;
    void *texDic;
    s32 i;

    if (handle >= D_00443104) {
        func_00121FE8("B3D_SetTextureDictionary::handle = %d \n", handle);
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_00443104; i++) {
            if (D_004430D4[i].unk0 == NULL) {
                handle = i;
                break;
            }
        }
        if (handle < 0) {
            func_00121FE8("B3D_SetTextureDictionary::No Space TextureDictionary %d\n", handle);
            return -1;
        }
    }
    if (D_004430D4[handle].unk0 != NULL) {
        func_00121FE8("B3D_SetTextureDictionary::texDic Used %d\n", handle);
        return -1;
    }
    memory.start = data;
    memory.length = data->length + 0xC;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetTextureDictionary::RwStreamOpen ERROR %d\n", handle);
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x16, NULL, NULL) == 0) {
        func_00121FE8("B3D_SetTextureDictionary::RwStreamFindChunk error %d\n", handle);
        return -1;
    }
    texDic = RwTexDictionaryStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (texDic == NULL) {
        func_00121FE8("B3D_SetTextureDictionary::RwTexDictionaryStreamRead error %d\n", handle);
        return -1;
    }
    D_004430D4[handle].unk0 = texDic;
    return handle;
}
