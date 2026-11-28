#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern void func_0057C570(void);
extern Task *D_00601B58;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
/* code */
/* Removes the info window task and its draw prims. */
void INFOW_Reset(void)
{
    if (D_00601B58 != NULL) {
        if (((InfowWork *)D_00601B58->state)->state != 0) {
            func_0057C570();
        }
        SYS_DelTask(D_00601B58);
        D_00601B58 = NULL;
    }
}
