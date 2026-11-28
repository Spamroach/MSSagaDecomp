#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
extern Task *D_00654700;
typedef struct McWinWork { s32 state; s32 message; s32 key; s32 dataSize; s32 unk10; s32 unk14; s32 unk18; u8 unk1C; u8 unk1D; u8 unk1E; } McWinWork;
/* code */
/* Returns 1 once the memory card window has finished opening. */
s32 MCW_OpenMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00654700->state;

    return work->unk1D == 1;
}
