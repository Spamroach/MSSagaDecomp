#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; u8 unkD; u8 unkE; u8 padF; s32 count; s32 total; u8 pad18[4]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
extern s32 D_00601B78[4][131];
extern u16 D_006023A8[4][131];
extern u16 D_006027C0[4][131];
extern void func_0057E5D0(Task *task);
extern void func_005818B0(u8 id);
extern void func_00580BC0(SellistWork *work, s32 mode, u8 unit);
extern void func_00580F08(u8 id);
/* code */
/* Opens the weapon selection list of unit `unit` (mode 1: charge weapons usable with `charge`). */
void SELLIST_BukiOpen(u8 unit, u8 mode, u16 charge)
{
    SellistWork *work;
    s32 bukiNum;
    s32 i;
    u16 bukiNo;
    GlbData *glb;

    if (D_00601B68[0] != 0) {
        work = (SellistWork *)D_00601B68[0]->state;
        if (work->unit == unit) {
            work->state = 1;
            work->result = -1;
            return;
        }
        func_005818B0(0);
    }
    D_00601B68[0] = SYS_RgstTask(func_0057E5D0, 0x44, 0xFD);
    work = (SellistWork *)D_00601B68[0]->state;
    work->id = 0;
    bukiNum = SentoNaibu_GetSobiBuki(unit, D_006023A8[0], D_006027C0[0]);
    for (i = 0; i < 7; i++) {
        D_00601B78[work->id][i] = 0;
    }
    work->num = 0;
    for (i = 0; i < bukiNum; i++) {
        if (mode == 1) {
            glb = GLB_DATA;
            bukiNo = D_006023A8[work->id][i];
            if (glb->unkBFA8[glb->unk22FC[bukiNo].unk20].unkF < 5) {
                work->num++;
            } else {
                D_00601B78[work->id][work->num++] = SentoNaibu_ChargeBukiChk(unit, bukiNo, charge) + 1;
            }
        } else {
            D_00601B78[work->id][work->num++] = SentoNaibu_BukiShiyoChk(unit, D_006023A8[work->id][i]) + 1;
        }
    }
    if (work->num == 0) {
        work->count = 1;
        work->total = 1;
    } else {
        work->total = work->num;
        if (work->num >= 8) {
            work->count = 7;
        } else {
            work->count = work->num;
        }
    }
    work->unit = unit;
    func_00580BC0(work, 0, unit);
    func_00580F08(0);
}
