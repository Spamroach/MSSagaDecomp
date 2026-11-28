#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct McWinWork { s32 state; s32 message; s32 key; s32 dataSize; s32 unk10; s32 unk14; s32 unk18; u8 unk1C; u8 unk1D; u8 unk1E; } McWinWork;
extern Task *D_00545E00;
/* code */
/* Starts closing the memory card window. */
void MCW_CloseMcWindow(void)
{
    McWinWork *work = (McWinWork *)D_00545E00->state;

    work->state = 2;
    work->unk1D = 2;
}
