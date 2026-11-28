#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
extern Task *D_00543510;
/* code */
/* Returns 1 when the fade-out has finished (or no fade task exists). */
s32 FADEOUT_IsEnd(void)
{
    if (D_00543510 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_00543510->state)->unk14;
}
