#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dAnimation { void *interpInfo; s32 numFrames; s32 flags; f32 duration; } B3dAnimation;
typedef struct B3dChunkHeader { u32 type; u32 length; u32 version; } B3dChunkHeader;
typedef struct B3dRwMemory { u8 *start; u32 length; } B3dRwMemory;
extern B3dAnimation **D_004430C8;
extern s32 D_004430F8;
extern void func_00121FE8(const char *fmt, ...);
extern void *RwStreamOpen(s32 type, s32 accessType, void *data);
extern s32 RwStreamFindChunk(void *stream, u32 type, u32 *lengthOut, u32 *versionOut);
extern s32 RwStreamClose(void *stream, void *data);
extern B3dAnimation *RtAnimAnimationStreamRead(void *stream);
/* code */
/* Reads an animation from an in-memory RW chunk into a slot (handle < 0: first free slot); returns the handle. */
s32 B3D_SetAnimation(B3dChunkHeader *chunk, s32 handle)
{
    B3dAnimation **slot;
    B3dRwMemory memory;
    void *stream;
    s32 i;

    slot = NULL;
    if (handle >= D_004430F8) {
        func_00121FE8("B3D_SetAnimation::handle error\n");
        return -1;
    }
    if (handle < 0) {
        for (i = 0; i < D_004430F8; i++) {
            slot = &D_004430C8[i];
            if (*slot == NULL) {
                handle = i;
                break;
            }
        }
    } else {
        slot = &D_004430C8[handle];
    }
    if (slot == NULL || *slot != NULL) {
        func_00121FE8("B3D_SetAnimation::handle used error\n");
        return -1;
    }
    memory.start = (u8 *)chunk;
    memory.length = chunk->length + 12;
    stream = RwStreamOpen(3, 1, &memory);
    if (stream == NULL) {
        func_00121FE8("B3D_SetAnimation::RwStreamOpen ERROR\n");
        return -1;
    }
    if (!RwStreamFindChunk(stream, 0x1B, NULL, NULL)) {
        func_00121FE8("B3D_SetAnimation::RwStreamFindChunk error\n");
        return -1;
    }
    *slot = RtAnimAnimationStreamRead(stream);
    RwStreamClose(stream, &memory);
    if (*slot == NULL) {
        func_00121FE8("B3D_SetAnimation::RpHAnimAnimationStreamRead error\n");
        return -1;
    }
    return handle;
}
