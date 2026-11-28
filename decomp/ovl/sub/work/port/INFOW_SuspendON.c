#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */
extern Task *D_006C3EC8;
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
/* code */
/* Makes the info window slide away while something else is shown. */
void INFOW_SuspendON(void)
{
    ((InfowWork *)D_006C3EC8->state)->suspend = 1;
}
