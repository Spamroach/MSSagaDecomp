#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; u8 unkD; u8 unkE; u8 padF; s32 count; s32 total; u8 pad18[4]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
extern s32 D_00601B78[4][131];
extern u16 D_006023A8[4][131];
extern void func_005801C0(Task *task);
extern void func_005818B0(u8 id);
extern void func_00580BC0(SellistWork *work, s32 mode, u8 unit);
extern void func_00580F08(u8 id);
/* code */
/* Opens the charge skill selection list (list slot 3) of unit `unit`, listing its learned charge skills. */
void SELLIST_ChargeOpen(u8 unit)
{
    SellistWork *work;
    s32 i;

    if (D_00601B68[3] != 0) {
        work = (SellistWork *)D_00601B68[3]->state;
        if (work->unit == unit) {
            work->state = 1;
            work->result = -1;
            return;
        }
        func_005818B0(3);
    }
    D_00601B68[3] = SYS_RgstTask(func_005801C0, 0x44, 0xFD);
    work = (SellistWork *)D_00601B68[3]->state;
    work->id = 3;
    for (i = 0; i < 14; i++) {
        D_006023A8[work->id][i] = 0xFFFF;
        D_00601B78[work->id][i] = 0;
    }
    work->num = SentoNaibu_GetShutokuCharge(unit, D_006023A8[work->id]);
    WINCMN_GetBstSortList(D_006023A8[work->id], work->num);
    for (i = 0; i < work->num; i++) {
        D_00601B78[work->id][i] = SentoNaibu_ChargeShiyoChk(unit, D_006023A8[work->id][i]) + 1;
    }
    if (work->num == 0) {
        work->count = 1;
        work->total = 1;
    } else {
        work->total = work->num;
        if (work->num >= 10) {
            work->count = 9;
        } else {
            work->count = work->num;
        }
    }
    func_00580BC0(work, 3, unit);
    func_00580F08(3);
}
