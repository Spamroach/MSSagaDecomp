#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TMenuStatusWinWork { u8 state; u8 page; u8 memberNo; u8 partsPage; s32 unk4; s32 chara; } TMenuStatusWinWork;
extern Task *D_00633230;
extern void func_6A5E20(void);
extern void func_6AE3A0(void);
extern void func_6A5CB0(u8 chara);
extern void func_6AE250(s32 chara);
extern void func_6A5D48(u8 chara);
extern void func_6AE310(s32 chara);
extern void func_6AD0E0(s32 chara);
extern void func_6B2EC0(s32 chara);
extern void func_6AB368(s32 chara);
extern void func_6AE8D8(s32 chara);
extern void func_698B48(u16 msNo, s32 *out, s8 kind);
extern void func_6AD0B0(s32 val0, s32 val1, s32 val2, s32 val3, s32 val4, s32 val5, s32 val6);
/* code */
/* Status window: switches all sub-windows to another party member (chara < 0: a unit given as ~msNo). */
void TMENU_StatusWinChangeChara(s32 chara)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)D_00633230->state;
    s32 param[8];

    if (chara == work->chara) {
        return;
    }
    if (chara >= 0) {
        work->memberNo = chara;
    }
    if (work->page == 0) {
        if (work->chara >= 0) {
            if (chara < 0) {
                func_6A5E20();
                func_6AE250(chara);
            }
        } else if (chara >= 0) {
            func_6AE3A0();
            func_6A5CB0(work->memberNo);
        }
    }
    work->chara = chara;
    switch (work->page) {
    case 0:
        if (chara >= 0) {
            func_6A5D48(work->memberNo);
        } else {
            func_6AE310(chara);
        }
        func_6AD0E0(work->chara);
        func_6B2EC0(work->chara);
        func_6AB368(work->chara);
        break;
    case 1:
        func_6AE310(chara);
        func_6AD0E0(work->chara);
        func_6AE8D8(work->chara);
        break;
    }
    if (work->chara >= 0) {
        func_698B48(chara, param, 0);
    } else {
        func_698B48(~chara, param, 1);
    }
    func_6AD0B0((s16)param[0], (s16)param[1], (s16)param[2], (s16)param[3], (s16)param[5], (s16)param[4], (s16)param[6]);
}
