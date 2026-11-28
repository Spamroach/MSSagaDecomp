#include "common.h"
#include "game_decls.h"
#include "title_decls.h"
/* decls */
typedef struct InfowWork { u8 state; s8 fade; s8 slide; u8 regionPrint; u8 suspend; u8 hasMessage; s16 lineCount; s32 msgNo; s32 width; s32 scrollX[2]; s16 wait; u8 pad1A[2]; s32 camera; } InfowWork;
extern Task *D_00543920;
/* code */
/* Starts closing the info window. */
void INFOW_Close(void)
{
    ((InfowWork *)D_00543920->state)->state = 2;
}
