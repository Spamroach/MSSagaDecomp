#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TownPartsHenkoParam { u16 msNo; u16 newItemNo; s8 kind; s8 slot; s32 unk8; } TownPartsHenkoParam;
typedef struct TownPartsHenkoWork { s32 val[8]; u16 oldInfoNo; u16 newInfoNo; u8 pad24[0xC]; } TownPartsHenkoWork;
typedef struct TownMsStatus { s32 val[8]; } TownMsStatus;
extern void func_0051B700(u16 msNo, TownMsStatus *status, s8 kind);
extern s32 func_0051B980(u16 msNo, s8 slot, s8 kind);
extern void func_0051BA90(u16 itemNo, TownMsStatus *param);
/* code */
/* Works out the status values of an MS after one part is swapped (current values plus new part minus old part). */
void func_0051BE88(TownPartsHenkoParam *param, TownPartsHenkoWork *work)
{
    TownMsStatus now;
    TownMsStatus oldParts;
    TownMsStatus newParts;

    func_0051B700(param->msNo, &now, param->kind);
    func_0051BA90(func_0051B980(param->msNo, param->slot, param->kind), &oldParts);
    func_0051BA90(param->newItemNo, &newParts);
    work->val[0] = now.val[0] + (newParts.val[0] - oldParts.val[0]) * now.val[7] / 10000;
    work->val[1] = now.val[1] + (newParts.val[0] - oldParts.val[0]);
    work->val[2] = now.val[2] + (newParts.val[1] - oldParts.val[1]);
    work->val[3] = now.val[3] + (newParts.val[2] - oldParts.val[2]);
    work->val[4] = now.val[4] + (newParts.val[3] - oldParts.val[3]);
    work->val[5] = now.val[5] + (newParts.val[4] - oldParts.val[4]);
    work->val[6] = now.val[6] + (newParts.val[5] - oldParts.val[5]);
}
