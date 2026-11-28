#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C5240;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern void func_00696898(void);
/* code */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectTownWinReset(void)
{
    if (D_006C5240 != NULL) {
        if (((InfowWork *)D_006C5240->state)->state != 0) {
            func_00696898();
        }
        SYS_DelTask(D_006C5240);
        D_006C5240 = NULL;
    }
}
