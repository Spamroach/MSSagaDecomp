#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SentoMainWork { u8 state; u8 unk1; u8 unk2; u8 result; u8 unk4; u8 pad5[7]; u16 unkC[3]; u16 unk12[3]; s32 unk18; s32 unk1C; u8 pad20[4]; s16 unk24[5]; s16 unk2E[5]; s16 turn; u8 pad3A[4]; u8 unk3E; u8 pad3F; u8 unk40; u8 pad41[0x1F]; } SentoMainWork;
extern Task *D_005DD800;
/* code */
/* Returns 0 while the battle is in a state where it cannot be interrupted (5, 12..14), else 1. */
s32 Sento_GetSentoStat(void)
{
    switch (((SentoMainWork *)D_005DD800->state)->state) {
    case 5:
    case 12:
    case 13:
    case 14:
        return 0;
    }
    return 1;
}
