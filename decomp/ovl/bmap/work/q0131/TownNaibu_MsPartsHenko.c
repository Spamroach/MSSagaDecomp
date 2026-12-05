#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
/* code */
/* Swaps one part of an MS for another item and updates the MS data that depends on it. */
void TownNaibu_MsPartsHenko(TownPartsHenkoParam *param)
{
    TownPartsHenkoWork work;
    u16 itemNo;
    s32 ret;

    func_0051BE88(param, &work);
    itemNo = func_0051B980(param->msNo, param->slot, param->kind);
    if (itemNo == 0xFFFF) {
        work.oldInfoNo = itemNo;
    } else {
        work.oldInfoNo = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[itemNo].unk20].unkE;
    }
    if (param->newItemNo == 0xFFFF) {
        work.newInfoNo = 0xFFFF;
    } else {
        work.newInfoNo = GLB_DATA->unkF6A8[GLB_DATA->unk22FC[param->newItemNo].unk20].unkE;
    }
    func_0051BB30(param->msNo, &work, param->kind);
    func_0051BC40(param->msNo, param->newItemNo, param->slot, param->kind);
    if (param->kind == 0) {
        if (work.oldInfoNo != 0xFFFF) {
            ret = func_0051BDE0(param->msNo, work.oldInfoNo, param->slot);
        } else {
            ret = -1;
        }
        func_697B40(param->msNo, ret);
        func_698348(func_698DB8(param->msNo), &GLB_DATA->unk1DA8[(s16)param->msNo].unk74);
    }
}
