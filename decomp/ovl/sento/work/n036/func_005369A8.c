#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesBlurSlot { u8 flags; u8 pad1[3]; u32 startType; u32 stopType; u16 time; u16 delay; } SesBlurSlot;
extern SesBlurSlot D_005DD950[10];
extern f32 sesPlaySpeed;
extern s32 SWEF_BlurStop(u32 type);
/* code */
/* Runs the queued blur slots: waits out the delay, starts the blur, then stops it when its time is up. */
void func_005369A8(void)
{
    SesBlurSlot *slot = D_005DD950;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (slot->flags & 1) {
            if (slot->delay == 0) {
                if (!(slot->flags & 2)) {
                    SWEF_BlurStart(slot->startType);
                    slot->flags |= 2;
                }
                if (slot->time == 0) {
                    SWEF_BlurStop(slot->stopType);
                    slot->flags = 0;
                } else {
                    slot->time = (f32)slot->time - sesPlaySpeed;
                }
            } else {
                slot->delay = (f32)slot->delay - sesPlaySpeed;
            }
        }
    }
}
