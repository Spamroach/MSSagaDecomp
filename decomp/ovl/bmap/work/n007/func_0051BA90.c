#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TownMsStatus { s32 val[8]; } TownMsStatus;
/* code */
/* Status bonuses of a parts item (all zero for no item). */
void func_0051BA90(u16 itemNo, TownMsStatus *param)
{
    if (itemNo == 0xFFFF) {
        s32 i;

        for (i = 5; i >= 0; i--) {
            param->val[i] = 0;
        }
    } else {
        GlbRecF6A8 *parts = &GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20];

        param->val[0] = (s16)parts->unk2;
        param->val[1] = (s8)parts->unk4;
        param->val[2] = (s16)parts->unk6;
        param->val[3] = (s16)parts->unk8;
        param->val[4] = (s16)parts->unkA;
        param->val[5] = (s16)parts->unkC;
    }
}
