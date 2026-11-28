#include "common.h"
#include "game_decls.h"
#include "tmap_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_0064FAB0;
extern void func_00568248(void);
/* code */
/* Removes the info window task and its draw prims. */
void TMENU_KaiLvWinReset(void)
{
    if (D_0064FAB0 != NULL) {
        if (((InfowWork *)D_0064FAB0->state)->state != 0) {
            func_00568248();
        }
        SYS_DelTask(D_0064FAB0);
        D_0064FAB0 = NULL;
    }
}
