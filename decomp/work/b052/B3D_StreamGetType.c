#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dRwMemory { void *start; u32 length; } B3dRwMemory;
typedef struct B3dRwChunkHeaderInfo { u32 type; u32 length; u32 version; u32 buildNum; s32 isComplex; } B3dRwChunkHeaderInfo;
typedef struct B3dStreamData { u8 *data; u32 size; } B3dStreamData;
extern void *RwStreamOpen(s32 type, s32 accessType, void *data);
extern s32 RwStreamReadChunkHeaderInfo(void *stream, B3dRwChunkHeaderInfo *info);
/* code */
/* Opens a memory stream over a loaded file and reads the type of its first chunk. */
s32 B3D_StreamGetType(B3dStreamData *file, u32 *type)
{
    B3dRwMemory mem;
    B3dRwChunkHeaderInfo info;
    void *stream;

    mem.start = file;
    mem.length = file->size + 0xC;
    stream = RwStreamOpen(3, 1, &mem);
    if (stream != NULL && RwStreamReadChunkHeaderInfo(stream, &info) != 0) {
        *type = info.type;
        return 1;
    }
    return 0;
}
