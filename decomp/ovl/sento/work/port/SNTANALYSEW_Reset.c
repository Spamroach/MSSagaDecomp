#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0057A6B8(void);
extern Task *D_00601750;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
/* code */
/* Removes the info window task and its draw prims. */
void SNTANALYSEW_Reset(void)
{
    if (D_00601750 != NULL) {
        if (((InfowWork *)D_00601750->state)->state != 0) {
            func_0057A6B8();
        }
        SYS_DelTask(D_00601750);
        D_00601750 = NULL;
    }
}
