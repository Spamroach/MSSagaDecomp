#include "common.h"
#include "game_decls.h"
/* decls */
typedef struct DiscSoundSlot { u16 unk0; u16 unk2; s32 unk4; u8 pad8[4]; s32 unkC; } DiscSoundSlot;
extern DiscSoundSlot D_003D7958[2];
extern s32 ADXT_IsReadyPlayStart(s32 adxt);
/* code */
/* Returns whether the ADX stream of a slot is ready to start playing. */
s32 DISC_IsReadyPlayStart(s32 slot)
{
    return ADXT_IsReadyPlayStart(D_003D7958[slot].unkC);
}
