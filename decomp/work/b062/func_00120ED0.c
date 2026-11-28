#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct B3dPrtEmitterClass { u8 pad0[0x10]; void *propTab; } B3dPrtEmitterClass;
typedef struct B3dPrtEmitter { s32 unk0; s32 flags; u8 pad8[4]; B3dPrtEmitterClass *emtClass; } B3dPrtEmitter;
extern B3dPrtEmitter *RpPrtStdAtomicGetEmitter(void *atomic);
/* code */
/* Atomic iterator callback: sets the particle emitter's flags word to *flags. */
void *func_00120ED0(void *atomic, s32 *flags)
{
    B3dPrtEmitter *emitter = RpPrtStdAtomicGetEmitter(atomic);
    s32 value = *flags;

    if (emitter != NULL) {
        emitter->flags = value;
    }
    return atomic;
}
