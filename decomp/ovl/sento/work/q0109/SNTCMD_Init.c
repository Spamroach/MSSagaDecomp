#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u8 unk8; u8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; s32 unk40; } SntCmdWork;
extern Task *D_00602858[3];
/* code */
/* Clears the command menu task slots of the three party units. */
void SNTCMD_Init(void)
{
    s32 i;

    for (i = 2; i >= 0; i--) {
        D_00602858[i] = NULL;
    }
}
