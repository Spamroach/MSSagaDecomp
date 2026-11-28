#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_00285E8C;
typedef struct AtomicExtPair {
    s32 a;
    s32 b;
} AtomicExtPair;
typedef struct AtomicExtData {
    s32 unk0;
    u16 unk4;
    u8 unk6;
    u8 pad7;
    f32 unk8;
    AtomicExtPair unkC;
} AtomicExtData;
#define ATOMIC_EXT(atomic) ((AtomicExtData *)((u8 *)(atomic) + D_00285E8C))
/* code */
/* Atomic plugin copy constructor: copies the extension data from src to dst. */
void *func_0011FCF0(void *dst, const void *src, s32 offset, s32 size)
{
    AtomicExtData *dstExt = ATOMIC_EXT(dst);
    AtomicExtData *srcExt = ATOMIC_EXT(src);

    dstExt->unk0 = srcExt->unk0;
    dstExt->unk4 = srcExt->unk4;
    dstExt->unk6 = srcExt->unk6;
    ATOMIC_EXT(dst)->unk8 = ATOMIC_EXT(src)->unk8;
    ATOMIC_EXT(dst)->unkC = ATOMIC_EXT(src)->unkC;
    return dst;
}
