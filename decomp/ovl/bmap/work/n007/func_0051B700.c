#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TownMsStatus { s32 val[8]; } TownMsStatus;
extern s32 func_699458(u16 msNo);
/* code */
/* Reads the current status values of an MS (kind 0) or of a stock unit (kind 1). */
void func_0051B700(u16 msNo, TownMsStatus *status, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
        s32 memberNo = func_699458(msNo);

        status->val[0] = (s16)GLB_DATA->unkB90[memberNo].unk4;
        status->val[1] = (s16)ms->unk16[0];
        status->val[2] = (s8)ms->unk15;
        status->val[3] = (s16)ms->unk16[1];
        status->val[4] = (s16)ms->unk16[2];
        status->val[5] = (s16)ms->unk16[3];
        status->val[6] = (s16)ms->unk16[4];
        status->val[7] = (s16)GLB_DATA->unkB90[memberNo].unk4 * 10000 / (s16)ms->unk16[0];
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        status->val[0] = (s16)unit->unk16[0];
        status->val[1] = (s16)unit->unk16[0];
        status->val[2] = (s8)unit->unk15;
        status->val[3] = (s16)unit->unk16[1];
        status->val[4] = (s16)unit->unk16[2];
        status->val[5] = (s16)unit->unk16[3];
        status->val[6] = (s16)unit->unk16[4];
        status->val[7] = 100;
    }
}
