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
/* Sets the 16-bit field at +4 of the atomic plugin data. */
s32 func_0011FEC8(void *atomic, u16 value)
{
    if (D_00285E8C > 0) {
        ATOMIC_EXT(atomic)->unk4 = value;
        return 1;
    }
    return 0;
}
