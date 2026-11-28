#include "common.h"
#include "game_decls.h"
/* decls */
extern s32 D_002858A0;
extern void func_00104BD0(void);
extern void SWEF_FadeCancel(void);
/* code */
/* Ends the end-of-scene effect; mode 1 also removes the fade camera and cancels fades. */
void func_00104CF0(s32 mode)
{
    if (mode == 1) {
        D_002858A0 = 3;
        func_00104BD0();
        SWEF_FadeCancel();
    }
    if (D_00285890 != NULL) {
        SYS_DelTask(D_00285890);
        D_00285890 = NULL;
    }
}
