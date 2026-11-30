#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern void SNTSTW_HideStatus(s32 id);
extern void SNTSTW_ShowStatus(s32 id);
/* code */
/* Replaces the status of front-line MS id and redraws its status icons. */
void SNTSTW_SetMSStatus(s32 id, s8 *list)
{
    SntstwWork *work = (SntstwWork *)sntstw_pTask->state;

    SNTSTW_HideStatus(id);
    WINCMN_SetMSStatus(work->msStatus[id], list);
    SNTSTW_ShowStatus(id);
}
