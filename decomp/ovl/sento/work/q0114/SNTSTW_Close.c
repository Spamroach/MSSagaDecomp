#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
/* code */
/* Starts closing the front-line MS status window. */
void SNTSTW_Close(void)
{
    ((SntstwWork *)sntstw_pTask->state)->state = 2;
}
