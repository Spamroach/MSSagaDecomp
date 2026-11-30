#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
extern void SNTSTW_HideStatus(s32 id);
extern void SNTSTW_ShowStatus(s32 id);
/* code */
/* Reloads the status list of MS slot `id` as it is and redraws its icons. */
void SNTSTW_UpdateStatus2(s32 id)
{
    SntstwWork *work = (SntstwWork *)sntstw_pTask->state;

    SNTSTW_HideStatus(id);
    WINCMN_GetMSStatus(id, work->msStatus[id]);
    SNTSTW_ShowStatus(id);
}
