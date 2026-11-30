#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntCmdWork { u8 state; u8 id; u8 unk2; u8 unk3; u8 unk4; u8 unk5; u8 unk6; u8 unk7; u8 unk8; u8 unk9; u8 padA[2]; s32 suspend; s32 disp; s32 cmdOk[8]; s16 unk34; u8 pad36[2]; s32 result; s32 unk3C; s32 unk40; } SntCmdWork;
extern Task *D_00602858[3];
/* code */
/* Closes a unit's command menu and saves its cursor positions to the game data. */
void SNTCMD_Close(s32 id)
{
    SntCmdWork *work = (SntCmdWork *)D_00602858[id]->state;

    work->state = 3;
    if (GLB_DATA->unk22577 != 0) {
        GLB_DATA->unk22C7F[GLB_DATA->unkB89[id]][0] = work->unk2;
        GLB_DATA->unk22C7F[GLB_DATA->unkB89[id]][1] = work->unk3;
    }
}
