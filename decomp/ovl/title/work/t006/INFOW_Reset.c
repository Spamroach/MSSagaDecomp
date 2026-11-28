#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_00543920;
extern void func_00519AD8(void);
/* code */
/* Removes the info window task and its draw prims. */
void INFOW_Reset(void)
{
    if (D_00543920 != NULL) {
        if (((InfowWork *)D_00543920->state)->state != 0) {
            func_00519AD8();
        }
        SYS_DelTask(D_00543920);
        D_00543920 = NULL;
    }
}
