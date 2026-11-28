#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct SlFileListWork { s32 state; s32 unk4; s32 unk8; s32 top; s32 cursor; s32 result; s32 unk18; s32 mode; } SlFileListWork;
extern Task *D_006539D0;
/* code */
/* Returns the index of the file under the cursor of the save-file list. */
s32 func_0057B3E0(void)
{
    SlFileListWork *work = (SlFileListWork *)D_006539D0->state;

    return work->top + work->cursor;
}
