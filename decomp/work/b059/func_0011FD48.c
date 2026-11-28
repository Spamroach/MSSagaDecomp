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
extern u32 RwStreamRead(void *stream, void *buffer, u32 length);
extern s32 func_0011FF58(void *atomic, s32 value);
extern s32 func_0011FEC8(void *atomic, u16 value);
extern s32 func_0011FF10(void *atomic, u8 value);
extern s32 func_0011FFA0(void *atomic, f32 value);
extern s32 func_0011FFF0(void *atomic, AtomicExtPair pair);
/* code */
/* Atomic plugin stream reader: reads the 0x14-byte extension data and applies each field. */
void *func_0011FD48(void *stream, s32 length, void *object, s32 offset, s32 size)
{
    AtomicExtData data;

    if (RwStreamRead(stream, &data, sizeof(AtomicExtData)) != sizeof(AtomicExtData)) {
        return NULL;
    }
    func_0011FF58(object, data.unk0);
    func_0011FEC8(object, data.unk4);
    func_0011FF10(object, data.unk6);
    func_0011FFA0(object, data.unk8);
    func_0011FFF0(object, data.unkC);
    return stream;
}
