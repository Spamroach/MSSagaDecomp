#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00285898;
extern s32 SWEF_FadeSync(void);
extern void func_00104FB8(Task *task);
extern void func_00104D98(s16 speed, u16 frames, s32 color);
/* code */
/* Starts a fade-in (negative fade speed); returns 1 if a fade is still busy. */
s32 SWEF_FadeIn(s16 speed, u16 frames, s32 color)
{
    if (SWEF_FadeSync() == 0) {
        func_00104FB8(D_00285898);
        func_00104D98(-speed, frames, color);
        return 0;
    }
    return 1;
}
