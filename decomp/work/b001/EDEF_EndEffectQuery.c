#include "common.h"
#include "game_decls.h"
/* decls */
extern Task *D_00285890;
extern s32 SWEF_FadeSync(void);
/* code */
/* Returns nonzero while the end-of-scene effect task is still running a fade. */
s32 EDEF_EndEffectQuery(void)
{
    s32 active;

    if (D_00285890 != NULL) {
        active = SWEF_FadeSync() != 0;
    } else {
        active = 0;
    }
    return active;
}
