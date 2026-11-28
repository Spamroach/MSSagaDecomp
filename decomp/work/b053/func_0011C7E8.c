#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct RwGlobalsDevice {
    u8 pad0[0x20];
    s32 (*fpRenderStateSet)(s32 state, void *value);
    s32 (*fpRenderStateGet)(s32 state, void *value);
    u8 pad28[0xC];
    s32 (*fpIm2DRenderIndexedPrimitive)(s32 primType, void *vertices, s32 numVertices, u16 *indices, s32 numIndices);
} RwGlobalsDevice;
extern RwGlobalsDevice ourGlobals;
/* code */
/* Sets render state 12 (vertex alpha enable) to the given value unless it already has it. */
void func_0011C7E8(s32 value)
{
    s32 current;

    ourGlobals.fpRenderStateGet(12, &current);
    if (current != value) {
        ourGlobals.fpRenderStateSet(12, (void *)value);
    }
}
