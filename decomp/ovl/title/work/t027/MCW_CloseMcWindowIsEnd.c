#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct McWinWork { s32 state; s32 message; s32 key; s32 dataSize; s32 unk10; s32 unk14; s32 unk18; u8 unk1C; u8 unk1D; u8 unk1E; } McWinWork;
extern Task *D_00545E00;
/* code */
/* Returns 1 (and deletes the window task) once the memory card window has closed. */
s32 MCW_CloseMcWindowIsEnd(void)
{
    McWinWork *work = (McWinWork *)D_00545E00->state;

    if (work->state == 3) {
        SYS_DelTask(D_00545E00);
        D_00545E00 = NULL;
        return 1;
    }
    return 0;
}
