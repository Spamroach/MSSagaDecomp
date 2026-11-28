#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct TMenuStatusWinWork { u8 state; u8 page; u8 memberNo; u8 partsPage; s32 unk4; s32 chara; } TMenuStatusWinWork;
extern u16 D_003C98C0;
extern u16 D_003C98C8;
extern s32 func_6AE210(void);
extern void func_6AE900(u8 page);
extern void func_00550260(u8 oldPage, u8 newPage);
/* code */
/* Status window task: switches between the pilot and MS pages, flips the parts page and closes on cancel. */
void func_0054FF90(Task *task)
{
    TMenuStatusWinWork *work = (TMenuStatusWinWork *)task->state;
    s32 next;

    switch (work->state) {
    case 0:
        work->state = 1;
        break;
    case 1:
        if (func_6AE210()) {
            if (D_003C98C0 & 0x20) {
                work->state = work->unk4 = 2;
                SNDDRV_StartSound(0xFE);
            } else if (D_003C98C0 & 0x40) {
                next = (work->page + 1) & 1;
                func_00550260(work->page, next);
                SNDDRV_StartSound(0xFD);
                work->page = next;
            } else if (D_003C98C8 & 0x8000) {
                next = (work->page + 1) & 1;
                func_00550260(work->page, next);
                work->page = next;
                SNDDRV_StartSound(0xFD);
            } else if (D_003C98C8 & 0x2000) {
                next = (work->page + 1) & 1;
                func_00550260(work->page, next);
                work->page = next;
                SNDDRV_StartSound(0xFD);
            } else if (D_003C98C0 & 0x10) {
                if (work->page == 1) {
                    SNDDRV_StartSound(0xFD);
                    work->partsPage = 1 - work->partsPage;
                    func_6AE900(work->partsPage);
                }
            }
        }
        break;
    case 2:
        break;
    }
    if (work->state == 4) {
        TMENU_StatusWinReset();
    }
}
