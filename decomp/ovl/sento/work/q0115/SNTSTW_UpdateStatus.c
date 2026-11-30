#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SntstwWork { u8 state; s8 msNum; s16 alpha; s16 fade; s8 msStatus[3][6]; s32 mode; s32 camera; } SntstwWork;
extern void WINCMN_GetMSStatus(u8 msNo, s8 *list);
extern void SNTSTW_HideStatus(s32 id);
extern void SNTSTW_ShowStatus(s32 id);
/* code */
/* Reloads the status list of MS slot `id`, keeping entries already shown in their old order first. */
void SNTSTW_UpdateStatus(s32 id)
{
    SntstwWork *work = (SntstwWork *)sntstw_pTask->state;
    s8 current[6];
    s8 sorted[6];
    s32 n;
    s32 i;
    s32 k;

    SNTSTW_HideStatus(id);
    WINCMN_GetMSStatus(id, current);
    for (i = 0; i < 6; i++) {
        sorted[i] = -1;
    }
    n = 0;
    for (i = 0; i < 6; i++) {
        if (work->msStatus[id][i] != -1) {
            for (k = 0; k < 6; k++) {
                if (current[k] != -1 && work->msStatus[id][i] == current[k]) {
                    sorted[n++] = current[k];
                    current[k] = -1;
                    break;
                }
            }
        }
    }
    for (i = 0; i < 6; i++) {
        if (current[i] != -1) {
            sorted[n++] = current[i];
        }
    }
    for (i = 0; i < 6; i++) {
        work->msStatus[id][i] = sorted[i];
    }
    SNTSTW_ShowStatus(id);
}
