#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3A00;
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
/* code */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 FADEOUT_IsEnd(void)
{
    if (D_006C3A00 == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_006C3A00->state)->unk14;
}
