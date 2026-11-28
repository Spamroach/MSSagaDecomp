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
/* Atomic plugin constructor: clears the game's extension data. */
void *func_0011FCB0(void *object, s32 offset, s32 size)
{
    if (D_00285E8C > 0) {
        AtomicExtData *ext = ATOMIC_EXT(object);
        AtomicExtData *extTail;

        ext->unk0 = 0;
        ext->unk4 = 0;
        ext->unk6 = 0;
        extTail = ATOMIC_EXT(object);
        extTail->unk8 = 0;
        extTail->unkC.a = 0;
        extTail->unkC.b = 0;
    }
    return object;
}
