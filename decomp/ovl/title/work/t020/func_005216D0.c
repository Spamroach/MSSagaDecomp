#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
extern Task *D_005450D0;
/* code */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_005216D0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_005450D0->state;

    return work->top + work->cursor;
}
