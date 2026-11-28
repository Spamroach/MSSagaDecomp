#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern Task *D_00632450;
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
/* code */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_0054A320(void)
{
    SlFileListWork *work = (SlFileListWork *)D_00632450->state;

    return work->top + work->cursor;
}
