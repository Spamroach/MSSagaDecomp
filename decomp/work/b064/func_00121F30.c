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
extern void func_0011C630(s32 value);
extern void func_0011C688(s32 value);
extern void func_0011C738(s32 value);
extern void func_0011C790(s32 value);
extern void func_0011C7E8(s32 value);
extern void func_0011C840(s32 value);
extern void func_0011C898(s32 value);
extern void func_0011C8F0(s32 value);
/* code */
/* Sets the default RenderWare render states used for 2D drawing. */
void func_00121F30(void)
{
    ourGlobals.fpRenderStateSet(1, (void *)0);
    ourGlobals.fpRenderStateSet(0x14, (void *)2);
    func_0011C630(1);
    func_0011C840(6);
    func_0011C688(2);
    func_0011C898(1);
    func_0011C8F0(2);
    func_0011C738(5);
    func_0011C790(6);
    func_0011C7E8(0);
    ourGlobals.fpRenderStateSet(0xE, (void *)0);
    ourGlobals.fpRenderStateSet(0x10, (void *)1);
    ourGlobals.fpRenderStateSet(0x11, (void *)1);
}
