#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
extern Task *D_00601B58;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
/* code */
/* Lets the info window slide back in. */
void INFOW_SuspendOFF(void)
{
    ((InfowWork *)D_00601B58->state)->suspend = 0;
}
