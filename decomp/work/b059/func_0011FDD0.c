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
extern void *RwStreamWrite(void *stream, const void *buffer, u32 length);
/* code */
/* Atomic plugin stream writer: writes the 0x14-byte extension data. */
void *func_0011FDD0(void *stream, s32 length, const void *object, s32 offset, s32 size)
{
    AtomicExtData data;
    AtomicExtData *ext = ATOMIC_EXT(object);

    data.unk0 = ext->unk0;
    data.unk4 = ext->unk4;
    data.unk6 = ext->unk6;
    data.unk8 = ext->unk8;
    data.unkC = ext->unkC;
    if (RwStreamWrite(stream, &data, sizeof(AtomicExtData)) == NULL) {
        return NULL;
    }
    return stream;
}
