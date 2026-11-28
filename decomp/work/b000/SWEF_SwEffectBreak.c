#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct SwefSwEffectWork { u8 pad0[0x36]; u16 type; s32 *typeEntry; u8 pad3C[4]; s16 state; u8 pad42[6]; u16 unk48; u8 pad4A[0x1A8]; s16 trigger; u8 pad1F4[4]; } SwefSwEffectWork;
extern Task *D_0028588C;
extern void SNDDRV_StopSound(u16 id);
extern void func_00101BC0(SwefSwEffectWork *work);
/* code */
/* Aborts the running switch effect: stops its sounds and tears the task down. */
void SWEF_SwEffectBreak(void)
{
    SwefSwEffectWork *work;

    if (D_0028588C != NULL) {
        work = (SwefSwEffectWork *)D_0028588C->state;
        SNDDRV_StopSound(0x105);
        SNDDRV_StopSound(*(u16 *)0x01FFF878);
        func_00101BC0(work);
    }
}
