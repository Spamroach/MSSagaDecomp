#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_00285E8C;
extern void *func_0011FCB0(void *object, s32 offset, s32 size);
extern void *func_0011FCE8(void *object, s32 offset, s32 size);
extern void *func_0011FCF0(void *dst, const void *src, s32 offset, s32 size);
extern void *func_0011FD48(void *stream, s32 length, void *object, s32 offset, s32 size);
extern void *func_0011FDD0(void *stream, s32 length, const void *object, s32 offset, s32 size);
extern s32 func_0011FE40(const void *object, s32 offset, s32 size);
extern s32 RpAtomicRegisterPlugin(s32 size, u32 pluginID,
                                  void *(*ctor)(void *, s32, s32),
                                  void *(*dtor)(void *, s32, s32),
                                  void *(*copy)(void *, const void *, s32, s32));
extern s32 RpAtomicRegisterPluginStream(u32 pluginID,
                                        void *(*read)(void *, s32, void *, s32, s32),
                                        void *(*write)(void *, s32, const void *, s32, s32),
                                        s32 (*getSize)(const void *, s32, s32));
/* code */
/* Registers the game's 0x14-byte atomic plugin and its stream callbacks. */
s32 func_0011FE48(void)
{
    D_00285E8C = RpAtomicRegisterPlugin(0x14, 0xFFFF, func_0011FCB0, func_0011FCE8, func_0011FCF0);
    if (D_00285E8C < 0) {
        return 0;
    }
    return RpAtomicRegisterPluginStream(0xFFFF, func_0011FD48, func_0011FDD0, func_0011FE40) == D_00285E8C;
}
