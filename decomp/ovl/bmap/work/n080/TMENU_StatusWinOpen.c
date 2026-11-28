#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TmenuStatusWinWork { u8 state; u8 page; u8 charaNo; u8 unk3; s32 unk4; s32 chara; } TmenuStatusWinWork;
extern Task *D_00633230;
extern void func_0054FF90(Task *task);
extern void func_6ACFE0(s32 chara, s32 x, s32 y, u8 mode);
extern void func_6A5CB0(u8 chara);
extern void func_698B48(u16 msNo, s32 *out, s8 kind);
extern void func_6AE250(s32 chara);
extern void func_6AD0B0(s32 val0, s32 val1, s32 val2, s32 val3, s32 val4, s32 val5, s32 val6);
extern void func_6B2E28(s32 charaNo);
extern void func_6AB2B0(s32 unit, s32 x, s32 y);
/* code */
/* Opens the status screen for a character (chara < 0: a stock MS, ~chara), or re-shows it when it is already open. */
void TMENU_StatusWinOpen(s32 chara)
{
    TmenuStatusWinWork *work;
    s32 param[8];

    if (D_00633230 != NULL) {
        work = (TmenuStatusWinWork *)D_00633230->state;
        work->state = 2;
        work->unk4 = -1;
        return;
    }
    D_00633230 = SYS_RgstTask(func_0054FF90, sizeof(TmenuStatusWinWork), 0xFF);
    work = (TmenuStatusWinWork *)D_00633230->state;
    if (chara >= 0) {
        work->charaNo = chara;
    }
    func_6ACFE0(chara, 0x101, 0x38, 0);
    if (chara >= 0) {
        func_6A5CB0(work->charaNo);
        func_698B48(chara, param, 0);
    } else {
        func_6AE250(chara);
        func_698B48(~chara, param, 1);
    }
    func_6AD0B0((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
    func_6B2E28(chara);
    func_6AB2B0(chara, 0x101, 0x15D);
    work = (TmenuStatusWinWork *)D_00633230->state;
    work->unk4 = -1;
    work->chara = chara;
    work->page = 0;
    work->unk3 = 0;
    work->state = 0;
}
