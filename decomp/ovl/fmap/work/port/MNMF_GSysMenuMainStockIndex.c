#include "common.h"
#include "game_decls.h"
#include "fmap_decls.h"
/* decls */
typedef struct TitleFadeWork { s16 unk0; u16 unk2; s32 texture; s32 camera; s32 unkC; s32 flag; s32 unk14; } TitleFadeWork;
extern Task *D_0058965C;
/* code */
/* Returns 1 when the fade-in has finished (or no fade task exists). */
s32 MNMF_GSysMenuMainStockIndex(void)
{
    if (D_0058965C == NULL) {
        return 1;
    }
    return ((TitleFadeWork *)D_0058965C->state)->unk14;
}
