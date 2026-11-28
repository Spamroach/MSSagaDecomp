#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C5120;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern void func_00695D58(void);
/* code */
/* Removes the info window task and its draw prims. */
void SUBGAMEN_SelectCharaWinReset(void)
{
    if (D_006C5120 != NULL) {
        if (((InfowWork *)D_006C5120->state)->state != 0) {
            func_00695D58();
        }
        SYS_DelTask(D_006C5120);
        D_006C5120 = NULL;
    }
}
