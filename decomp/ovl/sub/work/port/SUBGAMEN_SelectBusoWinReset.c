#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C50D0;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern void func_006949D0(void);
/* code */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectBusoWinReset(void)
{
    if (D_006C50D0 != NULL) {
        if (((InfowWork *)D_006C50D0->state)->state != 0) {
            func_006949D0();
        }
        SYS_DelTask(D_006C50D0);
        D_006C50D0 = NULL;
    }
}
