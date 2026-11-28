#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dPrtEmitterClass { u8 pad0[0x10]; void *propTab; } B3dPrtEmitterClass;
typedef struct B3dPrtEmitter { s32 unk0; s32 flags; u8 pad8[4]; B3dPrtEmitterClass *emtClass; } B3dPrtEmitter;
extern B3dPrtEmitter *RpPrtStdAtomicGetEmitter(void *atomic);
extern s32 RpPrtStdPropTabGetPropOffset(void *propTab, s32 propID);
/* code */
/* Atomic iterator callback: scales a particle emitter's size properties by scale[0] (x) and scale[1] (y). */
void *func_00120910(void *atomic, f32 *scale)
{
    B3dPrtEmitter *emitter = RpPrtStdAtomicGetEmitter(atomic);
    u32 offset;
    f32 *prop;

    if (emitter != NULL) {
        offset = RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 5);
        if (offset != 0xFFFFFFFF) {
            prop = (f32 *)((u8 *)emitter + offset);
            prop[0] *= scale[0];
            prop[1] *= scale[1];
            prop[4] *= scale[0];
            prop[5] *= scale[1];
            return atomic;
        }
        offset = RpPrtStdPropTabGetPropOffset(emitter->emtClass->propTab, 1);
        if (offset != 0xFFFFFFFF) {
            prop = (f32 *)((u8 *)emitter + offset);
            prop[29] *= scale[0];
            prop[30] *= scale[1];
            return atomic;
        }
    }
    return atomic;
}
