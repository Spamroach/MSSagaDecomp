#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TMenuStatusWinWork { u8 state; u8 page; u8 memberNo; u8 partsPage; s32 unk4; s32 chara; } TMenuStatusWinWork;
extern Task *D_00633230;
extern void func_6A5E20(void);
extern void func_6B2F30(void);
extern void func_6AB3B0(void);
extern void func_6AE3A0(void);
extern void func_6AEB98(void);
extern void func_6A5CB0(u8 chara);
extern void func_6AE250(s32 chara);
extern void func_6AE808(s32 chara, s32 x, s32 y, s32 suspend);
extern void func_6AE900(u8 page);
extern void func_6B2E28(s32 charaNo);
extern void func_6AB2B0(s32 unit, s32 x, s32 y);
/* code */
/* Status window: closes the sub-windows of the old page (pilot or MS) and opens the ones of the new page. */
void func_00550260(u8 oldPage, u8 newPage)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)D_00633230->state;

    if (work->chara >= 0) {
        switch (oldPage) {
        case 0:
            func_6A5E20();
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AE3A0();
            func_6AEB98();
            break;
        }
        switch (newPage) {
        case 0:
            func_6A5CB0(work->memberNo);
            func_6B2E28(work->chara);
            func_6AB2B0(work->chara, 0x101, 0x15D);
            break;
        case 1:
            func_6AE250(work->chara);
            func_6AE808(work->chara, 0x101, 0xB1, 0);
            func_6AE900(work->partsPage);
            break;
        }
    } else {
        switch (oldPage) {
        case 0:
            func_6B2F30();
            func_6AB3B0();
            break;
        case 1:
            func_6AEB98();
            break;
        }
        switch (newPage) {
        case 0:
            func_6B2E28(work->chara);
            func_6AB2B0(work->chara, 0x101, 0x15D);
            break;
        case 1:
            func_6AE808(work->chara, 0x101, 0xB1, 0);
            func_6AE900(work->partsPage);
            break;
        }
    }
}
