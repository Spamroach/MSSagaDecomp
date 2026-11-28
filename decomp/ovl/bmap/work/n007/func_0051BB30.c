#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TownPartsHenkoWork { s32 val[8]; u16 oldInfoNo; u16 newInfoNo; u8 pad24[0xC]; } TownPartsHenkoWork;
extern s32 func_699458(u16 msNo);
/* code */
/* Writes new status values back to an MS (kind 0) or a stock unit (kind 1). */
void func_0051BB30(s16 msNo, TownPartsHenkoWork *work, s8 kind)
{
    if (kind == 0) {
        GlbRec1DA8 *ms = &GLB_DATA->unk1DA8[msNo];
        s16 memberNo = func_699458(msNo);

        if (memberNo != 0xFF) {
            GLB_DATA->unkB90[memberNo].unk4 = work->val[0];
            ms->unk16[0] = work->val[1];
            ms->unk15 = work->val[2];
            ms->unk16[1] = work->val[3];
            ms->unk16[2] = work->val[4];
            ms->unk16[3] = work->val[5];
            ms->unk16[4] = work->val[6];
        }
    } else if (kind == 1) {
        GlbRecBD8 *unit = &GLB_DATA->unkBD8[msNo];

        unit->unk16[0] = work->val[1];
        unit->unk15 = work->val[2];
        unit->unk16[1] = work->val[3];
        unit->unk16[2] = work->val[4];
        unit->unk16[3] = work->val[5];
        unit->unk16[4] = work->val[6];
    }
}
