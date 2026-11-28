#include "common.h"
#include "game_decls.h"
#include "bmap_decls.h"
/* decls */
typedef struct FmapSakiWork { u8 state; u8 pad1; s16 fileNo[20]; s8 mode[20]; s16 readId[20]; u8 pad66[0x28]; s16 cur; } FmapSakiWork;
extern void func_00534228(void);
extern void func_005345C0(s16 no);
extern s32 FMAP_DISC_ReadCancelIsEnd(void);
/* code */
/* Preload task: services the next pending request round-robin and handles the close request. */
void func_00534810(Task *task)
{
    FmapSakiWork *work;
    s16 i;

    func_00534228();
    work = (FmapSakiWork *)((Task *)FMAP_glb_task_saki_info)->state;
    if (work == NULL) {
        return;
    }
    for (i = 0; i < 20; i++) {
        s16 cur = work->cur;

        if (work->fileNo[cur] != -1 && work->readId[cur] != -2) {
            func_005345C0(cur);
            break;
        }
        work->cur++;
        if (work->cur >= 20) {
            work->cur = 0;
        }
    }
    switch (work->state) {
    case 0xFE:
        func_00534BE0();
        if (!FMAP_DISC_ReadCancelIsEnd()) {
            break;
        }
        work->state = 0xFF;
    case 0xFF:
        SYS_DelTask((Task *)FMAP_glb_task_saki_info);
        FMAP_glb_task_saki_info = 0;
        break;
    }
}
