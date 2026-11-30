#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u8 unk8; u8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; s32 unk40; } SntCmdWork;
extern Task *D_00602858[3];
/* code */
/* Reports a unit's command menu result and selected entry. */
void SNTCMD_GetInfo(s32 id, s32 *info)
{
    SntCmdWork *work = (SntCmdWork *)D_00602858[id]->state;

    info[0] = work->result;
    info[1] = work->unk4;
}
