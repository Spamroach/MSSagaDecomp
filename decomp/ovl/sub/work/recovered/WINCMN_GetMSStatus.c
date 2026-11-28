#include "common.h"
#include "game_decls.h"
#include "sub_decls.h"
/* decls */

/* code */
/* Fills `list` (6 entries, -1 terminated) with the status ailments of a mobile suit. */
void WINCMN_GetMSStatus(u8 msNo, s8 *list)
{
    s32 count;
    s32 i;

    count = Naibu_GetMsJyotaiIjyo(msNo, list);
    for (i = count; i < 6; i++) {
        list[i] = -1;
    }
    if (Naibu_MsJyotaiChk(msNo, 1) != 1) {
        if (Naibu_GetMsTokushu(msNo, 1) == 1) {
            list[count] = 1;
            count++;
        }
    }
    if (Naibu_MsJyotaiChk(msNo, 3) != 1) {
        if (Naibu_GetMsTokushu(msNo, 3) == 1) {
            list[count] = 3;
            count++;
        }
    }
    if (Naibu_MsJyotaiChk(msNo, 5) != 1) {
        if (Naibu_GetMsTokushu(msNo, 5) == 1) {
            list[count] = 5;
        }
    }
}
