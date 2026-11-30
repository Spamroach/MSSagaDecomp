#include "common.h"
#include "game_decls.h"
#include "sento_decls.h"
/* decls */
typedef struct SellistWork { u8 state; u8 id; u8 unit; u8 pad3[5]; s32 unk8; u8 padC; u8 unkD; u8 unkE; u8 padF; s32 count; s32 total; u8 pad18[4]; s32 top; u8 pad20[4]; s32 cursor; u8 pad28[4]; s16 x; s16 y; u16 w; u16 h; s32 result; s32 num; s32 camera; s32 startVsync; } SellistWork;
extern Task *D_00601B68[4];
extern s32 D_00601B78[4][131];
extern u16 D_006023A8[4][131];
extern u8 D_006027D0[];
extern void func_0057F248(Task *task);
extern void func_005818B0(u8 id);
extern void func_00580BC0(SellistWork *work, s32 mode, u8 unit);
extern void func_00580F08(u8 id);
/* code */
/* Opens the battle item selection list (list 1) for unit `unit`, listing every usable item it carries (two per row). */
void SELLIST_ItemOpen(u8 unit, u8 *itemCnt)
{
    SellistWork *work;
    s32 i;
    u16 itemNo;
    u8 kind;
    s32 pages;

    if (D_00601B68[1] != 0) {
        work = (SellistWork *)D_00601B68[1]->state;
        if (work->unit == unit) {
            work->state = 1;
            work->result = -1;
            return;
        }
        func_005818B0(1);
    }
    D_00601B68[1] = SYS_RgstTask(func_0057F248, 0x44, 0xFD);
    work = (SellistWork *)D_00601B68[1]->state;
    work->id = 1;
    work->num = 0;
    for (i = 0; i < 0x3D7; i++) {
        itemNo = GLB_DATA->unk4[i];
        if (itemNo == 0xFFFF) {
            continue;
        }
        if (GLB_DATA->unk22FC[itemNo].unk1F != 0) {
            continue;
        }
        kind = GLB_DATA->unkBC94[GLB_DATA->unk22FC[itemNo].unk20].unk0;
        if (kind != 0 && kind != 2) {
            continue;
        }
        if (((s8 *)itemCnt)[itemNo] != 0) {
            D_006023A8[work->id][work->num] = itemNo;
            D_00601B78[work->id][work->num] = SentoNaibu_ItemShiyoChk(unit, itemNo) + 1;
            D_006027D0[work->num] = itemCnt[itemNo];
            work->num++;
        }
    }
    for (i = work->num; i < 0x83; i++) {
        D_006023A8[work->id][i] = 0xFFFF;
        D_00601B78[work->id][i] = 0;
    }
    if (work->num == 0) {
        work->count = 1;
        work->total = 1;
    } else {
        pages = (work->num + 1) / 2;
        if (pages > 8) {
            work->total = pages;
            work->count = 8;
        } else {
            work->count = pages;
            work->total = pages;
        }
    }
    func_00580BC0(work, 1, unit);
    func_00580F08(1);
}
