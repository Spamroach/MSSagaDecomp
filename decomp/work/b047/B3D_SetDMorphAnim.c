#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dChunkHeader { u32 type; u32 length; u32 version; } B3dChunkHeader;
typedef struct B3dRwMemory { u8 *start; u32 length; } B3dRwMemory;
extern void **D_004430CC;
extern s32 D_004430FC;
extern void func_00121FE8(const char *fmt, ...);
extern void *RwStreamOpen(s32 type, s32 accessType, void *data);
extern s32 RwStreamFindChunk(void *stream, u32 type, u32 *lengthOut, u32 *versionOut);
extern s32 RwStreamClose(void *stream, void *data);
extern void *RpDMorphAnimationStreamRead(void *stream);
/* code */
/* Reads a delta-morph animation from an in-memory RW chunk into a slot (handle < 0: first free slot); returns the handle. */
s32 B3D_SetDMorphAnim(B3dChunkHeader *chunk, s32 handle)
{
    void **slot;
    B3dRwMemory memory;
    void *stream;
    s32 i;

    slot = NULL;
    if (handle >= D_004430FC) {
        func_00121FE8("B3D_SetDMorphAnim::handle error\n");
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430FC; i++) {
            slot = &D_004430CC[i];
            if (*slot == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        slot = &D_004430CC[handle];
    }
    if (slot == NULL || *slot != NULL) {
        func_00121FE8("B3D_SetDMorphAnim::handle error %d\n", handle);
        return -1;
    }
    memory.start = (u8 *)chunk;
    memory.length = chunk->length + 12;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetDMorphAnim::RwStreamOpen ERROR\n");
        return -1;
    }
    if (RwStreamFindChunk(stream, 0x1E, NULL, NULL)) {
        *slot = RpDMorphAnimationStreamRead(stream);
    }
    RwStreamClose(stream, &memory);
    if (*slot == NULL) {
        func_00121FE8("B3D_SetDMorphAnim::RpDMorphAnimationStreamRead error\n");
    }
    return handle;
}
