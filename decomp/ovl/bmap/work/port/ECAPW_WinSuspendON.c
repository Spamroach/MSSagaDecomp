#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_005A62B8;
/* code */
/* Makes the info window slide away while something else is shown. */
void ECAPW_WinSuspendON(void)
{
    ((InfowWork *)D_005A62B8->state)->suspend = 1;
}
