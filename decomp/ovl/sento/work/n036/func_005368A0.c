#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SesSlot { u8 unk0; u8 pad1; u16 unk2; f32 unk4; } SesSlot;
extern SesSlot D_005DD900[10];
extern f32 sesPlaySpeed;
/* code */
/* Counts down the delayed sound slots and starts each sound when its delay runs out. */
void func_005368A0(void)
{
    SesSlot *slot = D_005DD900;
    s32 i;

    for (i = 0; i < 10; i++, slot++) {
        if (slot->unk0 & 1) {
            slot->unk4 -= sesPlaySpeed;
            if (slot->unk4 <= 0.0f) {
                SNDDRV_StartSound(slot->unk2);
                slot->unk0 &= ~1;
            }
        }
    }
}
