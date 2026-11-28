#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefSwEffectWork { u8 pad0[0x36]; u16 type; s32 *typeEntry; u8 pad3C[4]; s16 state; u8 pad42[6]; u16 unk48; u8 pad4A[0x1A8]; s16 trigger; u8 pad1F4[4]; } SwefSwEffectWork;
extern Task *D_0028588C;
/* code */
/* Signals the running switch effect to proceed; returns 0 when no effect is running. */
s32 SWEF_SwEffectTrigger(void)
{
    if (D_0028588C == NULL) {
        return 0;
    }
    ((SwefSwEffectWork *)D_0028588C->state)->trigger = 1;
    return 1;
}
