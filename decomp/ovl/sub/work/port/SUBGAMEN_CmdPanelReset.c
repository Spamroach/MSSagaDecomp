#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3ABC;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern void func_0068D258(void);
/* code */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_CmdPanelReset(void)
{
    if (D_006C3ABC != NULL) {
        if (((InfowWork *)D_006C3ABC->state)->state != 0) {
            func_0068D258();
        }
        SYS_DelTask(D_006C3ABC);
        D_006C3ABC = NULL;
    }
}
