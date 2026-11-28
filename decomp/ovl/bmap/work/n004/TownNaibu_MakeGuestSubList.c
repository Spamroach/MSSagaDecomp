#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
extern s32 TownNaibu_SubPtMemberChk(u8 no);
/* code */
/* Lists the mobile suits of the six party slots, flags which may not be swapped out, and returns the count. */
s32 TownNaibu_MakeGuestSubList(u8 *msList, u8 *lockFlag, u8 *selFlag)
{
    s32 i;
    s32 count = 0;

    for (i = 0; i < 6; i++) {
        if (GLB_DATA->unkB89[i] != 0xFF) {
            u8 msNo = GLB_DATA->unkB90[GLB_DATA->unkB89[i]].unk0;

            if (TownNaibu_SubPtMemberChk(msNo) == 1) {
                lockFlag[i] = 0;
            } else {
                lockFlag[i] = 1;
            }
            msList[i] = msNo;
            count++;
            selFlag[i] = 0;
        }
    }
    return count;
}
