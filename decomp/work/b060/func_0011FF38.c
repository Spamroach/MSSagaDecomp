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
/* Returns the byte at +6 of the atomic plugin data. */
u8 func_0011FF38(void *atomic)
{
    if (D_00285E8C > 0) {
        return ATOMIC_EXT(atomic)->unk6;
    }
    return 0;
}
