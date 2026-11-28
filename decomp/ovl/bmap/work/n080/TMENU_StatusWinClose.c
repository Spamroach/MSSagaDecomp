#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TmenuStatusWinWork { u8 state; u8 page; u8 charaNo; u8 unk3; s32 unk4; s32 chara; } TmenuStatusWinWork;
extern Task *D_00633230;
extern void func_6A5E20(void);
extern void func_6AE3A0(void);
extern void func_6AD128(void);
extern void func_6AEB98(void);
extern void func_6B2F30(void);
extern void func_6AB3B0(void);
/* code */
/* Starts closing the status screen: closes the info windows of the page that is shown. */
void TMENU_StatusWinClose(void)
{
    TmenuStatusWinWork *work = (TmenuStatusWinWork *)D_00633230->state;

    work->state = 4;
    if (work->chara >= 0) {
        switch (work->page) {
        case 0:
            func_6A5E20();
            func_6AD128();
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AE3A0();
            func_6AD128();
            func_6AEB98();
            break;
        }
    } else {
        switch (work->page) {
        case 0:
            func_6AE3A0();
            func_6AD128();
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AE3A0();
            func_6AD128();
            func_6AEB98();
            break;
        }
    }
}
